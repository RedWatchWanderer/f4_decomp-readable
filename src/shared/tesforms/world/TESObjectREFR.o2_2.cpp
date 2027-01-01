// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <cstdint>
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include "BSSpinLock.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdarg.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdio.h>
#include <emmintrin.h>
#include "shared/ArrayCount.h"
#include "shared/BGSMovableStatic.h"
#include "shared/BSTArrayIterator.h"
#include "shared/DispatchView.h"
#include "shared/HashMap.h"
#include "shared/InstancePool.h"
#include "shared/PointerBlockPool.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolState.h"
#include "shared/RefCountedBlock.h"
#include "shared/ReferenceHandle.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SourceStruct.h"
#include "shared/TableEntry.h"
#include "shared/Form.h"
#include "shared/ReadWriteLock.h"
#include "shared/HashEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/Vector3.h"
#include "havok_base.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "BSHandleRefObject.h"
#include "fields/GetBestArmorFunctor.h"
#include "fields/GetBestWeaponFunctor.h"
#include "fields/NiControllerManager.h"
#include "types/ScrapHeap.h"
#include "types/BGSKeyword.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/FindFormIDFunctor.h"
#include "types/HasQuestObjectFunctor.h"
#include "types/BGSZoneTargetListener.h"
#include "types/TESTopic.h"
#include "types/BSPortal.h"
#include "types/GetBestLightFunctor.h"
#include "types/ExtraDismemberedLimbs.h"
#include "types/BSFadeNode.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "enums/EXTRA_DATA_TYPE.h"
#include "NiRefObject.h"
#include "NiAVObject.h"
#include "types/BGSInventoryItem.h"
#include "types/CountInventoryFunctor.h"
#include "types/TESBoundObject.h"
#include "types/TESObjectCELL.h"
#include "layout/BGSInventoryItem_Stack.h"
#include "layout/BGSObjectInstance.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"
#include "layout/NiPointer_NiAVObject.h"

// @f4 0x140426410  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ActorValueEvents {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ActorValueEvents();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::BSTArray_dtor_ActorValueEvents()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ActorValueEvents

// @f4 0x140426450  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActivation_EventPtrArray::BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140426490  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_dtor {
struct BSTArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray::BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_dtor

// @f4 0x1404264c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_dtor {
struct BSTArray_NiAVObject_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_NiAVObject_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_NiAVObject_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_NiAVObject_ptr_BSScrapArrayAllocator::BSTArray_NiAVObject_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_dtor

// @f4 0x1404264f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_dtor {
// BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSTArray_TBO_InstanceData_ptr_BSTSmallArrayHeapAllocator_512 {
    void BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_dtor();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 208
};

void BSTArray_TBO_InstanceData_ptr_BSTSmallArrayHeapAllocator_512::BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_dtor()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_dtor

// @f4 0x140426530  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_dtor {
struct BSTArray_TESBoundObject_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESBoundObject_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_TESBoundObject_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_TESBoundObject_ptr_BSScrapArrayAllocator::BSTArray_TESBoundObject_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_dtor

// @f4 0x140426560  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESBoundObject {
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondData;  // BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESBoundObject();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray::BSTArray_dtor_TESBoundObject()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESBoundObject

// @f4 0x1404265a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTTuple_bhkNPCollisionObject {
struct BSTArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSTTuple_bhkNPCollisionObject();
};

void BSScrapArrayAllocator_Deallocate(BSTArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray::BSTArray_dtor_BSTTuple_bhkNPCollisionObject()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSTTuple_bhkNPCollisionObject

// @f4 0x1404265d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_dtor

// @f4 0x140426600  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
struct BSTArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator();
};

void BSScrapArrayAllocator_Deallocate(BSTArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray::BSTArray_dtor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x140426630  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BipedAnim {
void BSTArray_Clear_BipedAnim(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BipedAnim(void* apArg1)
{
    BSTArray_Clear_BipedAnim(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_dtor_BipedAnim

// @f4 0x140426830
namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_dtor {
struct ActorValueEvents_ActorValueChangedEventSink;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct ActorValueEvents_ActorValueChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
struct BSTEventSource_ActorValueEvents_ActorValueChangedEvent {
    BSSpinLock mLock;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray pSinksA;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray pPendingRegistersA;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent::BSTEventSource_ActorValueEvents_ActorValueChangedEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_dtor

// @f4 0x1404268d0
namespace ns_BSTEventSource_Activation_Event_dtor {
struct Activation_EventSink;  // BSTEventSink<Activation::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct Activation_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<Activation::Event>
struct BSTEventSource_Activation_Event {
    BSSpinLock mLock;
    Activation_EventSinkPtrArray pSinksA;
    Activation_EventSinkPtrArray pPendingRegistersA;
    Activation_EventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_Activation_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_Activation_Event::BSTEventSource_Activation_Event_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_Activation_Event_dtor

// @f4 0x1404269d0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint8_t data[56];
};

struct Page {
    Item cBuffer[32];
    Page* pNext;
};

struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32 {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        pHead = next;
    }

    ~BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32();
};

// Drains remaining 56-byte items and releases active and free-list pages.
// src: reasoned name
BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32::~BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32() {
    while (Size != 0) {
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[32]) {
            PopFrontPage(cur, cur->pNext);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    while (pAvail != NULL) {
        Page* next = pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
        pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140426b10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ushort_bool {
struct BSTScatterTableEntry_unsigned_short;
struct BSTScatterTableBase   // the members used here
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    char pad10[0x10];
    BSTScatterTableEntry_unsigned_short* pTable;   // 0x20
};

extern "C" {
void BSTScatterTableKernel_NoOpFunctor_ushort_bool(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_ushort_bool(BSTScatterTableBase* self)
{
    uint8_t* entries = reinterpret_cast<uint8_t*>(self->pTable);
    if (entries) {
        uint32_t count = self->uiSize;
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 8)) {
                BSTScatterTableKernel_NoOpFunctor_ushort_bool(entries, entries + 2);
                *reinterpret_cast<void**>(entries + 8) = nullptr;
            }
            entries += 16;
        }
        void* buf = self->pTable;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
    } else {
        self->uiSize = 0;
        self->uiFree = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ushort_bool

// @f4 0x140426bf0  shared/misc/handletypes.h:144
namespace ns_BSTScatterTableDefaultKVStorage_dtor_RefrAudioUtils {
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" int32_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct BSTScatterTableDefaultKVStorage
{
    uint64_t unk00;
    long* Value;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_RefrAudioUtils(BSTScatterTableDefaultKVStorage* self)
{
    long* refCount = self->Value;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, refCount, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_RefrAudioUtils

// @f4 0x140426c50  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_RefrAudioUtils {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);


// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct BSTScatterTableEntry {
    uint64_t field_0;
    RefCountedBlock* Value;
    void* pNext;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableEntry_dtor_RefrAudioUtils(BSTScatterTableEntry* holder)
{
    RefCountedBlock* block = holder->Value;
    holder->pNext = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_RefrAudioUtils

// @f4 0x140426ce0  bscore/BSTScatterTable.h:753
namespace ns_BSTScatterTableKernel_dtor_RefrAudioUtils {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_RefrAudioUtils()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_RefrAudioUtils

// @f4 0x140426cf0
namespace ns_BSTSmallArray_TBO_InstanceData_64_dtor {
// BSTSmallArray_TBO_InstanceData_64_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSTSmallArray_TBO_InstanceData_ptr_64 {
    void BSTSmallArray_TBO_InstanceData_64_dtor();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 208
};

void BSTSmallArray_TBO_InstanceData_ptr_64::BSTSmallArray_TBO_InstanceData_64_dtor()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_TBO_InstanceData_64_dtor

// @f4 0x140426d30  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_TESObjectREFR {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void ExtraDataList_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_TESObjectREFR(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    ExtraDataList_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_TESObjectREFR

// @f4 0x140426d90  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_RefrAudioUtils {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* buffer, void* object, bool release); // MemoryManager::Deallocate  // src: PDB 1.10.155

// BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer  // src: PDB 1.10.155
void BSTSmartPointer_dtor_RefrAudioUtils(long** smartPtr)
{
    long* pPtr = *smartPtr;                 // intrusive ref count lives at the start of the pointed-to object
    if (pPtr != nullptr && _InterlockedDecrement(pPtr) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_RefrAudioUtils

// @f4 0x140426e30  gamebryo/corelibs/nimain/nitmap.inl:17
namespace ns_NiTMap_dtor_TESObjectREFR {
// NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_vftable[];
extern const void* const NiTMapBase_vftable_DFALL[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_TESObjectREFR(NiTMap* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> (NiTMapBase destructor inlined)
void DestroyNiTMap(NiTMap* map)
{
    map->vtable = NiTMap_vftable;
    NiTMapBase_RemoveAll_TESObjectREFR(map);
    map->vtable = NiTMapBase_vftable_DFALL;
    NiTMapBase_RemoveAll_TESObjectREFR(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_dtor_TESObjectREFR

// @f4 0x140426e70  gamebryo/corelibs/nimain/nitmapbase.inl:34
namespace ns_NiTMapBase_dtor_TESObjectREFR {
uint64_t NiTMapBase_RemoveAll_TESObjectREFR();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_vftable_DFALL[];

uint64_t NiTMapBase_dtor_BSPointerHandle_TESObjectREFR(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_DFALL);
    NiTMapBase_RemoveAll_TESObjectREFR();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    return NiFree_NiMemoryDefines(value3);
}
}   // namespace ns_NiTMapBase_dtor_TESObjectREFR

// @f4 0x140426ed0
namespace ns_BSAnimationGraphEvent_dtor {
// Reference slot released by the shared ref-counted release routine.
struct BSFixedString
{
    void* pData;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct BSAnimationGraphEvent
{
    void*   uiHolderIDC;    // +0x00
    BSFixedString TagC;    // +0x08
    BSFixedString PayloadC;   // +0x10
};

void BSFixedString_dtor(BSFixedString* slot);

// Releases both held references, the second one in tail position.
void BSAnimationGraphEvent_dtor(BSAnimationGraphEvent* self)
{
    BSFixedString_dtor(&self->PayloadC);
    return BSFixedString_dtor(&self->TagC);
}
}   // namespace ns_BSAnimationGraphEvent_dtor

// @f4 0x140426f10
namespace ns_BSTextureExtra_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct BSTextureExtra
{
	char pad00[0x18];
	NiRefObject* spTexture;
};
void NiExtraData_dtor(BSTextureExtra* apThis);

void BSTextureExtra_dtor(BSTextureExtra* apThis)
{
	if (NiRefObject* p18 = apThis->spTexture)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	NiExtraData_dtor(apThis);
}
}   // namespace ns_BSTextureExtra_dtor

// @f4 0x140426f80
namespace ns_CurrentPlaneCollector_dtor {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct CurrentPlaneCollector {
    uint64_t PlanesA_pScrapHeap;
    uint64_t PlanesA_pBuffer;
    uint64_t unk10;
    uint32_t PlanesA_iSize;
    uint32_t unk1c;
    void* spRoot;
};

extern "C" void CurrentPlaneCollector_dtor(CurrentPlaneCollector* self)
{
    void* ref = self->spRoot;
    if (ref != nullptr) {
        long* counter = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8);
        if (_InterlockedDecrement(counter) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vtable[1])(ref);
        }
    }
    if (self->PlanesA_pBuffer != 0) {
        BSScrapArrayAllocator_Deallocate(self);
        self->PlanesA_iSize = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x18);
}
}   // namespace ns_CurrentPlaneCollector_dtor

// @f4 0x140427070
namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void TESObjectREFR_HandleOutfitItemsFunctor_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_dtor

// @f4 0x1404270e0
namespace ns_LOADED_REF_DATA_dtor {
extern "C" {
    void BSModelDB_HandleListHead_Clear(void* param);
}

struct NiAVObject {
    void* vtable;
    uint32_t m_uiRefCount;
};

struct LOADED_REF_DATA {
    void* HandleList;
    NiAVObject* m_spData3D;
};

void LOADED_REF_DATA_dtor(LOADED_REF_DATA* self) {
    NiAVObject* obj = self->m_spData3D;

    if (obj != nullptr) {
        if (_InterlockedDecrement((long*)&obj->m_uiRefCount) == 0) {
            void** vtable_ptr = (void**)obj->vtable;
            typedef void (*DestructorFn)(void*);
            DestructorFn destructor = (DestructorFn)vtable_ptr[1];
            destructor(obj);
        }
    }

    BSModelDB_HandleListHead_Clear(self);
}
}   // namespace ns_LOADED_REF_DATA_dtor

// @f4 0x140427110
namespace ns_OwnedCameraEffectController_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct OwnedCameraEffectController
{
	char pad00[0x18];
	NiRefObject* spAttachRootOverride;
};
void ReferenceEffectController_dtor(OwnedCameraEffectController* apThis);

void OwnedCameraEffectController_dtor(OwnedCameraEffectController* apThis)
{
	if (NiRefObject* p18 = apThis->spAttachRootOverride)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	ReferenceEffectController_dtor(apThis);
}
}   // namespace ns_OwnedCameraEffectController_dtor

// @f4 0x140427150
namespace ns_RemoveOutfitItemsFunctor_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void RemoveOutfitItemsFunctor_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_RemoveOutfitItemsFunctor_dtor

// @f4 0x140427190  shared/tesforms/world/TESObjectREFR.cpp:332
namespace ns_TESObjectREFRFactory_dtor {
struct TESObjectREFRFactory;

struct TESObjectREFRFactory
{
	void** pVtable;
};

extern void* TESObjectREFRFactory_vftable[];
void IFormFactory_UnregisterFormFactory(unsigned char);
void IFormFactory_dtor(TESObjectREFRFactory*);

void TESObjectREFRFactory_dtor(TESObjectREFRFactory* apThis)
{
	apThis->pVtable = TESObjectREFRFactory_vftable;
	IFormFactory_UnregisterFormFactory(0x40);
	IFormFactory_dtor(apThis);
}
}   // namespace ns_TESObjectREFRFactory_dtor

// @f4 0x1404271c0  Havok/common/base/types/hkSignalSlots.hxx:37
namespace ns_hkSignal2_GlobalSlot_operator_new_hknpEventHandlerInput {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc(uint32_t value);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* unknown058;
};

void hkSignal2_GlobalSlot_operator_new_hknpEventHandlerInput()
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->unknown058->blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_new_hknpEventHandlerInput

// @f4 0x1404271f0  shared/water/BGSWaterCollisionManager.h:208
namespace ns_BGSWaterCollisionManager_AutoWater_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BGSWaterCollisionManager_AutoWater_operator_new(uint64_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_operator_new

// @f4 0x140427240  Havok/common/base/types/hkSignalSlots.hxx:37
namespace ns_hkSignal2_GlobalSlot_operator_delete_hknpEventHandlerInput {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_GlobalSlot_operator_delete_hknpEventHandlerInput(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_delete_hknpEventHandlerInput

// @f4 0x140427280  shared/tesforms/world/TESObjectREFR.h:389
namespace ns_TESObjectREFR_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void TESObjectREFR_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_TESObjectREFR_operator_delete

// @f4 0x1404272c0  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_RefrAudioUtils {
// BSTScatterTableEntry_operator_assign_RefrAudioUtils: assigns one record to another, member by member: a 32-bit value, a counted pointer (the new block
// gains a reference first; a block that loses its last reference goes back to the heap) and a 64-bit value. The record,
// the pointer and the block are private stand-ins (the count at +0; fields that are only copied are named by offset);
// MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct RefrAudioUtils_RefrLoopingSoundEntry
{
    long uiRefCount;
};

class BSTSmartPointer_RefrAudioUtils_RefrLoopingSoundEntry
{
public:
    BSTSmartPointer_RefrAudioUtils_RefrLoopingSoundEntry& operator=(const BSTSmartPointer_RefrAudioUtils_RefrLoopingSoundEntry& other)
    {
        RefrAudioUtils_RefrLoopingSoundEntry* ptr = other.pPtr;
        RefrAudioUtils_RefrLoopingSoundEntry* old = pPtr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->uiRefCount);
            pPtr = ptr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                GetMemoryManager().Deallocate(old, false);
        }
        return *this;
    }

    RefrAudioUtils_RefrLoopingSoundEntry* pPtr;
};

struct BSTScatterTableEntry
{
    BSTScatterTableEntry& BSTScatterTableEntry_operator_assign_RefrAudioUtils(const BSTScatterTableEntry& other);

    uint32_t Key;
    BSTSmartPointer_RefrAudioUtils_RefrLoopingSoundEntry Value;
    uint64_t pNext;
};

BSTScatterTableEntry& BSTScatterTableEntry::BSTScatterTableEntry_operator_assign_RefrAudioUtils(const BSTScatterTableEntry& aRhs)
{
    Key = aRhs.Key;
    Value = aRhs.Value;
    pNext = aRhs.pNext;
    return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_RefrAudioUtils

// @f4 0x140427350  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_RefrAudioUtils {
struct RefCounted
{
    long uiRefCount;
};

struct BSTSmartPointer_RefrAudioUtils_RefrLoopingSoundEntry
{
    RefCounted* pPtr;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

BSTSmartPointer_RefrAudioUtils_RefrLoopingSoundEntry* BSTSmartPointer_operator_assign_RefrAudioUtils(BSTSmartPointer_RefrAudioUtils_RefrLoopingSoundEntry* reference, RefCounted** aRhs)
{
    RefCounted* newObject = *aRhs;
    RefCounted* oldObject = reference->pPtr;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->uiRefCount);
        reference->pPtr = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->uiRefCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace ns_BSTSmartPointer_operator_assign_RefrAudioUtils

// @f4 0x1404273c0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiLight_operator_assign_TESObjectREFR {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct NiPointer_NiLight {
    NiRefObject* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
NiPointer_NiLight* NiPointer_NiLight_operator_assign_TESObjectREFR(NiPointer_NiLight* self, NiRefObject* apObject)
{
    NiRefObject* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiLight_operator_assign_TESObjectREFR

// @f4 0x140427400  bsresource/BSResourceEntryDB.h:363
namespace ns_BSResource_RHandleType_operator_assign_TESObjectREFR {
struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_LipSynchAnim(void *apBucket, Entry *apEntry);

extern "C" void *BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[2];          // +0x0000
    unsigned int m_uiCount;             // +0x0030
};

struct EntryDBBase
{
    char             m_pad00[0x2700];
    EntryBucketQueue ReleaseQueue;      // +0x2700
};

struct Holder2
{
    Entry *m_pEntry;

    Holder2 &operator=(Holder2 &aOther);
};

// src: PC_PDB_2019 0x140427400 (distinct copy)
Holder2 &Holder2::operator=(Holder2 &aOther)
{
    Entry *entry = aOther.m_pEntry;
    Entry *old   = m_pEntry;

    if (entry != old)
    {
        aOther.m_pEntry = 0;
        m_pEntry = entry;

        if (old)
        {
            EntryDBBase *db = (EntryDBBase *)BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
            {
                EntryBucketQueue &queue = db->ReleaseQueue;

                unsigned int a[1];
                a[0] = queue.m_uiCount + 1;

                Bucket *bucket = &queue.m_Buckets[a[0] & 1];
                BSResource_EntryQueue_Push_LipSynchAnim(bucket, old);
            }
        }
    }

    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_TESObjectREFR

// @f4 0x140427950  bsdevices/BSInputEnableManager.h:148
namespace ns_BSInputEnableManager_DebugNameFunctor_lambda_9011be17_operator_call {
class PinnedArrayAllocator;
void TESObjectREFR_lambda_9011be17_operator_call(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSInputEnableManager_DebugNameFunctor_lambda_9011be17_operator_call();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSInputEnableManager_DebugNameFunctor_lambda_9011be17_operator_call()
{
    TESObjectREFR_lambda_9011be17_operator_call(allocator);
}
}   // namespace ns_BSInputEnableManager_DebugNameFunctor_lambda_9011be17_operator_call

// @f4 0x140427960  shared/animation/animationsystemmanagerutils.h:42
namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_BSAnimationGraphEvent {
uint64_t BSTArray_Add_BSAnimationGraphEvent(uint64_t, uint64_t);

uint32_t AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_BSAnimationGraphEvent(uint64_t self, uint64_t aspGraph)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aspGraph);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    BSTArray_Add_BSAnimationGraphEvent(value2, value1);
    *reinterpret_cast<uint8_t*>(self + 0x8) = 1;
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_BSAnimationGraphEvent

// @f4 0x140427990  shared/tesforms/world/TESObjectREFR.cpp:19970
namespace ns_AddAliasContainerListFunctor_operator_call {
struct AddAliasContainerListFunctor;
struct ContainerObject;

struct AddAliasContainerListFunctor
{
	char pad00[0x8];
	unsigned __int64 pQuest;
	unsigned int uiAliasID;
};

struct ContainerObject
{
	unsigned int i_count;
	char pad04[0x4];
	unsigned __int64 pObj;
	unsigned __int64 pItemExtra;
};

void AddAliasContainerListFunctor_AddAliasContainerObject(AddAliasContainerListFunctor*, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned int AddAliasContainerListFunctor_operator_call(AddAliasContainerListFunctor* apThis, ContainerObject* apContainerObj)
{
	AddAliasContainerListFunctor_AddAliasContainerObject(apThis, apContainerObj->pObj, apContainerObj->i_count, apContainerObj->pItemExtra, apThis->pQuest, apThis->uiAliasID, 0);
	return BSContainer::Continue;
}
}   // namespace ns_AddAliasContainerListFunctor_operator_call

// @f4 0x140427d40  shared/tesforms/world/TESObjectREFR.cpp:19739
namespace ns_CalcContainerWeight_operator_call_Stack {
class TESBoundObject : public TESForm {};

template <class T>
class BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};


class TESWeightForm {
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};


class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };
};

class TESObjectREFR {
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    // Lets the reference adjust the weight of an item it carries (perks and the like).
    virtual float AdjustItemWeight(TESBoundObject* apObject, const BGSInventoryItem::Stack& arStack, float afWeight,
                                        bool* apModifyWholeStack);
};

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

class BGSInventoryList {
public:
    class InventoryWeightFunctor {
    public:
        virtual ~InventoryWeightFunctor();

        uint64_t uiUnused08;
    };
};

class CalcContainerWeight : public BGSInventoryList::InventoryWeightFunctor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack);

    TESObjectREFR& rRef;
    TESBoundObject* pCurrObj;
    float fItemWeight;
};

// Adds the weight of one stack to the running total; quest items weigh nothing.
// src: PC_PDB_2019 0x140427d40
BSContainer::ForEachResult CalcContainerWeight::operator()(const BGSInventoryItem::Stack& arStack) {
    float fWeight = 0.0f;
    if (!arStack.spExtra->HasQuestObjectAlias()) {
        float fBaseWeight = TESWeightForm::GetFormWeight(pCurrObj, arStack.spExtra->GetInstanceData());
        fBaseWeight = fBaseWeight >= 0.0f ? fBaseWeight : 0.0f;
        uint32_t uinumAdjusted = 0;
        float fadjustedWeight = 0.0f;
        if (pCurrObj && arStack.uiCount > 0) {
            bool bmodifyWholeStack = false;
            fadjustedWeight = rRef.AdjustItemWeight(pCurrObj, arStack, fBaseWeight, &bmodifyWholeStack);
            if (bmodifyWholeStack) {
                uinumAdjusted = arStack.uiCount;
            } else {
                uinumAdjusted = 1;
            }
        }
        fWeight = (arStack.uiCount - uinumAdjusted) * fBaseWeight + uinumAdjusted * fadjustedWeight;
    }
    fItemWeight += fWeight;
    return BSContainer::Continue;
}
}   // namespace ns_CalcContainerWeight_operator_call_Stack

// @f4 0x140427e30  shared/tesforms/world/TESObjectREFR.cpp:19765
namespace ns_CalcContainerWeight_operator_call_TESObjectREFR {
void BGSInventoryList_InventoryWeightFunctor_operator_call();

void CalcContainerWeight_operator_call(void)
{
    BGSInventoryList_InventoryWeightFunctor_operator_call();
    return;
}
}   // namespace ns_CalcContainerWeight_operator_call_TESObjectREFR

// @f4 0x140427e40  shared/tesforms/world/TESObjectREFR.cpp:18537
namespace ns_CollectUsedUniqueIDsVisitor_operator_call_BGSInventoryItem {
void BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(void*, void*);

int CollectUsedUniqueIDsVisitor_operator_call_BGSInventoryItem(void* apArg1, void* arItem)
{
    BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(arItem, apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CollectUsedUniqueIDsVisitor_operator_call_BGSInventoryItem

// @f4 0x140427e60  shared/tesforms/world/TESObjectREFR.cpp:18524
namespace ns_CollectUsedUniqueIDsVisitor_operator_call_ExtraDataList {
struct CollectUsedUniqueIDsVisitor;
struct BSTScatterTableBase;

struct CollectUsedUniqueIDsVisitor
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct BSTScatterTableBase
{
    uint8_t pad0[0x20];
    void* pTable;
};

void ExtraDataList_GetUniqueID(void*, void*, void*);
unsigned char BSTScatterTableKernel_SetAt_ushort_bool_NoOpPreviousValueFunctor(BSTScatterTableBase*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_ushort_bool(BSTScatterTableBase*);
void BSCRC32_GenerateCRC_2(void*, int, int);

int CollectUsedUniqueIDsVisitor_operator_call_ExtraDataList(CollectUsedUniqueIDsVisitor* apThis, void* arExtra)
{
    unsigned int uiignore;
    unsigned short usuniqueID;
    int tmp3;
    unsigned char tmp4;
    char tmp5;
    uiignore = 0;
    usuniqueID = 0;
    ExtraDataList_GetUniqueID(arExtra, &usuniqueID, &uiignore);
    if (usuniqueID != 0)
    {
        tmp4 = 1;
        BSTScatterTableBase* sub = (BSTScatterTableBase*)&apThis->m8;
        BSCRC32_GenerateCRC_2(&tmp3, usuniqueID, 0);
        int value2 = tmp3;
        void* field = sub->pTable;
        void* scratch = &tmp5;
        (&scratch)[0] = &tmp5;
        unsigned char result = BSTScatterTableKernel_SetAt_ushort_bool_NoOpPreviousValueFunctor(sub, field, tmp3, &usuniqueID, &tmp4, scratch);
        if (result == 0)
        {
            do
            {
                BSTScatterTableBase_Rehash_ushort_bool(sub);
                field = sub->pTable;
                void* scratch2 = &tmp5;
                (&scratch2)[0] = &tmp5;
                result = BSTScatterTableKernel_SetAt_ushort_bool_NoOpPreviousValueFunctor(sub, field, value2, &usuniqueID, &tmp4, scratch2);
            } while (result == 0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CollectUsedUniqueIDsVisitor_operator_call_ExtraDataList

// @f4 0x140427f40  shared/tesforms/world/TESObjectREFR.cpp:17797
namespace ns_CompletelyRemoveWornFunctor_operator_call {
extern "C" void BGSObjectInstance_ctor_TESForm(void* self, void* a, uint32_t b);

struct TBO_InstanceData {
    void* vtable;
    volatile long uiRefCount;
};

struct Cls_Inner {
    uint8_t unk00[0x3b0];
    void* (__fastcall* fn3b0)(void* self, void* a, void* b);
};

struct CompletelyRemoveWornFunctor {
    Cls_Inner* rRef;
};

extern "C" void CompletelyRemoveWornFunctor_operator_call(CompletelyRemoveWornFunctor* self, void* apPreviouslyWornObject, void* apEquipSlot)
{
    uint8_t local[16];
    BGSObjectInstance_ctor_TESForm(local, apPreviouslyWornObject, 0);
    Cls_Inner* inner = self->rRef;
    reinterpret_cast<TESObjectREFR*>(inner)->PostRemoveWornObject(*reinterpret_cast<const BGSObjectInstance*>(local), reinterpret_cast<const BGSEquipSlot*>(apEquipSlot));
    TBO_InstanceData* ref = *reinterpret_cast<TBO_InstanceData**>(local + 8);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0) {
            delete reinterpret_cast<TESObjectREFR*>(ref);
        }
    }
}
}   // namespace ns_CompletelyRemoveWornFunctor_operator_call

// @f4 0x140427fa0  shared/tesforms/world/TESObjectREFR.cpp:18364
namespace ns_CopyToListFunctor_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void* self, uint32_t flags);
extern "C" void BGSInventoryList_AddItem_BGSInventoryItem(void* self, void* ptr);

struct CopyToListFunctor {
    uint8_t bWornItems;
    uint8_t unk01[7];
    void* rTargetCopy;
};

extern "C" uint32_t CopyToListFunctor_operator_call(CopyToListFunctor* self, void* arItem)
{
    if (self->bWornItems == 0) {
        if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
            return BSContainer::Continue;
        }
    }
    BGSInventoryList_AddItem_BGSInventoryItem(self->rTargetCopy, arItem);
    return BSContainer::Continue;
}
}   // namespace ns_CopyToListFunctor_operator_call

// @f4 0x140427fe0  shared/tesforms/world/TESObjectREFR.cpp:19669
namespace ns_CountInventoryFunctor_operator_call_TESObjectREFR {
extern "C" void BGSInventoryItem_ForEachStack_CountInventoryFunctor(void* self, void* out);

extern "C" int CountInventoryFunctor_operator_call_TESObjectREFR(CountInventoryFunctor* self, BGSInventoryItem* arItem)
{
    TESBoundObject* node = arItem->pObject;
    if (node->cFormType != 0x38) {
        self->pObject = node;
        BGSInventoryItem_ForEachStack_CountInventoryFunctor(arItem, self);
        self->pObject = nullptr;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CountInventoryFunctor_operator_call_TESObjectREFR

// @f4 0x140428020  shared/tesforms/world/TESObjectREFR.cpp:19648
namespace ns_CountInventoryFunctor_operator_call_Stack {
class TESBoundObject;
struct CountInventoryFunctor {
    TESBoundObject* pObject;
    uint32_t uiCount;
    uint8_t bOnlyCountPlayable;
    uint8_t bOnlyCountEquipped;
};

struct BGSInventoryItem_Stack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spNextStack;
    void* spExtra;
    uint32_t uiCount;
    uint8_t unk24;
};

void* ExtraDataList_GetInstanceData(void* value);
bool CountInventoryFunctor_IsPlayable(CountInventoryFunctor* owner, void* effect, void* computed);

int CountInventoryFunctor_operator_call_Stack(CountInventoryFunctor* owner, BGSInventoryItem_Stack* arStack)
{
    if (owner->bOnlyCountPlayable != 0)
    {
        void* computed = ExtraDataList_GetInstanceData(arStack->spExtra);
        if (!CountInventoryFunctor_IsPlayable(owner, owner->pObject, computed))
            return BSContainer::Continue;
    }

    if (owner->bOnlyCountEquipped == 0 || (arStack->unk24 & 7) != 0)
    {
        uint32_t amount = arStack->uiCount;
        if (amount < 1)
            amount = 1;
        owner->uiCount += amount;
        return BSContainer::Continue;
    }

    return BSContainer::Continue;
}
}   // namespace ns_CountInventoryFunctor_operator_call_Stack

// @f4 0x140428090  shared/tesforms/world/TESObjectREFR.cpp:13867
namespace ns_CullAddonsFunctor_operator_call {
struct RuntimeType
{
    const char* name;
    const RuntimeType* base;
};

struct SceneObject;
struct SceneDispatch
{
    const void* destroy;
    const void* deleteThis;
    const RuntimeType* (*getRuntimeType)(const SceneObject* object);
    const void* inheritedSlots[42];
    void (*setFlag)(SceneObject* object, bool enabled);
};

struct SceneObject
{
    const SceneDispatch* dispatch;
};

extern const RuntimeType BSValueNode_ms_RTTI;

struct CullAddonsFunctor
{
    bool bCull;

    uint32_t CullAddonsFunctor_operator_call(SceneObject* object) const;
};

uint32_t CullAddonsFunctor::CullAddonsFunctor_operator_call(SceneObject* apNode) const
{
    if (apNode)
    {
        const RuntimeType* type = apNode->dispatch->getRuntimeType(apNode);
        if (type)
        {
            do
            {
                if (type == &BSValueNode_ms_RTTI)
                {
                    apNode->dispatch->setFlag(apNode, bCull);
                    return BSVisit::SkipChildren;
                }
                type = type->base;
            } while (type);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_CullAddonsFunctor_operator_call

// @f4 0x140428100  shared/tesforms/world/TESObjectREFR.cpp:7202
namespace ns_CurrentPlaneCollector_operator_call {
extern void* CurrentPlaneCollector_cCurrentPlaneID; // the wanted type

// src: reasoned (an object with its type at 0x10)
struct NiAVObject
{
    uint8_t unk00[0x10];
    void*   m_kName; // 0x10
};

// src: modding community (BSScrapArray<Object*>)
class LocalBSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    int32_t CurrentPlaneCollector_operator_call(NiAVObject* object);
};

// Collects objects of the wanted type: returns 2 after adding one, 0 for others.
int32_t LocalBSScrapArray::CurrentPlaneCollector_operator_call(NiAVObject* apObject)
{
    if (apObject->m_kName == CurrentPlaneCollector_cCurrentPlaneID)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        if (index != 0xFFFFFFFF)
            new (&static_cast<NiAVObject**>(data)[index]) NiAVObject*(apObject);
        return BSVisit::SkipChildren;
    }
    return BSVisit::Continue;
}
}   // namespace ns_CurrentPlaneCollector_operator_call

// @f4 0x1404281f0  shared/tesforms/world/TESObjectREFR.cpp:17469
namespace ns_FindEquippedObjectFunctor_operator_call {
struct TBO_InstanceData
{
    virtual ~TBO_InstanceData() throw();
    long uiRefCount;      // 0x8
};

struct Target
{
    char pad[0x1a];
    uint8_t cFormType;       // 0x1a
};

struct BGSObjectInstance
{
    uint64_t pad;
    TBO_InstanceData* spInstanceData;      // 0x8
};

struct FindEquippedObjectFunctor
{
    Target* pObject;     // 0x00
    uint32_t eBodyPart;                 // 0x08
    uint32_t eFormType;                  // 0x0c
    void* Object_pObject;                   // 0x10

    bool FindEquippedObjectFunctor_operator_call(Target** src);
};

bool BGSInventoryItem_IsEquipped_BIPED_OBJECT(Target** src, uint32_t index) throw();
void* BGSInventoryItem_GetInstanceData(Target** src, int arg) throw();
BGSObjectInstance* BGSObjectInstance_ctor_TESForm(BGSObjectInstance* out, Target* t, void* arg) throw();
void BGSObjectInstance_operator_assign(void** dst, BGSObjectInstance* src) throw();

bool FindEquippedObjectFunctor::FindEquippedObjectFunctor_operator_call(Target** arItem)
{
    if (!pObject || *arItem == pObject)
    {
        if (BGSInventoryItem_IsEquipped_BIPED_OBJECT(arItem, eBodyPart))
        {
            if (!eFormType || (*arItem)->cFormType == eFormType)
            {
                BGSObjectInstance tmp;
                Target* t = *arItem;
                BGSObjectInstance_operator_assign(&Object_pObject, BGSObjectInstance_ctor_TESForm(&tmp, t, BGSInventoryItem_GetInstanceData(arItem, 0)));
                TBO_InstanceData* o = tmp.spInstanceData;
                if (o && _InterlockedDecrement(&o->uiRefCount) == 0)
                    delete o;
            }
        }
    }
    return Object_pObject == 0;
}
}   // namespace ns_FindEquippedObjectFunctor_operator_call

// @f4 0x140428290  shared/tesforms/world/TESObjectREFR.cpp:19573
namespace ns_FindFormIDFunctor_operator_call_BGSInventoryItem {
extern "C" void BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(void* self, void* arg);

struct FindFormIDFunctor_operator_call_BGSInventoryItem_Other {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct FindFormIDFunctor {
    uint32_t uiSearchForID;
    uint8_t bSkipRefHandleCheck;
    uint8_t bFound;
};

extern "C" bool FindFormIDFunctor_operator_call_BGSInventoryItem(FindFormIDFunctor* self, FindFormIDFunctor_operator_call_BGSInventoryItem_Other** arItem)
{
    FindFormIDFunctor_operator_call_BGSInventoryItem_Other* o = *arItem;
    if (o->unk14 == self->uiSearchForID) {
        self->bFound = 1;
    } else if (self->bSkipRefHandleCheck == 0) {
        BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(arItem, self);
    }
    return self->bFound == 0;
}
}   // namespace ns_FindFormIDFunctor_operator_call_BGSInventoryItem

// @f4 0x1404282e0  shared/tesforms/world/TESObjectREFR.cpp:19563
namespace ns_FindFormIDFunctor_operator_call_ExtraDataList {
// FindFormIDFunctor::operator()  // src: PDB 1.10.155

struct NiRefObject
{
    void* __vftable;             // +0x00
    volatile long m_uiRefCount;  // +0x08
};

struct TESObjectREFR
{
    void* __vftable;                    // +0x00
    char pad_08[0x0C];                  // +0x08
    unsigned int iFormID;               // +0x14
    char pad_18[0x08];                  // +0x18
    NiRefObject BSHandleRefObject;      // +0x20
};

struct BSPointerHandle_TESObjectREFR
{
    unsigned int iBits;
};

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

// ExtraDataList::GetOriginalReferenceHandle  // src: PDB 1.10.155
extern "C" BSPointerHandle_TESObjectREFR* ExtraDataList_GetOriginalReferenceHandle(const ExtraDataList* arExtra, BSPointerHandle_TESObjectREFR* href);
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(BSPointerHandle_TESObjectREFR* handle, BSPointerHandleSmartPointer* spref);


unsigned int FindFormIDFunctor_operator_call_ExtraDataList(FindFormIDFunctor* functor, const ExtraDataList* arExtra)
{
    BSPointerHandle_TESObjectREFR handle;
    BSPointerHandleSmartPointer spref;
    unsigned int result = 0;

    BSPointerHandle_TESObjectREFR* handlePtr = ExtraDataList_GetOriginalReferenceHandle(arExtra, &handle);
    spref.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handlePtr, &spref);
    TESObjectREFR* object = spref.m_pObject;
    if (object != nullptr && object->iFormID == functor->uiSearchForID)
        functor->bFound = true;
    result = !functor->bFound;
    if (object != nullptr)
    {
        NiRefObject* refObj = &object->BSHandleRefObject;
        if ((_InterlockedDecrement(&refObj->m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = (void**)refObj->__vftable;
            ((void(__fastcall*)(void*))vtable[1])(refObj);
        }
    }
    return result;
}
}   // namespace ns_FindFormIDFunctor_operator_call_ExtraDataList

// @f4 0x140428360  shared/tesforms/world/TESObjectREFR.cpp:16860
namespace ns_FindOutfitFunctor_operator_call_BGSInventoryItem {
extern "C" void BGSInventoryItem_ForEachExtraList_FindOutfitFunctor(void* self, void* arg);

struct FindOutfitFunctor {
    uint64_t rOutfit;
    void* pTargetObj;
    uint8_t bFound;
};

extern "C" bool FindOutfitFunctor_operator_call(FindOutfitFunctor* self, BGSInventoryItem* arItem)
{
    void* p = self->pTargetObj;
    if (p == nullptr || p == arItem->pObject) {
        BGSInventoryItem_ForEachExtraList_FindOutfitFunctor(arItem, self);
    }
    return self->bFound == 0;
}
}   // namespace ns_FindOutfitFunctor_operator_call_BGSInventoryItem

// @f4 0x140428430  shared/tesforms/world/TESObjectREFR.cpp:1332
namespace ns_FindTextDataFunctor_operator_call_BGSInventoryItem {
struct FindTextDataFunctor;

struct FindTextDataFunctor
{
	char pad00[0x10];
	unsigned int eResult;
};

void BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(unsigned __int64, FindTextDataFunctor*);

unsigned int FindTextDataFunctor_operator_call_BGSInventoryItem(FindTextDataFunctor* apThis, unsigned __int64 arItem)
{
	BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(arItem, apThis);
	return apThis->eResult;
}
}   // namespace ns_FindTextDataFunctor_operator_call_BGSInventoryItem

// @f4 0x140428450  shared/tesforms/world/TESObjectREFR.cpp:1321
namespace ns_FindTextDataFunctor_operator_call_ExtraDataList {
struct FindTextDataFunctor;
struct TESObjectREFR;
struct BSPointerHandle_TESObjectREFR;

struct FindTextDataFunctor
{
    TESObjectREFR* __restrict rExtraRef; // +0x0
    void* pExtraTextDisplayData; // +0x8
    int eResult; // +0x10
};

struct TESObjectREFR
{
    uint8_t pad0[0x28];
    int m_uiRefCount; // +0x28
};

struct BSPointerHandle_TESObjectREFR
{
    int iBits; // +0x0
};

struct Handle
{
    int m0;
    Handle() {}
    Handle(int v) : m0(v) {}
    Handle(const Handle& other) : m0(other.m0) {}
    Handle& operator=(const Handle& other) { m0 = other.m0; return *this; }
};

extern "C" int BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void*, void*);
extern "C" void* ExtraDataList_GetTextData(void*);
extern "C" BSPointerHandle_TESObjectREFR* ExtraDataList_GetOriginalReferenceHandle(void*, void*);

uint32_t FindTextDataFunctor_operator_call_ExtraDataList(FindTextDataFunctor* apArg1, void* arExtra)
{
    __int64 tmp2;
    int scratch;
    Handle handle;
    if (apArg1->rExtraRef != 0 && (apArg1->rExtraRef->m_uiRefCount & 0x3ff) == 0)
    {
        handle = Handle(BSUntypedPointerHandle_21_5_hNull);
    }
    else
    {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&scratch, (apArg1->rExtraRef));
        handle = Handle(scratch);
    }
    BSPointerHandle_TESObjectREFR* result = (BSPointerHandle_TESObjectREFR*)(ExtraDataList_GetOriginalReferenceHandle(arExtra, &tmp2));
    if (result->iBits == handle.m0)
    {
        void* __restrict data = ExtraDataList_GetTextData(arExtra);
        (&apArg1->eResult)[0] = 0;
        apArg1->pExtraTextDisplayData = data;
    }
    return apArg1->eResult;
}
}   // namespace ns_FindTextDataFunctor_operator_call_ExtraDataList

// @f4 0x1404284d0  shared/tesforms/world/TESObjectREFR.cpp:20260
namespace ns_GetKeywordItemCountFunctor_operator_call_TESObjectREFR {
class BGSKeyword;
template <class T, class Allocator> class BSTArray;

namespace BSContainer {
enum ForEachResult { Continue = 1, Stop = 0 };
}

class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* aForm);
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        void* pRefCountOwner;   // 0x00
        void* pExtra;           // 0x08
        Stack* spNextStack;           // 0x10
        void* spExtra;        // 0x18
        uint32_t uiCount;       // 0x20
        uint32_t uiFlags;       // 0x24
        bool HasKeyword(const BGSKeyword* apKeyword, const BGSKeywordForm* apForm) const;
    };
    TESForm* pObject;           // 0x00
    Stack* spStackData;         // 0x08
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arItem);

namespace {
class GetKeywordItemCountFunctor {
public:
    BSTArray<TESForm*, BSScrapArrayAllocator>* pFormsSeen; // 0x00
    BGSKeywordForm* pKeywordForm;                          // 0x08
    const BGSKeyword* pKeyword;                            // 0x10
    TESForm* pCurrentForm;                                 // 0x18
    uint32_t uiCount;                                      // 0x20
    uint32_t uiFormType;                                   // 0x24
    bool bSkipUnowned;                                     // 0x28

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
};

// src: PC_PDB_2019 0x1404284d0
BSContainer::ForEachResult GetKeywordItemCountFunctor::operator()(const BGSInventoryItem& arItem)
{
    pKeywordForm = arItem.pObject ? BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject) : 0;
    if (uiFormType && (!arItem.pObject || arItem.pObject->cFormType != uiFormType))
        return BSContainer::Continue;
    pCurrentForm = arItem.pObject;
    BGSInventoryItem::Stack* pStack = arItem.spStackData;
    for (;;) {
        if (pStack && ((!bSkipUnowned || (pStack->uiFlags & 7))) && pStack->HasKeyword(pKeyword, pKeywordForm)) {
            uiCount += pStack->uiCount;
            if (pFormsSeen)
                AddUnique(*pFormsSeen, pCurrentForm);
        }
        if (!pStack) break;
        pStack = pStack->spNextStack;
    }
    return BSContainer::Continue;
}
}
}   // namespace ns_GetKeywordItemCountFunctor_operator_call_TESObjectREFR

// @f4 0x140428580  shared/tesforms/world/TESObjectREFR.cpp:20247
namespace ns_GetKeywordItemCountFunctor_operator_call_Stack {
struct StackArray;
struct InventoryStack;
struct ItemFilter;
struct InventoryItem;

struct Stack
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t spNextStack;
    InventoryStack* spExtra;
    uint32_t uiCount;
    uint8_t flags;
};

struct StackCounter
{
    StackArray* pOutObjectsA;
    ItemFilter* pBaseKeywords;
    InventoryItem* pKeyword;
    InventoryItem* pCurrObject;
    uint32_t uiCount;
    uint32_t eFormType;
    bool bEquippedOnly;
};

bool BGSInventoryItem_Stack_HasKeyword(const Stack* record, InventoryItem* item, ItemFilter* filter);
uint32_t AddUnique_TESForm_BSScrapArrayAllocator(StackArray* results, InventoryItem* const& item);

uint32_t GetKeywordItemCountFunctor_operator_call_Stack(StackCounter* counter, const Stack* arStack)
{
    if ((!counter->bEquippedOnly || (arStack->flags & 7))
        && BGSInventoryItem_Stack_HasKeyword(arStack, counter->pKeyword, counter->pBaseKeywords))
    {
        counter->uiCount += arStack->uiCount;
        if (counter->pOutObjectsA)
        {
            AddUnique_TESForm_BSScrapArrayAllocator(counter->pOutObjectsA, counter->pCurrObject);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GetKeywordItemCountFunctor_operator_call_Stack

// @f4 0x1404285e0  shared/tesforms/world/TESObjectREFR.cpp:18001
namespace ns_GetWornMaskVisitor_operator_call {
struct GetWornMaskVisitor { unsigned int uiMask; };   // the members used here

bool BGSInventoryItem_IsEquipped_uint(const void* stack, uint32_t index);

class TESForm
{
public:
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual uint32_t GetFilledSlots();
};

class TESBoundObject : public TESForm
{
public:
    uint8_t GetFormComponentType[0x12];
    uint8_t cFormType;
};

struct BGSInventoryItem
{
    TESBoundObject* pObject;
};

uint32_t GetWornMaskVisitor_operator_call(GetWornMaskVisitor* flags, BGSInventoryItem* arItem)
{
    if (arItem->pObject != NULL)
    {
        if (BGSInventoryItem_IsEquipped_uint(arItem, 0))
        {
            TESBoundObject* object = arItem->pObject;
            uint32_t kind = object->cFormType;
            if (kind != 0x22 && (kind < 0x2b || kind > 0x2c))
                flags->uiMask |= object->GetFilledSlots();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GetWornMaskVisitor_operator_call

// @f4 0x140428640  shared/tesforms/world/TESObjectREFR.cpp:19878
namespace ns_HasAliasedObjectFunctor_operator_call {
struct HasAliasedObjectFunctor { bool bFound; };   // the members used here

extern "C" bool BGSInventoryItem_HasExtra(void* self, uint32_t size);

extern "C" int HasAliasedObjectFunctor_operator_call(HasAliasedObjectFunctor* self, void* arItem)
{
    if (BGSInventoryItem_HasExtra(arItem, EXTRA_ALIAS_INSTANCE_ARRAY)) {
        self->bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_HasAliasedObjectFunctor_operator_call

// @f4 0x140428680  shared/tesforms/world/TESObjectREFR.cpp:19838
namespace ns_HasQuestObjectFunctor_operator_call_BGSInventoryItem {
struct BGSInventoryItem;
struct Object2;

struct BGSInventoryItem
{
    uint8_t pad0[0x8];
    void* spStackData;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
};


unsigned char ExtraDataList_HasQuestObjectAlias(void*);

int HasQuestObjectFunctor_operator_call_BGSInventoryItem(HasQuestObjectFunctor* apThis, BGSInventoryItem* arItem)
{
    unsigned int result = 0;
    void* value;
    Object2* cur;
    value = arItem->spStackData;
    cur = (Object2*)value;
    int value3;
    do
    {
        if (cur == 0)
        {
            break;
        }
        value3 = 1;
        if (ExtraDataList_HasQuestObjectAlias(cur->m18) != 0)
        {
            apThis->bFound = 1;
            value3 = result;
        }
        cur = (Object2*)cur->m10;
    } while (value3 == 1);
    result = (apThis->bFound == result);
    return result != 0;
}
}   // namespace ns_HasQuestObjectFunctor_operator_call_BGSInventoryItem

// @f4 0x1404286f0  shared/tesforms/world/TESObjectREFR.cpp:19844
namespace ns_HasQuestObjectFunctor_operator_call_ExtraDataList {
uint64_t ExtraDataList_HasQuestObjectAlias(uint64_t);

uint32_t HasQuestObjectFunctor_operator_call_ExtraDataList(HasQuestObjectFunctor* arg1, uint64_t arExtra)
{
    const uint64_t callResult1 = ExtraDataList_HasQuestObjectAlias(arExtra);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        arg1->bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_HasQuestObjectFunctor_operator_call_ExtraDataList

// @f4 0x140428720  shared/tesforms/world/TESObjectREFR.cpp:18270
namespace ns_InitWornFunctor_operator_call_TESObjectREFR {
namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

enum ENUM_FORM_ID {
    ARMO_ID = 0x1D,
    LIGH_ID = 0x22,
    WEAP_ID = 0x2B,
    AMMO_ID = 0x2C
};

class TESAmmo;

class TESBoundObject {
public:
    void* vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESAmmo : public TESBoundObject {};

class BipedAnim {
public:
    void SetBipedAmmo(TESAmmo* apAmmo);
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(Functor& arFunctor) const;
};

class InitWornFunctor {
public:
    TESObjectREFR& rRef;
    const BSTSmartPointer<BipedAnim>& rspBipedAnim;
    ENUM_FORM_ID eTargetFormType;
    ENUM_FORM_ID eCurrentFormType;
    TESBoundObject* pCurrentObj;
    bool bFavorites;
    bool bOK;

    bool ItemQualifies(const BGSInventoryItem& arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
};

// src: PC_PDB_2019 0x140428720
BSContainer::ForEachResult InitWornFunctor::operator()(const BGSInventoryItem& arItem) {
    if (ItemQualifies(arItem)) {
        bOK = false;
        pCurrentObj = arItem.pObject;
        if (pCurrentObj) {
            ENUM_FORM_ID formType = static_cast<ENUM_FORM_ID>(pCurrentObj->cFormType);
            switch (formType) {
            case ARMO_ID:
            case LIGH_ID:
            case WEAP_ID:
                eCurrentFormType = formType;
                arItem.ForEachStack(*this);
                break;
            case AMMO_ID:
                rspBipedAnim.ptr->SetBipedAmmo(static_cast<TESAmmo*>(pCurrentObj));
                bOK = true;
                return BSContainer::Continue;
            default:
                break;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_InitWornFunctor_operator_call_TESObjectREFR

// @f4 0x1404287b0  shared/tesforms/world/TESObjectREFR.cpp:18213
namespace ns_InitWornFunctor_operator_call_Stack {
struct BGSInventoryItem_Stack;
struct InitWornFunctor;
struct TESObjectREFR;
struct Object4;
struct Object5;
struct Object6;
struct TBO_InstanceData;

struct BGSInventoryItem_Stack
{
    uint8_t pad0[0x18];
    void* spExtra;
    uint8_t pad20[0x4];
    unsigned short usFlags;
};

class TESBoundObject;
struct InitWornFunctor
{
    TESObjectREFR* rRef;
    void* rspBipedAnim;
    uint8_t pad10[0x4];
    int eCurrentFormType;
    TESBoundObject* pCurrentObj;
    uint8_t pad20[0x1];
    unsigned char bOK;
};

struct TESObjectREFR
{
    uint8_t pad0[0xe0];
    Object6* data_pObjectReference;
};

struct Object4
{
    virtual void* vf0(int);
    int uiRefCount;
    uint8_t padc[0x4a];
    unsigned short m56;
};

struct Object5
{
    uint8_t pad0[0x2a6];
    unsigned short m2a6;
};

struct Object6
{
    uint8_t pad0[0x70];
    int m70;
    uint8_t pad74[0x144];
    void* m1b8;
};

struct TBO_InstanceData
{
    virtual void* vf0(int);
    int uiRefCount;
};

struct BGSObjectInstanceT_TESObjectARMO
{
    Object5* pObject;
    Object4* spInstanceData;
};

struct StackObj60
{
    void* currentObject;
    void* __this;
};

struct StackObj50
{
    void* currentObject;
    void* __this;
};

struct BGSObjectInstance
{
    uint8_t pad0[0x8];
    TBO_InstanceData* spInstanceData;
};

void* ExtraDataList_GetInstanceData(void*);
void* BGSObjectInstance_ctor_TESForm(void*, void*, void*);
void* TESObjectARMO_AddToBiped(void*, void*, void*, int, unsigned short);
void* BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_cd15dccd(void*, void*);
void* BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_ea0d1a46(void*, void*);

int InitWornFunctor_operator_call(InitWornFunctor* apThis, BGSInventoryItem_Stack* arStack)
{
    BGSObjectInstance currentObject;
    StackObj50 tmp2;
    int tmp3;
    StackObj60 tmp4;
    int tmp5;
    BGSObjectInstanceT_TESObjectARMO armor;
    void* result;
    void* result2;
    int value3;
    void* result3;
    int value5;
    void* result4;
    Object6* pnpc;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    TBO_InstanceData* value11;
    TBO_InstanceData* value12;
    result = ExtraDataList_GetInstanceData(arStack->spExtra);
    result2 = BGSObjectInstance_ctor_TESForm(&currentObject, apThis->pCurrentObj, result);
    if (apThis->eCurrentFormType != ARMO_ID)
    {
        if (apThis->eCurrentFormType != LIGH_ID)
        {
            if (apThis->eCurrentFormType == WEAP_ID)
            {
                tmp2.currentObject = &currentObject;
                value3 = arStack->usFlags;
                tmp2.__this = apThis;
                tmp3 = value3 & 7;
                result3 = BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_cd15dccd(&tmp3, &tmp2);
            }
        }
        else
        {
            tmp4.currentObject = &currentObject;
            value5 = arStack->usFlags;
            tmp4.__this = apThis;
            tmp5 = value5 & 7;
            result4 = BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_ea0d1a46(&tmp5, &tmp4);
        }
    }
    else
    if (((*(unsigned char*)&arStack->usFlags) & 7) != 0)
    {
        pnpc = apThis->rRef->data_pObjectReference;
        result5 = ExtraDataList_GetInstanceData(arStack->spExtra);
        result6 = BGSObjectInstance_ctor_TESForm(&armor, apThis->pCurrentObj, result5);
        int value10;
        if (armor.spInstanceData != 0)
        {
            value10 = armor.spInstanceData->m56;
        }
        else
        {
            value10 = armor.pObject->m2a6;
        }
        result7 = TESObjectARMO_AddToBiped(&armor, pnpc->m1b8, apThis->rspBipedAnim, pnpc->m70 & 1, value10);
        apThis->bOK = 1;
        value11 = (TBO_InstanceData *)(armor.spInstanceData);
        if (value11 != 0 && _InterlockedDecrement((long*)&value11->uiRefCount) == 0)
        {
            result8 = value11->vf0(1);
        }
    }
    value12 = currentObject.spInstanceData;
    if (value12 != 0 && _InterlockedDecrement((long*)&value12->uiRefCount) == 0)
    {
        result9 = value12->vf0(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_InitWornFunctor_operator_call_Stack

// @f4 0x1404289e0  shared/tesforms/world/TESObjectREFR.cpp:16693
namespace ns_RemoveOutfitItemsFunctor_operator_call_BSTTuple {
// src: PC_PDB_2019 0x1404289e0

// The block of inline elements and capacity of a small dynamic array; the top bit of the
// capacity word says the elements live in the inline block instead of a heap block.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity : 31;   // 0x00
    uint32_t isInline : 1;    // 0x00
    union {
        void* data;           // 0x08 heap block
        int inlineItems[4];   // 0x08 inline elements
    };
};

template <unsigned N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
};

// The array base's constructor and destructor, bound to their addresses in the shared map.
void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

// A dynamic array: the allocator block first, then the element count.
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        allocator.capacity = 0;
        allocator.isInline = 1;
        BSTArrayBase_ctor(&base);
    }

    void Add(T const& arValue) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            T* items = allocator.isInline != 0 ? reinterpret_cast<T*>(allocator.inlineItems) : static_cast<T*>(allocator.data);
            T* slot = items + index;
            if (slot != 0) {
                *slot = arValue;
            }
        }
    }

    void Release() {
        if (allocator.isInline != 0 || allocator.data != 0) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

namespace BSContainer {
enum ForEachResult {
    Continue = 1
};
}

class TESBoundObject;
class TESObjectREFR;

// A handle that refers to a reference; it is returned by value through a caller buffer.
template <class T>
class BSPointerHandle {
public:
    BSPointerHandle(BSPointerHandle const& arOther);
    uint32_t handle;
};

// What a reference drops: the item, how many, why, and where it goes.
class TESObjectREFR {
public:
    typedef BSTArray<int, BSTSmallArrayHeapAllocator<16> > StackIndexArray;

    class RemoveItemData {
    public:
        RemoveItemData(TESBoundObject* apObject, int aCount, int aReason, uint32_t aStackIndex,
                       TESObjectREFR* apMoveTo, NiPoint3 const* apPos, NiPoint3 const* apRot)
            : m_stacks(), m_object(apObject), m_count(aCount), m_reason(aReason),
              m_moveTo(apMoveTo), m_pos(apPos), m_rot(apRot)
        {
            if (aStackIndex != 0xFFFFFFFFu) {
                m_stacks.Add(static_cast<int>(aStackIndex));
            }
        }

        ~RemoveItemData() {}   // the stack list frees itself through the array's own cleanup

        StackIndexArray m_stacks;      // 0x00 the inventory stacks the item is taken from
        TESBoundObject* m_object;      // 0x20
        int m_count;                   // 0x28
        int m_reason;                  // 0x2C
        TESObjectREFR* m_moveTo;       // 0x30
        NiPoint3 const* m_pos;         // 0x38
        NiPoint3 const* m_rot;         // 0x40
    };

    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v005(); virtual void v006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v050(); virtual void v051();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void v076(); virtual void v077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);

    // The reference whose outfit items are being walked, and one outfit slot of its inventory.
    class HandleOutfitItemsFunctor {
    public:
        typedef int SecondData;

        char pad00[0x28];      // 0x08
        TESObjectREFR* refr;   // 0x30
        char pad38[8];         // 0x38
    };
};

// The pair the outfit walk yields: the item and the inventory stack it sits in.
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class RemoveOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor {
public:
    virtual BSContainer::ForEachResult operator()(BSTTuple<TESBoundObject*, SecondData> const& arTuple);
};

BSContainer::ForEachResult RemoveOutfitItemsFunctor::operator()(BSTTuple<TESBoundObject*, SecondData> const& arTuple)
{
    TESObjectREFR::RemoveItemData data(arTuple.first, 1, 0, static_cast<uint32_t>(arTuple.second), 0, 0, 0);
    BSPointerHandle<TESObjectREFR> dropped = refr->RemoveItem(data);
    (void)dropped;
    data.m_stacks.Release();
    return BSContainer::Continue;
}
}   // namespace ns_RemoveOutfitItemsFunctor_operator_call_BSTTuple

// @f4 0x140428ae0  shared/tesforms/world/TESObjectREFR.cpp:16700
namespace ns_RemoveOutfitItemsFunctor_operator_call_BGSInventoryItem {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
    uint32_t unk24;
    void* data;
};

void BGSInventoryItem_ForEachExtraList_TESObjectREFR_HandleOutfitItemsFunctor(Entry* source, Entry* entry);

int RemoveOutfitItemsFunctor_operator_call(Entry* entry, Entry* arItem)
{
    void* data = *reinterpret_cast<void**>(&arItem->unk00);

    entry->count = 0;
    entry->data = data;

    BGSInventoryItem_ForEachExtraList_TESObjectREFR_HandleOutfitItemsFunctor(arItem, entry);

    return BSContainer::Continue;
}
}   // namespace ns_RemoveOutfitItemsFunctor_operator_call_BGSInventoryItem

// @f4 0x140428b60
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_512 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_512(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_512

// @f4 0x140428bb0
namespace ns_BSTEventSink_BSActiveGraphIfInactiveEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSActiveGraphIfInactiveEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSActiveGraphIfInactiveEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSActiveGraphIfInactiveEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BSActiveGraphIfInactiveEvent_scalar_deleting_dtor

// @f4 0x140428c00
namespace ns_BSTEventSink_BSAnimationGraphEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSAnimationGraphEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSAnimationGraphEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSAnimationGraphEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BSAnimationGraphEvent_scalar_deleting_dtor

// @f4 0x140428c50
namespace ns_BSTEventSink_BGSInventoryListEvent_Event_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BGSInventoryListEvent_Event_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BGSInventoryListEvent_Event_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BGSInventoryListEvent_Event_scalar_deleting_dtor

// @f4 0x140428ca0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ushort_bool {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<ushort, bool>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_short_bool {
    uint16_t Key;
    bool Value;
    BSTScatterTableEntry_unsigned_short_bool* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_short_bool* BSTScatterTableEntry_scalar_deleting_dtor_ushort_bool(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_unsigned_short_bool* BSTScatterTableEntry_unsigned_short_bool::BSTScatterTableEntry_scalar_deleting_dtor_ushort_bool(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ushort_bool

// @f4 0x140428cf0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RefrAudioUtils {
struct BSTScatterTableEntry;
struct RefrLoopingSoundEntry;

struct BSTScatterTableEntry
{
    uint8_t pad0[0x8];
    RefrLoopingSoundEntry* Value; // +0x8
    void* pNext; // +0x10
};

struct RefrLoopingSoundEntry
{
    int uiRefCount; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_RefrAudioUtils(BSTScatterTableEntry* apArg1, int apArg2)
{
    RefrLoopingSoundEntry* value = apArg1->Value;
    apArg1->pNext = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RefrAudioUtils

// @f4 0x140428d90
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BipedAnim {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BipedAnim_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct BipedAnim {
    long uiRefCount;
};

struct BSTSmartPointer_BipedAnim {
    BipedAnim* pPtr;

    BSTSmartPointer_BipedAnim* BSTSmartPointer_scalar_deleting_dtor_BipedAnim(unsigned int flags);
};

BSTSmartPointer_BipedAnim* BSTSmartPointer_BipedAnim::BSTSmartPointer_scalar_deleting_dtor_BipedAnim(unsigned int flags) {
    BipedAnim* object = this->pPtr;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0) {
            BipedAnim_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BipedAnim

// @f4 0x140428e30
namespace ns_BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_lambda_9011be17 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSInputEnableManager_DebugNameFunctor_lambda_9011be17_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_lambda_9011be17(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSInputEnableManager_DebugNameFunctor_lambda_9011be17_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_lambda_9011be17

// @f4 0x140428e80
namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_hknpEventHandlerInput {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpEventHandlerInputConstHknpEventConstGlobalSlotVoidCdeclHknpEventHandlerInputConstHknpEventConst; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpEventHandlerInputConstHknpEventConstGlobalSlotVoidCdeclHknpEventHandlerInputConstHknpEventConst(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_hknpEventHandlerInput

// @f4 0x140428ec0
namespace ns_NiTMap_scalar_deleting_dtor_TESObjectREFR {
void NiTMapBase_RemoveAll_TESObjectREFR(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMap_vftable[];
extern const void* const NiTMapBase_vftable_DFALL[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSPointerHandleTESObjectREFRBSUntypedPointerHandle215; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_vftable;
    NiTMapBase_RemoveAll_TESObjectREFR(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_DFALL;
    NiTMapBase_RemoveAll_TESObjectREFR(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_scalar_deleting_dtor_TESObjectREFR

// @f4 0x140428f40
namespace ns_NiTMapBase_scalar_deleting_dtor_TESObjectREFR {
void NiTMapBase_RemoveAll_TESObjectREFR(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMapBase_vftable_DFALL[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBase; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBase(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_DFALL;
    NiTMapBase_RemoveAll_TESObjectREFR(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_TESObjectREFR

// @f4 0x140428fb0
namespace ns_ActorValueOwner_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner() {}
    ActorValueOwner* ActorValueOwner_scalar_deleting_dtor(uint32_t deleteFlags);
};

ActorValueOwner* ActorValueOwner::ActorValueOwner_scalar_deleting_dtor(uint32_t deleteFlags)
{
    this->ActorValueOwner::~ActorValueOwner();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_ActorValueOwner_scalar_deleting_dtor

// @f4 0x140429000
namespace ns_BGSInventoryList_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSInventoryList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSInventoryList_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSInventoryList_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSInventoryList_scalar_deleting_dtor

// @f4 0x140429060
namespace ns_BSHandleRefObject_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern long NiRefObject_ms_uiObjects;    // count of live reference-counted objects

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

class NiRefObject
{
public:
    uint32_t refCount;

    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
};

class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject()
    {
        refCount &= 0x3ff;
    }
};

BSHandleRefObject* BSHandleRefObject_scalar_deleting_dtor(BSHandleRefObject* object, unsigned int flags)
{
    object->BSHandleRefObject::~BSHandleRefObject();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSHandleRefObject_scalar_deleting_dtor

// @f4 0x1404290c0
namespace ns_BSTextureExtra_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);   // MemoryManager::Deallocate
void NiExtraData_dtor(void* object) throw();                            // NiExtraData destructor body

class __declspec(novtable) NiRefObject
{
public:
    virtual ~NiRefObject() {}
    virtual void DeleteThis() throw();

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object && _InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    T* m_pObject;
};

class __declspec(novtable) NiExtraData : public NiRefObject
{
public:
    virtual ~NiExtraData() { NiExtraData_dtor(this); }

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    const char* m_kName;  // 10 (BSFixedString)
};

namespace
{
    // src: RTTI (BSTextureExtra in an anonymous namespace, derived from NiExtraData).
    class __declspec(novtable) BSTextureExtra : public NiExtraData
    {
    public:
        virtual ~BSTextureExtra() throw() {}

        void* ScalarDeletingDestructor(unsigned int flags);

        NiPointer<NiRefObject> texture;  // 18
    };
}

// src: RTTI. BSTextureExtra, virtual slot 0 (scalar deleting destructor).
void* BSTextureExtra::ScalarDeletingDestructor(unsigned int flags)
{
    this->BSTextureExtra::~BSTextureExtra();
    if (flags & 1)
        NiExtraData::operator delete(this);
    return this;
}
}   // namespace ns_BSTextureExtra_scalar_deleting_dtor

// @f4 0x140429130
namespace ns_LOADED_REF_DATA_scalar_deleting_dtor {
struct LOADED_REF_DATA { char pad00[0x8]; layout::NiPointer_NiAVObject m_spData3D; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSModelDB_HandleListHead_Clear(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* LOADED_REF_DATA_scalar_deleting_dtor(LOADED_REF_DATA* self, uint32_t flags) {
    NiAVObject* ref = self->m_spData3D.m_pObject;
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    BSModelDB_HandleListHead_Clear(self);
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_LOADED_REF_DATA_scalar_deleting_dtor

// @f4 0x1404291a0
namespace ns_OwnedCameraEffectController_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void ReferenceEffectController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* OwnedCameraEffectController_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[3]);
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    ReferenceEffectController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_OwnedCameraEffectController_scalar_deleting_dtor

// @f4 0x140429210
namespace ns_RefrAudioUtils_RefrLoopingSoundEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* RefrAudioUtils_RefrLoopingSoundEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_RefrAudioUtils_RefrLoopingSoundEntry_scalar_deleting_dtor

// @f4 0x140429260
namespace ns_TESObjectREFR_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESObjectREFR_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* TESObjectREFR_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TESObjectREFR_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_TESObjectREFR_scalar_deleting_dtor

// @f4 0x1404292c0
namespace ns_TESObjectREFRFactory_scalar_deleting_dtor {
struct TESObjectREFRFactory
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const TESObjectREFRFactory_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESObjectREFRFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

TESObjectREFRFactory* TESObjectREFRFactory_scalar_deleting_dtor(TESObjectREFRFactory* factory, uint32_t deleteFlags)
{
    factory->vtable = TESObjectREFRFactory_vftable;
    IFormFactory_UnregisterFormFactory(0x40);
    IFormFactory_dtor(factory);

    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_TESObjectREFRFactory_scalar_deleting_dtor

// @f4 0x140429350  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ActorValueEvents {
struct Item;

// A BSTArray of item pointers: the heap block, its capacity and the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer to the array; returns its index, or UINT32_MAX when no slot could be added.
uint32_t BSTArray_Add_ActorValueEvents(ItemArray* array, Item* const& aValue)
{
    uint32_t iindex = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                             sizeof(Item*));
    if (iindex != UINT32_MAX)
    {
        Item** slot = static_cast<Item**>(array->data) + iindex;
        if (slot)
        {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_ActorValueEvents

// @f4 0x1404293b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBSAnimationGraphEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBSAnimationGraphEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSAnimationGraphEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSAnimationGraphEvent**>(data)[iindex]) BSTEventSinkBSAnimationGraphEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Add

// @f4 0x140429410  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_CountChangedEvent {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_CountChangedEvent(BSTEventSinkInventoryInterface_CountChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryInterface_CountChangedEventPtrArray::BSTArray_Add_CountChangedEvent(BSTEventSinkInventoryInterface_CountChangedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(data)[iindex]) BSTEventSinkInventoryInterface_CountChangedEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_CountChangedEvent

// @f4 0x140429470  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Add(BSTEventSinkActivation_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkActivation_EventPtrArray::BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Add(BSTEventSinkActivation_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkActivation_Event*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkActivation_Event**>(data)[iindex]) BSTEventSinkActivation_Event*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Add

// @f4 0x1404294d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Add_TESObjectREFR {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_NiAVObject_BSScrapArrayAllocator_Add_TESObjectREFR(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t iindex = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (iindex != uint32_t(-1))
    {
        new (array->elements + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Add_TESObjectREFR

// @f4 0x140429530  bscore/BSTArray.inl:584
namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<512> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 64 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x208
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t iindex = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (iindex != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Add

// @f4 0x1404295b0  bscore/BSTArray.inl:602
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Add_TESObjectREFR {
// src: RTTI (class key)
class TESBoundObject;

class ScrapHeap;

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
struct TESBoundObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(TESBoundObject*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESBoundObjectPtrArrayScrap::Add(TESBoundObject*&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESBoundObject*));
    new (&static_cast<TESBoundObject**>(data)[iindex]) TESBoundObject*(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Add_TESObjectREFR

// @f4 0x140429610  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSTTuple_bhkNPCollisionObject {
// BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObject {
    BSTTupleBhkNPCollisionObjectBhkNPCollisionObject(const BSTTupleBhkNPCollisionObjectBhkNPCollisionObject& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleBhkNPCollisionObjectBhkNPCollisionObject&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap::Add(BSTTupleBhkNPCollisionObjectBhkNPCollisionObject&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBhkNPCollisionObjectBhkNPCollisionObject));
    new (&static_cast<BSTTupleBhkNPCollisionObjectBhkNPCollisionObject*>(data)[iindex]) BSTTupleBhkNPCollisionObjectBhkNPCollisionObject(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSTTuple_bhkNPCollisionObject

// @f4 0x140429670  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_bhkNPCollisionObjectBase {
struct Object;
struct Arg1;
struct BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int;
struct bhkNPCollisionObjectBase;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	bhkNPCollisionObjectBase* First;
	unsigned int Second;
};

struct BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int
{
	bhkNPCollisionObjectBase* First;
	unsigned int Second;
	char pad0c[0x4];
};

struct bhkNPCollisionObjectBase
{
	char pad00[0x8];
	volatile long m_uiRefCount;
};

unsigned int BSTArray_Add_bhkNPCollisionObjectBase(Object* apThis, Arg1* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 0x10);
	BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int* ploc = (BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int*)&((BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	unsigned int v2 = (unsigned int)r0;
	if (ploc)
	{
	ploc->First = amValue->First;
	bhkNPCollisionObjectBase* v3 = amValue->First;
	if (v3)
	{
	_InterlockedIncrement(&v3->m_uiRefCount);
	}
	ploc->First = v3;
	ploc->Second = amValue->Second;
	}
	return v2;
}
}   // namespace ns_BSTArray_Add_bhkNPCollisionObjectBase

// @f4 0x1404296f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Add {
struct ColObjSaveLoad
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t pColObj;  // 18
	uint64_t unk20;  // 20
};

// A scrap-heap array of 0x28-byte entries.
struct EntryStorage
{
	uint32_t BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Add(const ColObjSaveLoad& a_value);

	BSScrapArrayAllocator allocator;  // 00
	BSTArrayBase          base;       // 18
};

void ConstructScrapArrayEntries(EntryStorage* a_storage, uint32_t a_index, uint32_t a_count, const ColObjSaveLoad& a_value);

// src: reasoned - appends a copy of a_value; returns its index, or -1 when the array could not grow.
uint32_t EntryStorage::BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Add(const ColObjSaveLoad& aValue)
{
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
	uint32_t iindex = base.AddUninitialized(functor, allocator.capacity, sizeof(ColObjSaveLoad));
	if (iindex != (uint32_t)-1)
		ConstructScrapArrayEntries(this, iindex, 1, aValue);
	return iindex;
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Add

// @f4 0x140429760  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BipedAnim {

// The object held by an intrusive smart pointer; its first word is the ref count.  // src: PDB 1.10.155
struct BipedAnim
{
    volatile long uiRefCount;
};

// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_BipedAnim
{
    BipedAnim* pPtr;
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    BSTSmartPointer_BipedAnim* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BipedAnimScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_BipedAnim(BipedAnimScrapArray* array, const BSTSmartPointer_BipedAnim* aValue)
{
    ScrapAllocatorFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.pAllocator = &array->allocator;
    uint32_t iindex = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocator.uiAllocSize, 8u);
    if (iindex != 0xFFFFFFFFu)
    {
        BSTSmartPointer_BipedAnim* dest = &array->allocator.pBuffer[iindex];
        if (dest != nullptr)
        {
            dest->pPtr = aValue->pPtr;
            if (aValue->pPtr != nullptr)
                _InterlockedIncrement(&aValue->pPtr->uiRefCount);
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BipedAnim

// @f4 0x1404297d0  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_TESObjectREFR {
void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_TESObjectREFR(PointerBlockPool* pool, void* const* amValue)
{
    void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *amValue;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_TESObjectREFR

// @f4 0x140429800  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Add {
// Ten values copied as one block.
struct EntryData {
    float Rot_m_fW;
    float Rot_m_fX;
    float Rot_m_fY;
    float Rot_m_fZ;
    float LinVel_x;
    float LinVel_y;
    float LinVel_z;
    float AngVel_x;
    float AngVel_y;
    float AngVel_z;
};

// Three flag bytes copied as one block.
struct EntryFlags {
    uint8_t unk0;
    uint8_t unk1;
    uint8_t unk2;
};

// A 0x38-byte record kept in a pooled list.
struct HavokBodySaveLoad {
    uint32_t Pos_x;
    uint32_t Pos_y;
    uint32_t Pos_z;
    EntryData Rot;
    uint8_t cFlags;
    EntryFlags bComponentWritten;
};

// A list of records allocated from fixed-size blocks.
struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32 {
    void* pScrapHeap;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;
    uint32_t Size;

    HavokBodySaveLoad* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Reserve();
    uint32_t BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Add(const HavokBodySaveLoad& entry);
};

// Appends a copy of the entry to the list and returns the new entry's index.
uint32_t BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32::BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Add(const HavokBodySaveLoad& arElem)
{
    HavokBodySaveLoad* slot = BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Reserve();
    if (slot) {
        slot->Pos_x = arElem.Pos_x;
        slot->Pos_y = arElem.Pos_y;
        slot->Pos_z = arElem.Pos_z;
        slot->Rot = arElem.Rot;
        slot->cFlags = arElem.cFlags;
        slot->bComponentWritten = arElem.bComponentWritten;
    }
    return Size - 1;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x1404298a0  shared/tesforms/world/TESObjectREFR.cpp:19933
namespace ns_AddAliasContainerListFunctor_AddAliasContainerObject {
// src: PC_PDB_2019 0x1404298a0
class TESQuest;
class TESGlobal;
class TESObjectCELL;
class BGSPreviewTransformData;
class ScrapHeap;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

enum FormType : unsigned char {
    kLeveledItem = 0x38,
    kActorReference = 0x41
};  // src: modding community

// src: modding community
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFlags;
    FormType formType;
};

// src: modding community
class TESObject : public TESForm {};


namespace BGSMod {
namespace Template {
class Items : public BaseFormComponent {
    BSTArrayHeapAllocator itemAllocator;
    BSTArrayBase items;
};
}
}


// src: PC_PDB_2019 0x1404298a0
class TESBoundObject : public TESObject {
public:
    struct BOUND_DATA {
        short minX, minY, minZ;
        short maxX, maxY, maxZ;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};


template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BGSInventoryListEvent {
public:
    struct Event;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};


// src: modding community
template <class Event>
class BSTEventSource {
    struct SinkArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};

// src: modding community
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

class Actor;
class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer() {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(T* value) {
        if (value != pPtr) {
            if (value)
                value->IncRef();
            if (pPtr)
                pPtr->DecRef();
            pPtr = value;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};  // src: PC_PDB_2019 0x1403fbb00

struct INSTANCE_FILTER;

// src: modding community
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    Actor* AsActor();
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    unsigned short GetCalcLevel(bool) const throw();  // src: PC_PDB_2019 0x14047f570
    void AddInventoryItem(TESBoundObject*, BSTSmartPointer<ExtraDataList>, unsigned int,
        TESObjectREFR*, const INSTANCE_FILTER*, const TESObjectREFR*) throw();  // src: PC_PDB_2019 0x1403fbb00

    TESObjectCELL* parentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {};  // src: modding community

inline Actor* TESObjectREFR::AsActor() {
    return formType == kActorReference ? static_cast<Actor*>(this) : 0;
}  // src: reasoned name from the actor form type

class TESActorBaseData : public BaseFormComponent {
public:
    unsigned short GetLevel() const throw();  // src: PC_PDB_2019 0x1401497f0
};

class TESActorBase : public TESBoundObject, public TESActorBaseData {};  // src: RTTI

static_assert(sizeof(TESBoundObject) == 0x68, "TESBoundObject layout");
static_assert(offsetof(TESObjectREFR, data) + offsetof(OBJ_REFR, objectReference) == 0xe0,
    "Reference base object layout");

class MemoryManager;
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager&>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();
    void Deallocate(void* block, bool aligned) throw();

protected:
    static void UpdateInitState(char*, unsigned int*) throw();
};

// src: RTTI
struct BSIntrusiveRefCounted {
    long refCount;
};

// src: PC_PDB_2019 0x140080410
class BaseExtraList {
    BSExtraData* head;
    BSExtraData** tail;
    void* presence;
};


// src: PC_PDB_2019 0x140080750
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    ExtraDataList() throw();
    ~ExtraDataList() throw();
    void SetFromAlias(TESQuest*, unsigned int) throw();  // src: PC_PDB_2019 0x14008a750

    void IncRef() { _InterlockedIncrement(&refCount); }

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    static void* operator new(size_t size) throw() { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) throw() { MemoryManager::GetSingleton().Deallocate(block, false); }

private:
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

static_assert(sizeof(ExtraDataList) == 0x28, "ExtraDataList layout");

// src: PC_PDB_2019 0x1404298a0
class ContainerItemExtra {
public:
    ~ContainerItemExtra() throw();
    bool IsDefault() const throw();
    void AddToExtraDataList(BSTSmartPointer<ExtraDataList>, TESBoundObject*) const throw();

    TESForm* pOwnerForm;
    union {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
};

// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate() throw();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

void BSTArrayBase_ctor(BSTArrayBase*) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int, unsigned int) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

// src: PC_PDB_2019 0x14015bdb0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(unsigned int reserve) {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, reserve, sizeof(T));
    }

    ~BSTArray() {
        if (this->data) {
            const unsigned int count = size;
            T* items = static_cast<T*>(this->data);
            for (unsigned int index = 0; count > index; ++index)
                items[index].~T();
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned int reserve) : BSTArray<T, BSScrapArrayAllocator>(reserve) {}
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};  // src: PC_PDB_2019 0x1404298a0

struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    TESForm* source;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};  // src: reasoned names from the calculated object passed to inventory

static_assert(sizeof(CALCED_OBJECT) == 0x58, "CALCED_OBJECT layout");

enum LeveledListAllBelowForce {
    kUseListFlags
};  // src: reasoned name from the default leveled-list calculation

class TESLeveledList : public BaseFormComponent {
public:
    void CalculateCurrentFormList(unsigned short, unsigned short, BSScrapArray<CALCED_OBJECT>&,
        LeveledListAllBelowForce, bool, INSTANCE_FILTER*, const char*) throw();  // src: PC_PDB_2019 0x14015bdb0
};

class TESLevItem : public TESBoundObject, public TESLeveledList {};  // src: RTTI

class AddAliasContainerListFunctor {
public:
    void AddAliasContainerObject(TESBoundObject* apObject, int aiCount, ContainerItemExtra* apItemExtra,
        TESQuest* apQuest, unsigned int auiAliasID, const INSTANCE_FILTER* apInstanceFilter) throw();

    TESObjectREFR& rRef;
    TESQuest* pQuest;
    unsigned int uiAliasID;
};

// src: PC_PDB_2019 0x1404298a0
void AddAliasContainerListFunctor::AddAliasContainerObject(TESBoundObject* apObject, int aiCount,
    ContainerItemExtra* apItemExtra, TESQuest* apQuest, unsigned int auiAliasID,
    const INSTANCE_FILTER* apInstanceFilter) throw() {
    if (!apObject)
        return;

    if (apObject->formType == kLeveledItem) {
        BSScrapArray<CALCED_OBJECT> calcobjA(16);
        TESObjectREFR* ref = &rRef;
        Actor* actor = ref->AsActor();
        TESActorBase* actorBase = actor ? static_cast<TESActorBase*>(ref->GetObjectReference()) : 0;
        unsigned short level = actorBase ? actorBase->GetLevel() : ref->GetCalcLevel(true);
        static_cast<TESLevItem*>(apObject)->CalculateCurrentFormList(
            level, static_cast<unsigned short>(abs(aiCount)), calcobjA, kUseListFlags, true, 0, 0);

        unsigned int index = 0;
        if (calcobjA.size) {
            do {
                CALCED_OBJECT& entry = calcobjA[index];
                AddAliasContainerObject(entry.object, entry.count, &entry.itemExtra, apQuest, auiAliasID,
                    &entry.instanceFilter);
            } while (++index < calcobjA.size);
        }
    } else {
        if (apItemExtra && apItemExtra->IsDefault())
            apItemExtra = 0;

        BSTSmartPointer<ExtraDataList> extraList;
        if (apItemExtra || apQuest) {
            extraList = new ExtraDataList;
            if (apItemExtra)
                apItemExtra->AddToExtraDataList(extraList, apObject);
            if (apQuest)
                extraList->SetFromAlias(apQuest, auiAliasID);
        }
        rRef.AddInventoryItem(apObject, extraList, aiCount, 0, apInstanceFilter, 0);
    }
}
}   // namespace ns_AddAliasContainerListFunctor_AddAliasContainerObject

// @f4 0x140429ba0  shared/tesforms/world/TESObjectREFR.h:479
// Does nothing (an empty override or callback).
void TESObjectREFR_AddDynamicIdleCRC()
{
}

// @f4 0x140429bb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ActorValueEvents {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkActorValueEvents_ActorValueChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ActorValueEvents

// @f4 0x140429bf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_BSAnimationGraphEvent {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSAnimationGraphEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSAnimationGraphEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_BSAnimationGraphEvent

// @f4 0x140429c30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CountChangedEvent {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryInterface_CountChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_CountChangedEvent

// @f4 0x140429c70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Activation {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkActivation_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkActivation_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Activation

// @f4 0x140429cb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSource_BSAnimationGraphEvent {
struct BSTEventSourceBSAnimationGraphEvent;  // BSTEventSource<BSAnimationGraphEvent>
class ScrapHeap;

// BSTArray<BSTEventSource<BSAnimationGraphEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSAnimationGraphEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSourceBSAnimationGraphEventPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSourceBSAnimationGraphEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSource_BSAnimationGraphEvent

// @f4 0x140429cf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_AddUninitialized {
struct NiAVObject;  // NiAVObject
class ScrapHeap;

// BSTArray<NiAVObject*, BSScrapArrayAllocator>
struct NiAVObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiAVObjectPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiAVObject*));
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140429d30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TBO_InstanceData {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x200>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_TBO_InstanceData();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_TBO_InstanceData()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_TBO_InstanceData

// @f4 0x140429d70  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_AddUninitialized {
struct TESBoundObject;  // TESBoundObject
class ScrapHeap;

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
struct TESBoundObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESBoundObjectPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESBoundObject*));
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140429db0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HandleOutfitItemsFunctor {
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondData;  // BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>

// BSTArray<BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_HandleOutfitItemsFunctor

// @f4 0x140429df0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_bhkNPCollisionObject {
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObject;  // BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>
class ScrapHeap;

// BSTArray<BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_bhkNPCollisionObject

// @f4 0x140429e30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_bhkNPCollisionObjectBase {
struct BSTTupleNiPointerBhkNPCollisionObjectBaseUint;  // BSTTuple<NiPointer<bhkNPCollisionObjectBase>,uint>
class ScrapHeap;

// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,uint>, BSScrapArrayAllocator>
struct BSTTupleNiPointerBhkNPCollisionObjectBaseUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiPointerBhkNPCollisionObjectBaseUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<NiPointer<bhkNPCollisionObjectBase>,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_bhkNPCollisionObjectBase

// @f4 0x140429e70  bscore/BSTArray.inl:731
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_ColObjSaveLoad;  // `anonymous_namespace'::ColObjSaveLoad
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ColObjSaveLoad, BSScrapArrayAllocator>
struct Anonymous_namespace_ColObjSaveLoadArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ColObjSaveLoadArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(`anonymous_namespace'::ColObjSaveLoad) */);
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140429eb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BipedAnim {
struct BSTSmartPointerBipedAnimBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBipedAnimBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBipedAnimBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BipedAnim

// @f4 0x140429ef0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Allocate {
struct BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512 {
    char m_pad_0x0[0x8];
    void* pAllocator;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Allocate(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->pAllocator, auiSize, auiElemSize, 512); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Allocate

// @f4 0x140429f00  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ushort_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ushort_bool(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ushort_bool

// @f4 0x140429f50  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_RefrAudioUtils {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_RefrAudioUtils(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_RefrAudioUtils(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RefrAudioUtils

// @f4 0x140429fb0  gamebryo/corelibs/nimain/nitdefaultallocator.h:30
namespace ns_DFALL_Allocate_TESObjectREFR {
struct EmptyPairStorage
{
    void* context;
    void* value;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void* MemoryManager_Allocate(void* allocator, size_t size, unsigned int alignment, bool enabled);

// src: reasoned name; allocates a two-pointer record and initializes its value to null.
EmptyPairStorage* AllocateNullPairRecord()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    EmptyPairStorage* object = static_cast<EmptyPairStorage*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 16, 0, false));
    if (object) {
        object->value = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_DFALL_Allocate_TESObjectREFR

// @f4 0x14042a050  shared/tesforms/world/TESObjectREFR.cpp:19729
namespace ns_CalcContainerWeight_CalcItemWeight {
struct CalcContainerWeight { char pad00[0x18]; TESBoundObject* pCurrObj; float fItemWeight; };   // the members used here

extern void BGSInventoryItem_ForEachStack_CalcContainerWeight(void *entry, void *calculator);
// src: RTTI for CalcContainerWeight, reasoned reset and evaluation of one
// entry.
float CalculateContainerEntryWeight(CalcContainerWeight* calculator, BGSInventoryItem* arItem) {
  void *object = arItem->pObject;
  CalcContainerWeight* data = calculator;
  data->fItemWeight = 0.0f;
  data->pCurrObj = reinterpret_cast<TESBoundObject*>(object);
  BGSInventoryItem_ForEachStack_CalcContainerWeight(arItem, calculator);
  return data->fItemWeight;
}
}   // namespace ns_CalcContainerWeight_CalcItemWeight

// @f4 0x14042a080  shared/magic/TESMagicTargetForm.h:42
namespace ns_TESMagicTargetForm_CanBeMagicTarget {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESMagicTargetForm_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

bool TESMagicTargetForm_CanBeMagicTarget(uint64_t apForm)
{
    const uint64_t callResult1 = RTDynamicCast(apForm, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESMagicTargetForm_RTTI_Type_Descriptor), 0);
    return callResult1 != 0;
}
}   // namespace ns_TESMagicTargetForm_CanBeMagicTarget

// @f4 0x14042a0b0  shared/tesforms/world/TESObjectREFR.h:825
namespace ns_TESObjectREFR_CheckForCurrentAliasPackage {
class TESObjectREFR;

int TESObjectREFR_CheckForCurrentAliasPackage(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_CheckForCurrentAliasPackage

// @f4 0x14042a0c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ActorValueEvents {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ActorValueEvents

// @f4 0x14042a0f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSAnimationGraphEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14042a120  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CountChangedEvent {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CountChangedEvent

// @f4 0x14042a150  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActivation_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Clear

// @f4 0x14042a180  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSAnimationGraphEvent {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSAnimationGraphEvent(bool enable);
};

void NiCamera::BSTArray_Clear_BSAnimationGraphEvent(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSAnimationGraphEvent

// @f4 0x14042a1b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_NiAVObject_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_NiAVObject_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Clear

// @f4 0x14042a1e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Clear {
// BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

struct BSTArray_TBO_InstanceData_ptr_BSTSmallArrayHeapAllocator_512 {
    void BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Clear(bool a_freeMemory);

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 208
};

void BSTArray_TBO_InstanceData_ptr_BSTSmallArrayHeapAllocator_512::BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Clear(bool abFreeMemory)
{
    if (ExtendedBuffer.Data()) {
        if (abFreeMemory) {
            ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Clear

// @f4 0x14042a220  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESBoundObject_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESBoundObject_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Clear

// @f4 0x14042a250  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HandleOutfitItemsFunctor {
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondData;  // BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>

// BSTArray<BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HandleOutfitItemsFunctor

// @f4 0x14042a280  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_bhkNPCollisionObject {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSTTuple_bhkNPCollisionObject(bool enable);
};

void NiCamera::BSTArray_Clear_BSTTuple_bhkNPCollisionObject(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_bhkNPCollisionObject

// @f4 0x14042a2b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Clear

// @f4 0x14042a2e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSPointerHandle_Actor(bool enable);
};

void NiCamera::BSTArray_Clear_BSPointerHandle_Actor(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x14042a310  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BipedAnim {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct BipedAnim;
void BipedAnim_dtor(BipedAnim* data);

struct BipedAnim
{
    long uiRefCount;

    ~BipedAnim() { BipedAnim_dtor(this); }

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }
};


struct SharedDataArray : BSScrapArrayAllocator, BSTArrayBase
{
    void BSScrapArrayAllocator_Deallocate();
    void BSTArray_Clear_BipedAnim(bool freeMemory);
};

// Releases every element, optionally frees the block, and empties the array.
void SharedDataArray::BSTArray_Clear_BipedAnim(bool abFreeMemory)
{
    BipedAnim** items = static_cast<BipedAnim**>(data);
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            BipedAnim* item = items[i];
            if (item && _InterlockedDecrement(&item->uiRefCount) == 0)
                delete item;
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BipedAnim

// @f4 0x14042a3c0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[56];
    };

    struct Page {
        Elem cBuffer[32];
        Page* pNext;
    };

    void* pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Elem* pCurrAddPos;
    Elem* pCurrHeadPos;
    uint32_t Size;

    void Clear(bool freePages);
};

void BSTObjectArena::Clear(bool abFreeMemory) {
    while (Size != 0) {
        ++pCurrHeadPos;
        Page* h = pHead;
        if (pCurrHeadPos >= h->cBuffer + 32) {
            Page* nextPage = h->pNext;
            if (h == pCurr) {
                pCurrAddPos = nullptr;
                pCurrHeadPos = nullptr;
                ppTail = &pHead;
                pCurr = nullptr;
            } else {
                pCurrHeadPos = nextPage->cBuffer;
            }
            if (abFreeMemory) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->pNext = pAvail;
                pAvail = pHead;
            }
            pHead = nextPage;
        }
        --Size;
    }

    while (pHead != nullptr) {
        Page* nextPage = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            pCurrHeadPos = nextPage->cBuffer;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = nextPage;
    }

    pCurr = nullptr;
    pCurrAddPos = nullptr;
    pCurrHeadPos = nullptr;
    ppTail = &pHead;

    if (abFreeMemory) {
        while (pAvail != nullptr) {
            Page* pnext = pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
            pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x14042a510  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ClearFront {
struct PagePool;
struct QueueRecord
{
    void* recipient;
    void* callback;
    void* context;
    const void* data;
    size_t dataSize;
    uint64_t sequence;
    uint64_t flags;
};

struct BSTObjectArena_Page
{
    QueueRecord cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32
{
    PagePool* pScrapHeap;
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueRecord* pCurrAddPos;
    QueueRecord* pCurrHeadPos;
    uint32_t Size;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32* queue, BSTObjectArena_Page* page);

void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ClearFront(BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32* queue, bool abFreeMemory)
{
    ++queue->pCurrHeadPos;
    BSTObjectArena_Page*& head = queue->pHead;
    BSTObjectArena_Page* page = head;
    if (queue->pCurrHeadPos >= page->cBuffer + 32)
    {
        BSTObjectArena_Page* next = page->pNext;
        if (page == queue->pCurr)
        {
            queue->ppTail = &head;
            queue->pCurrAddPos = 0;
            queue->pCurrHeadPos = 0;
            queue->pCurr = 0;
        }
        else
        {
            queue->pCurrHeadPos = next->cBuffer;
        }

        if (abFreeMemory)
            BSTObjectArenaScrapAlloc_Deallocate(queue, page);
        else
        {
            page->pNext = queue->pAvail;
            queue->pAvail = head;
        }
        head = next;
    }
    --queue->Size;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x14042a5a0  gamebryo/corelibs/nimain/nitmapbase.inl:197
namespace ns_NiTMapBase_ClearValue_TESObjectREFR {
class TESObjectREFR;
template <unsigned int FreeListBits, unsigned int AgeShift> class BSUntypedPointerHandle;
template <class Object, class Handle> class BSPointerHandle;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;
template <class Allocator, class Key, class Value> class NiTMapBase;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;
typedef NiTMapItem<RefrHandle, RefrHandle> RefrHandleMapItem;
typedef NiTMapBase<DFALL<RefrHandleMapItem>, RefrHandle, RefrHandle> RefrHandleMapBase;

// src: RTTI and CommonLibF4, NiTMapBase::clear_value, slot 4.
extern "C" void NiTMapBase_ClearValue_TESObjectREFR(RefrHandleMapBase*, RefrHandleMapItem*)
{
}
}   // namespace ns_NiTMapBase_ClearValue_TESObjectREFR

// @f4 0x14042a600  shared/tesforms/world/TESObjectREFR.h:1675
namespace ns_TESObjectREFR_CollectPickNodes {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::CollectPickNodes, slot 0xA0.
extern "C" void TESObjectREFR_CollectPickNodes(TESObjectREFR*)
{
}
}   // namespace ns_TESObjectREFR_CollectPickNodes

// @f4 0x14042a610  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSTSmallArrayHeapAllocator_16 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_BSTSmallArrayHeapAllocator_16()
{
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSTSmallArrayHeapAllocator_16

// @f4 0x14042a620  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_ushort_bool {
struct BSTScatterTableEntry_unsigned_short_bool
{
    uint16_t Key;
    uint8_t Value;
    uint8_t unk03;
    uint64_t pNext;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_ushort_bool(BSTScatterTableEntry_unsigned_short_bool* apEntry, uint64_t apNext, uint16_t* aKey, uint8_t* aValue)
{
    if (apEntry != nullptr)
    {
        uint16_t r8_val = *aKey;
        apEntry->Key = r8_val;
        uint8_t r9_val = *aValue;
        apEntry->pNext = apNext;
        apEntry->Value = r9_val;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_ushort_bool

// @f4 0x14042a640  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_RefrAudioUtils {
struct RefrLoopingSoundEntry {
    long uiRefCount;
};

struct BSTScatterTableEntry {
    uint32_t Key;
    RefrLoopingSoundEntry* Value;
    void* pNext;
};

void BSTScatterTableKernel_ConstructEntry_RefrAudioUtils(BSTScatterTableEntry* apEntry, void* apNext, const layout::BSPointerHandle_TESObjectREFR* aKey, RefrLoopingSoundEntry** aValue) {
    if (!apEntry)
        return;

    apEntry->Key = aKey->iBits;
    apEntry->Value = *aValue;

    if (*aValue)
        _InterlockedIncrement(&(*aValue)->uiRefCount);

    apEntry->pNext = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_RefrAudioUtils

// @f4 0x14042a670  shared/tesforms/world/TESObjectREFR.h:902
namespace ns_TESObjectREFR_ConvertScale {
// Factor that turns an incoming scale into the game's scaled units, and the
// fractional part at or above which the scaled value is rounded up.

// Holder for the converted scale. The scale is a 16-bit value, so the rounding
// addition is carried out in 16 bits and wraps there.
struct ScaleField
{
    unsigned short uValue : 16;
};

class TESObjectREFR
{
public:
    unsigned short ConvertScale(float afScale) const;
};

// src: PC_PDB_2019 0x14042a670
unsigned short TESObjectREFR::ConvertScale(float afScale) const
{
    afScale *= 100.0f;

    int iScaled = (int)afScale;
    int iRound = afScale - (float)iScaled >= 0.5f ? 1 : 0;

    ScaleField scaled;
    scaled.uValue = (unsigned short)(iRound + (unsigned short)iScaled);

    return scaled.uValue;
}
}   // namespace ns_TESObjectREFR_ConvertScale

// @f4 0x14042a6a0  bscore/bsstring.h:607
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_CopyFrom {
struct BSStringT_char_256_FixedLengthMemoryManagementPol { char pad00[0x100]; char* pString; char pad108[0x2]; unsigned short sMaxLen; };   // the members used here

void BSStringT_char_256_FixedLengthMemoryManagementPol_CopyFrom(BSStringT_char_256_FixedLengthMemoryManagementPol* self, uint64_t auiDestOffset, const char* apSrcStart, uint64_t auiElemCount)
{
    uint64_t uidestElem = auiElemCount;
    uint64_t available = self->sMaxLen - auiDestOffset;
    if (available < uidestElem)
        uidestElem = available;
    char* pString = self->pString;
    char* pdestStart = pString + auiDestOffset;
    if (apSrcStart + auiElemCount > pdestStart && pString + uidestElem > apSrcStart)
        memmove_s(pdestStart, uidestElem, apSrcStart, auiElemCount);
    else
        memcpy_s(pdestStart, uidestElem, apSrcStart, auiElemCount);
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_CopyFrom

// @f4 0x14042a6f0  shared/tesforms/world/TESObjectREFR.cpp:335
namespace ns_TESObjectREFRFactory_Create {
struct MemoryManager;
struct ObjectReference;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool);
ObjectReference* TESObjectREFR_ctor(void*);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ReferenceHandle*, ObjectReference*);

struct TESObjectREFRFactory {
    ObjectReference* TESObjectREFRFactory_Create();
};

ObjectReference* TESObjectREFRFactory::TESObjectREFRFactory_Create()
{
    const size_t referenceSize = 0x110;
    const size_t referenceAlignment = 16;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, referenceSize, referenceAlignment, true);
    ObjectReference* presult = storage ? TESObjectREFR_ctor(storage) : 0;
    ReferenceHandle handle;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, presult);
    return presult;
}
}   // namespace ns_TESObjectREFRFactory_Create

// @f4 0x14042a760  gamebryo/corelibs/nianimation/NiControllerManager.inl:89
namespace ns_NiControllerManager_DeactivateAll {
struct NiControllerManager {
    uint8_t unk00[0x60];
    void** m_kActiveSequences_m_pBase;
    uint8_t unk68[0x4];
    uint32_t m_kActiveSequences_m_uiUsed;
};

extern "C" void NiControllerManager_DeactivateAll(NiControllerManager* self, float fEaseOutTime)
{
    for (uint32_t ui = 0; ui < self->m_kActiveSequences_m_uiUsed; ++ui) {
        void* pkSequence = self->m_kActiveSequences_m_pBase[ui];
        void** vtable = *reinterpret_cast<void***>(pkSequence);
        typedef void (*Fn)(void*, float, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vtable[0x140 / 8]);
        fn(pkSequence, fEaseOutTime, 0);
    }
}
}   // namespace ns_NiControllerManager_DeactivateAll

// @f4 0x14042a7b0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* pAllocator;
};

void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(pAllocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Deallocate

// @f4 0x14042a7c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ushort_bool {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ushort_bool(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ushort_bool

// @f4 0x14042a800  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RefrAudioUtils {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RefrAudioUtils(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RefrAudioUtils

// @f4 0x14042a850  gamebryo/corelibs/nimain/nitdefaultallocator.h:34
namespace ns_DFALL_Deallocate_TESObjectREFR {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_Deallocate_TESObjectREFR(void*, void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_DFALL_Deallocate_TESObjectREFR

// @f4 0x14042a8a0  gamebryo/corelibs/nimain/nitmap.inl:33
namespace ns_NiTMap_DeleteItem_TESObjectREFR {
struct NiTMapItem { char pad00[0xc]; layout::BSPointerHandle_TESObjectREFR m_val; };   // the members used here

extern "C" void MemoryManager_UpdateInitState(void* self, void* lock);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void NiTMap_DeleteItem_TESObjectREFR(void* self, NiTMapItem* pkItem)
{
    pkItem->m_val.iBits = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkItem, 0);
}
}   // namespace ns_NiTMap_DeleteItem_TESObjectREFR

// @f4 0x14042a920  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_TESObjectREFR {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct RefrLoopingSoundEntry
{
    long uiRefCount;
};

struct BSTScatterTableEntry
{
    void* vtable;
    RefrLoopingSoundEntry* Value;
    void* pNext;

    void BSTScatterTableKernel_DestructEntry_TESObjectREFR();
};

void BSTScatterTableEntry::BSTScatterTableKernel_DestructEntry_TESObjectREFR()
{
    RefrLoopingSoundEntry* previous = Value;
    pNext = 0;
    if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
    }
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_TESObjectREFR

// @f4 0x14042a9b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_Activation {
void BSTArray_DestructItems_Activation()
{
}
}   // namespace ns_BSTArray_DestructItems_Activation

// @f4 0x14042a9c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSAnimationGraphEvent {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSAnimationGraphEvent()
{
}
}   // namespace ns_BSTArray_DestructItems_BSAnimationGraphEvent

// @f4 0x14042a9d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NiAVObject_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_DestructItems

// @f4 0x14042a9e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_DestructItems()
{
}
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_DestructItems

// @f4 0x14042a9f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESBoundObject_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_DestructItems

// @f4 0x14042aa00  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_HandleOutfitItemsFunctor {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_HandleOutfitItemsFunctor()
{
}
}   // namespace ns_BSTArray_DestructItems_HandleOutfitItemsFunctor

// @f4 0x14042aa10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTTuple_bhkNPCollisionObject {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple_bhkNPCollisionObject()
{
}
}   // namespace ns_BSTArray_DestructItems_BSTTuple_bhkNPCollisionObject

// @f4 0x14042aa20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_DestructItems

// @f4 0x14042aa30  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator()
{
}
}   // namespace ns_BSTArray_DestructItems_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x14042aa40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BipedAnim {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BipedAnim {
public:
    long refCount;
    void BipedAnim_dtor() throw();
    ~BipedAnim() { BipedAnim_dtor(); }
    static void operator delete(void* storage) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
};

class ScrapHeap;

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;

template<>
// src: PC_PDB_2019 0x14042aa40
void BSTArray<BipedPtr, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BipedPtr* ploc = static_cast<BipedPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        ploc->~BipedPtr();
}
}   // namespace ns_BSTArray_DestructItems_BipedAnim

// @f4 0x14042aac0  shared/tesforms/world/TESObjectREFR.h:1943
namespace ns_TESObjectREFR_DoMoveToHigh {
// Does nothing (an empty override or callback).
void TESObjectREFR_DoMoveToHigh()
{
}
}   // namespace ns_TESObjectREFR_DoMoveToHigh

// @f4 0x14042aad0  bscore/BSTScatterTable.h:1354
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_RefrAudioUtils(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}

// @f4 0x14042ab00  shared/tesforms/world/TESObjectREFR.cpp:20159
namespace ns_GetBestArmorFunctor_EvaluateObject {
extern uint64_t BGSInventoryItem_IsEquipped_BIPED_OBJECT(uint64_t, uint64_t);
extern uint64_t BGSInventoryItem_IsAnyStackFlagged(uint64_t, uint64_t);
extern void BGSObjectInstance_operator_assign(uint64_t, uint64_t);
extern uint64_t InventoryScoringFunctor_EvaluateObject(uint64_t, uint64_t, uint64_t);

uint64_t GetBestArmorFunctor_EvaluateObject(int64_t self,uint64_t arItem,uint64_t arObject)
{
  char value1;
  uint64_t evaluateObject;

  if (*(char *)&((fields::GetBestArmorFunctor *)self)->bUseCannotWear != '\0') {
    value1 = (char)(BGSInventoryItem_IsAnyStackFlagged((uint64_t)(arItem), (uint64_t)(3)));
    if (value1 != '\0') {
      value1 = (char)(BGSInventoryItem_IsEquipped_BIPED_OBJECT((uint64_t)(arItem), (uint64_t)(*(uint32_t *)&((fields::GetBestArmorFunctor *)self)->eBipedObject)));
      if (value1 != '\0') {
        BGSObjectInstance_operator_assign((uint64_t)(self + 0x10), (uint64_t)(arObject));
        return BSContainer::Stop;
      }
    }
  }
  evaluateObject = InventoryScoringFunctor_EvaluateObject((uint64_t)(self), (uint64_t)(arItem), (uint64_t)(arObject));
  return evaluateObject;
}
}   // namespace ns_GetBestArmorFunctor_EvaluateObject

// @f4 0x14042ab80  shared/tesforms/world/TESObjectREFR.cpp:20092
namespace ns_GetBestWeaponFunctor_EvaluateObject {
extern uint64_t BGSInventoryItem_IsEquipped_BIPED_OBJECT(uint64_t, uint64_t);
extern uint64_t BGSInventoryItem_IsAnyStackFlagged(uint64_t, uint64_t);
extern void BGSObjectInstance_operator_assign(uint64_t, uint64_t);
extern uint64_t InventoryScoringFunctor_EvaluateObject(uint64_t, uint64_t, uint64_t);

uint64_t GetBestWeaponFunctor_EvaluateObject(int64_t self,uint64_t arItem,uint64_t arObject)
{
  char value1;
  uint64_t evaluateObject;

  if (((fields::GetBestWeaponFunctor *)self)->eBipedObject != -1) {
    value1 = (char)(BGSInventoryItem_IsAnyStackFlagged((uint64_t)(arItem), (uint64_t)(3)));
    if (value1 != '\0') {
      value1 = (char)(BGSInventoryItem_IsEquipped_BIPED_OBJECT((uint64_t)(arItem), (uint64_t)(*(uint32_t *)&((fields::GetBestWeaponFunctor *)self)->eBipedObject)));
      if (value1 != '\0') {
        BGSObjectInstance_operator_assign((uint64_t)(self + 0x10), (uint64_t)(arObject));
        return BSContainer::Stop;
      }
    }
  }
  evaluateObject = InventoryScoringFunctor_EvaluateObject((uint64_t)(self), (uint64_t)(arItem), (uint64_t)(arObject));
  return evaluateObject;
}
}   // namespace ns_GetBestWeaponFunctor_EvaluateObject

// @f4 0x14042ac00  shared/tesforms/world/TESObjectREFR.cpp:20039
namespace ns_InventoryScoringFunctor_EvaluateObject {
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual float GetDesirability(void* other, void* origin);
};

struct RangeCandidate {
    TESForm* pObject;
    void* spInstanceData;
};

struct BGSObjectInstance {
    uint64_t pObject;
    uint64_t spInstanceData;
};

void BGSObjectInstance_operator_assign(BGSObjectInstance* handle, const RangeCandidate* candidate);
uint32_t BGSInventoryItem_SumStackCounts(void* source);

// Keeps the farthest candidate that passes the filter.
class InventoryScoringFunctor {
public:
    virtual void EvaluateObject();
    virtual bool Accept(const RangeCandidate* candidate);

    uint32_t InventoryScoringFunctor_EvaluateObject(void* source, const RangeCandidate* candidate);

    TESForm* pUser;
    BGSObjectInstance BestCandidate;
    uint32_t uiBestCandidateCount;
    float fBestScore;
};

uint32_t InventoryScoringFunctor::InventoryScoringFunctor_EvaluateObject(void* arItem, const RangeCandidate* arObject) {
    if (Accept(arObject)) {
        float fcandidateScore = arObject->pObject->GetDesirability(arObject->spInstanceData, pUser);
        if (fcandidateScore > fBestScore) {
            BGSObjectInstance_operator_assign(&BestCandidate, arObject);
            fBestScore = fcandidateScore;
            uiBestCandidateCount = BGSInventoryItem_SumStackCounts(arItem);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_InventoryScoringFunctor_EvaluateObject

// @f4 0x14042acf0  shared/tesforms/world/TESObjectREFR.cpp:18545
namespace ns_CollectUsedUniqueIDsVisitor_FindUnusedID {
struct BSTScatterTableEntry_unsigned_short_bool
{
    uint16_t Key;                     // 0x00
    char pad02[6];
    BSTScatterTableEntry_unsigned_short_bool* pNext;            // 0x08: null when the slot is empty
};

struct CollectUsedUniqueIDsVisitor
{
    char pad00[0xc];
    uint32_t UsedIDMap_uiSize;                // 0x0c: power of two
    char pad10[8];
    BSTScatterTableEntry_unsigned_short_bool* UsedIDMap_pTerminator;        // 0x18
    char pad20[8];
    BSTScatterTableEntry_unsigned_short_bool* UsedIDMap_pTable;         // 0x28

    uint16_t CollectUsedUniqueIDsVisitor_FindUnusedID();
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline BSTScatterTableEntry_unsigned_short_bool* Find(CollectUsedUniqueIDsVisitor* table, BSTScatterTableEntry_unsigned_short_bool* entries, uint32_t hash, uint16_t key)
{
    BSTScatterTableEntry_unsigned_short_bool* result = 0;
    if (entries)
    {
        BSTScatterTableEntry_unsigned_short_bool* entry = &entries[hash & (table->UsedIDMap_uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->UsedIDMap_pTerminator);
        }
    }
    return result;
}

uint16_t CollectUsedUniqueIDsVisitor::CollectUsedUniqueIDsVisitor_FindUnusedID()
{
    uint16_t usretval = 0;
    uint16_t ustest = usretval;
    do
    {
        if (ustest >= 0xffff)
            break;
        ++ustest;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, ustest, 0);
        if (!Find(this, UsedIDMap_pTable, hash, ustest))
            usretval = ustest;
    } while (usretval == 0);
    return usretval;
}
}   // namespace ns_CollectUsedUniqueIDsVisitor_FindUnusedID

// @f4 0x14042ad90  shared/tesforms/world/TESObjectREFR.h:1520
namespace ns_TESObjectREFR_Get3D_bool {
struct TESObjectREFR;

struct TESObjectREFR
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void Get3D();
};


void TESObjectREFR_Get3D_bool(TESObjectREFR* apArg1)
{
    apArg1->Get3D();
}
}   // namespace ns_TESObjectREFR_Get3D_bool

// @f4 0x14042ada0  shared/ai/ActorValueOwner.h:47
namespace ns_ActorValueOwner_GetActorValue {
class ActorValueOwner;
class ActorValueInfo;

// src: RTTI and CommonLibF4, ActorValueOwner::GetActorValue, slot 1.
extern "C" float ActorValueOwner_GetActorValue(const ActorValueOwner*, const ActorValueInfo&)
{
    return 0.0f;
}
}   // namespace ns_ActorValueOwner_GetActorValue

// @f4 0x14042adb0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_ushort_bool {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_ushort_bool(void*);

void BSTHashMapBase_GetAt_ushort_bool(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_ushort_bool(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_ushort_bool

// @f4 0x14042adc0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_TESTopic {
struct BSTScatterTableEntry_TESTopic_ptr_BGSScene_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_TESTopic_ptr_BGSScene_ptr* pNext;
};

struct BSTHashMapBase {
    uint8_t base[0xc];
    uint32_t uiSize;
    uint8_t reserved[8];
    BSTScatterTableEntry_TESTopic_ptr_BGSScene_ptr* pTerminator;
    uint8_t pad[8];
    BSTScatterTableEntry_TESTopic_ptr_BGSScene_ptr* pTable;
};

// Looks up the key (hashed by its pointer bits) and copies the found value to the output; false when absent.
bool BSTHashMapBase_GetAt_TESTopic(BSTHashMapBase* table, const uint64_t* aKey, uint64_t* aValue)
{
    BSTScatterTableEntry_TESTopic_ptr_BGSScene_ptr* result = 0;
    if (table->pTable) {
        uint64_t search = *aKey;
        BSTScatterTableEntry_TESTopic_ptr_BGSScene_ptr* entry = &table->pTable[(uint32_t)(search >> 3) & (table->uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == search) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool found = result != 0;
    if (found) {
        *aValue = result->Value;
    }
    return found;
}
}   // namespace ns_BSTHashMapBase_GetAt_TESTopic

// @f4 0x14042ae20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_ushort_bool {
// A hash node.  src: reasoned name
struct BSTScatterTableEntry_unsigned_short_bool {
    uint16_t Key;    // +0x00
    uint8_t m_pad002[6];
    BSTScatterTableEntry_unsigned_short_bool* pNext;       // +0x08
};

// The hash table.  src: reasoned name
struct Self {
    uint32_t m_uField0;    // +0x00
    uint32_t m_uField4;    // +0x04
    uint8_t m_pad008[8];
    BSTScatterTableEntry_unsigned_short_bool* m_pField10;      // +0x10
};

// Looks the key up in the bucket chain.  src: reasoned name
BSTScatterTableEntry_unsigned_short_bool* BSTScatterTableKernel_GetAt_ushort_bool(Self* self, BSTScatterTableEntry_unsigned_short_bool* apTable, uint32_t aHashValue, uint16_t* aKey)
{
    BSTScatterTableEntry_unsigned_short_bool* found = 0;

    if (apTable)
    {
        BSTScatterTableEntry_unsigned_short_bool* pentry = (BSTScatterTableEntry_unsigned_short_bool*)((char*)apTable + (uint64_t)((self->m_uField4 - 1) & aHashValue) * 0x10);
        if (pentry)
        {
            if (pentry->pNext)
            {
                uint16_t k = *aKey;

                do
                {
                    if (pentry->Key == k)
                    {
                        found = pentry;
                        break;
                    }

                    pentry = pentry->pNext;
                } while (pentry && pentry != self->m_pField10);
            }
        }
    }

    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ushort_bool

// @f4 0x14042ae70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopic_BGSScene_TESObjectREFR_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopic_BGSScene_TESObjectREFR_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopic_BGSScene_TESObjectREFR_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopic_BGSScene_TESObjectREFR_2

// @f4 0x14042aed0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSPointerHandle_RefrAudioUtils_RefrLoopingSoundEntry {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSPointerHandle_RefrAudioUtils_RefrLoopingSoundEntry(BSTScatterTableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSPointerHandle_RefrAudioUtils_RefrLoopingSoundEntry(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry* presult = 0;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPointerHandle_RefrAudioUtils_RefrLoopingSoundEntry

// @f4 0x14042af40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ushort_bool {
// CRC32-style hash used by the engine's keyed lookups.  src: modding community
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t seed);

struct LookupKey {
    uint16_t id;
};

struct BSTScatterTableEntry_unsigned_short_bool {
    uint16_t Key;    // +0
    uint8_t  Value;  // +2
    uint8_t  pad[5]; // +3
    BSTScatterTableEntry_unsigned_short_bool* pNext;   // +8
};

struct BSTScatterTableBase {
    uint8_t  pad0[4];    // +0
    uint32_t uiSize;      // +4
    uint8_t  pad8[8];    // +8
    BSTScatterTableEntry_unsigned_short_bool* pTerminator;        // +0x10
    uint8_t  pad18[8];   // +0x18
    BSTScatterTableEntry_unsigned_short_bool* pTable;    // +0x20
};

// Looks up key->id in the hash table and, on a hit, copies the node's byte.
bool BSTScatterTableBase_GetAtImpl_ushort_bool(BSTScatterTableBase* self, const LookupKey* aKey, uint8_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey->id, 0);

    BSTScatterTableEntry_unsigned_short_bool* found = nullptr;
    BSTScatterTableEntry_unsigned_short_bool* buckets = self->pTable;
    if (buckets) {
        uint32_t index = hash & (self->uiSize - 1);
        BSTScatterTableEntry_unsigned_short_bool* node = buckets + index;
        if (node && node->pNext) {
            do {
                if (node->Key == aKey->id) {
                    found = node;
                    break;
                }
                node = node->pNext;
            } while (node && node != self->pTerminator);
        }
    }

    bool hit = (found != nullptr);
    if (hit) {
        *aValue = found->Value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ushort_bool

// @f4 0x14042b030  shared/ai/ActorValueOwner.h:49
namespace ns_ActorValueOwner_GetBaseActorValue {
// Returns a zero distance.
float ActorValueOwner_GetBaseActorValue()
{
    return 0.0f;
}
}   // namespace ns_ActorValueOwner_GetBaseActorValue

// @f4 0x14042b040  shared/tesforms/world/TESObjectREFR.h:1678
namespace ns_TESObjectREFR_GetBiped_bool {
class BipedAnim;
template <class T> class BSTSmartPointer;

class TESObjectREFR
{
public:
    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const;

private:
    typedef const BSTSmartPointer<BipedAnim>& (*BipedGetter)(const TESObjectREFR*);
    const BipedGetter* virtualMethods;
};

const BSTSmartPointer<BipedAnim>& TESObjectREFR::GetBiped(bool abFirstPerson) const
{
    // The base reference uses the same biped for either perspective.
    const size_t getBipedSlot = 0xA2;
    return virtualMethods[getBipedSlot](this);
}
}   // namespace ns_TESObjectREFR_GetBiped_bool

// @f4 0x14042b050  game/savegame/buffers/BGSSaveGameBuffer.h:51
namespace ns_BGSSaveGameBuffer_GetBufferPosition {
// Stand-in for the pointed-to type until include/ defines it.
struct BGSSaveGameBuffer {
    uint8_t unknown0[20];
    int iBufferPosition;
    int GetBufferPosition();
};

// Reads the value through argument 1.
int BGSSaveGameBuffer::GetBufferPosition() { return iBufferPosition; }
}   // namespace ns_BGSSaveGameBuffer_GetBufferPosition

// @f4 0x14042b080  shared/extradata/ExtraDataObjects.h:218
namespace ns_ExtraDismemberedLimbs_GetCauseofDeath {
// Stand-in for the pointed-to type until include/ defines it.
struct ExtraDismemberedLimbs {
    uint8_t unknown0[64];
    int eCauseofDeath;
    int GetCauseofDeath();
};

// Reads the value through argument 1.
int ExtraDismemberedLimbs::GetCauseofDeath() { return eCauseofDeath; }
}   // namespace ns_ExtraDismemberedLimbs_GetCauseofDeath

// @f4 0x14042b090  gamebryo/corelibs/nianimation/NiControllerManager.inl:149
// movzx eax, byte ptr [rcx + 0xa8]. // src: reasoned name

unsigned char NiControllerManager_GetCumulativeAnimations(void* self, void* a2)
{
    return *(unsigned char *)&((fields::NiControllerManager *)self)->m_bCumulative;
}

// @f4 0x14042b0a0  shared/tesforms/world/TESObjectREFR.h:1934
namespace ns_TESObjectREFR_GetCurrent3D {
struct TESObjectREFR;

struct TESObjectREFR
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void Get3D();
};


void TESObjectREFR_GetCurrent3D(TESObjectREFR* apArg1)
{
    apArg1->Get3D();
}
}   // namespace ns_TESObjectREFR_GetCurrent3D

// @f4 0x14042b0b0  game/ai/PlayerCharacter.h:540
namespace ns_PlayerCharacter_GetCurrentAmmo {
class PlayerCharacter;
extern int BGSEquipIndex_DEFAULT;
void Actor_GetCurrentAmmo(void*, int);

void PlayerCharacter_GetCurrentAmmo(void* apArg1)
{
    Actor_GetCurrentAmmo(apArg1, BGSEquipIndex_DEFAULT);
}
}   // namespace ns_PlayerCharacter_GetCurrentAmmo

// @f4 0x14042b0c0  game/ai/PlayerCharacter.h:1178
namespace ns_PlayerCharacter_GetCurrentCommandTarget {
class TESObjectREFR;
struct PlayerCharacter {
    char m_pad_0x0[0xd28];
    TESObjectREFR* pCommandTarget;
    TESObjectREFR* GetCurrentCommandTarget();
};

TESObjectREFR* PlayerCharacter::GetCurrentCommandTarget() { return pCommandTarget; }
}   // namespace ns_PlayerCharacter_GetCurrentCommandTarget

// @f4 0x14042b0d0  game/ai/AIProcess.h:747
namespace ns_AIProcess_GetCurrentPackage {
class TESPackage;
struct AIProcess {
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    uint64_t pHigh;
    uint64_t CurrentPackage_PackageLock;
    TESPackage* CurrentPackage_pPackage;
    TESPackage* GetCurrentPackage();
};

TESPackage* AIProcess::GetCurrentPackage() {
    return CurrentPackage_pPackage;
}
}   // namespace ns_AIProcess_GetCurrentPackage

// @f4 0x14042b0e0  game/ai/PlayerCharacter.h:538
namespace ns_PlayerCharacter_GetCurrentWeapon {
extern int BGSEquipIndex_DEFAULT;
void Actor_GetCurrentWeapon(void*, void*, int);

void* PlayerCharacter_GetCurrentWeapon(void* apArg1, void* apArg2)
{
    Actor_GetCurrentWeapon(apArg1, apArg2, BGSEquipIndex_DEFAULT);
    return apArg2;
}
}   // namespace ns_PlayerCharacter_GetCurrentWeapon

// @f4 0x14042b200  shared/tesforms/character/TESRace.h:702
namespace ns_TESRace_GetEquipIndex {
// One element of the searched array.  src: reasoned name
// (16-byte entries; the first qword is the handle that is compared)
struct SearchEntry {
    void* item;         // 0x00
    uint8_t pad008[8];  // 0x08
};

// The owning object: the array block sits at +0x5D8.  src: reasoned name
struct SearchOwner {
    uint8_t pad000[0x5d8];        // 0x000
    BSTArrayHeapAllocator alloc;  // 0x5D8
    BSTArrayBase base;            // 0x5E8
};

// Finds the first entry whose handle equals value, stores its index in out and
// returns out.  src: reasoned name (linear handle search; -1 when absent)
int* TESRace_GetEquipIndex(SearchOwner* self, int* out, void* apEquipSlot)
{
    int found = -1;

    for (unsigned int i = 0; i < self->base.size && found == -1; ++i)
    {
        SearchEntry* entries = static_cast<SearchEntry*>(self->alloc.data);
        if (entries[i].item == apEquipSlot)
            found = static_cast<int>(i);
    }

    *out = found;
    return out;
}
}   // namespace ns_TESRace_GetEquipIndex

// @f4 0x14042b270  shared/tesforms/world/TESObjectREFR.h:1459
namespace ns_TESObjectREFR_GetFaceNode {
struct TESObjectREFR;

struct TESObjectREFR
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
};


void TESObjectREFR_GetFaceNode(TESObjectREFR* apArg1)
{
    apArg1->GetFaceNodeSkinned();
}
}   // namespace ns_TESObjectREFR_GetFaceNode

// @f4 0x14042b280  shared/tesforms/world/TESObjectREFR.h:1458
namespace ns_TESObjectREFR_GetFaceNodeSkinned {
class TESObjectREFR;

int TESObjectREFR_GetFaceNodeSkinned(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_GetFaceNodeSkinned

// @f4 0x14042b290  bsaudio/BSAudioManager.h:383
namespace ns_BSAudioManager_GetFlag {
struct BSAudioManager { char pad00[0x20c]; unsigned int uiStateFlags; };   // the members used here

// src: REASONED tests whether any selected bits of the field are set.
bool DwordAt20CHasMaskBits(const BSAudioManager* fields, uint32_t auiFlag) {
    return (fields->uiStateFlags & auiFlag) != 0;
}
}   // namespace ns_BSAudioManager_GetFlag

// @f4 0x14042b2a0  shared/tesforms/world/TESObjectREFR.cpp:341
namespace ns_TESObjectREFRFactory_GetFormID {
enum class ENUM_FORM_ID : int32_t { REFR_ID = 0x40 };
namespace {
class TESObjectREFRFactory;
}

// src: RTTI and the modding community form factory interface.
ENUM_FORM_ID GetFormID(const TESObjectREFRFactory*)
{
    return ENUM_FORM_ID::REFR_ID;
}
}   // namespace ns_TESObjectREFRFactory_GetFormID

// @f4 0x14042b2b0  shared/tesforms/world/TESObjectREFR.cpp:340
namespace ns_TESObjectREFRFactory_GetFormName {
// The display name of the reference factory's product.
const char* TESObjectREFRFactory_GetFormName()
{
    return "Reference";
}
}   // namespace ns_TESObjectREFRFactory_GetFormName

// @f4 0x14042b2c0  shared/extradata/MultiBoundMarkerData.h:51
namespace ns_MultiBoundMarkerData_GetHalfExtents {
class MultiBoundMarkerData;
// Returns the object itself.
void* MultiBoundMarkerData_GetHalfExtents(MultiBoundMarkerData* self) { return self; }
}   // namespace ns_MultiBoundMarkerData_GetHalfExtents

// @f4 0x14042b2d0  game/dialogue/DialogueResponse.h:55
namespace ns_DialogueResponse_GetInterruptPercent {
struct DialogueResponse {
    uint64_t cText;
    uint64_t pAnimFaceArchType;
    uint16_t uiPercent;
    unsigned int GetInterruptPercent();
};

unsigned int DialogueResponse::GetInterruptPercent() {
    return uiPercent;
}
}   // namespace ns_DialogueResponse_GetInterruptPercent

// @f4 0x14042b2e0  shared/misc/BGSInventoryList.h:138
namespace ns_BGSInventoryList_GetItemAt {
struct BGSInventoryList
{
    uint8_t unk00[0x58];
    uintptr_t DataA_pBuffer;
    uint8_t unk58[0x8];
    uint32_t DataA_iSize;
};

extern "C" uintptr_t BGSInventoryList_GetItemAt(const BGSInventoryList* self, uint32_t auiIndex)
{
    if (auiIndex < self->DataA_iSize)
    {
        return self->DataA_pBuffer + ((uintptr_t)auiIndex << 4);
    }

    return 0;
}
}   // namespace ns_BGSInventoryList_GetItemAt

// @f4 0x14042b300  shared/extradata/ExtraDataObjects.h:224
namespace ns_ExtraDismemberedLimbs_GetLastHitLimb {
// Stand-in for the pointed-to type until include/ defines it.
struct ExtraDismemberedLimbs {
    uint8_t unknown0[68];
    int eLastHitLimb;
    int GetLastHitLimb();
};

// Reads the value through argument 1.
int ExtraDismemberedLimbs::GetLastHitLimb() { return eLastHitLimb; }
}   // namespace ns_ExtraDismemberedLimbs_GetLastHitLimb

// @f4 0x14042b310  gamebryo/corelibs/nianimation/NiControllerSequence.inl:330
namespace ns_NiControllerSequence_GetLastTime {
// Object whose stored float this getter returns; fields named at their offsets.
struct NiControllerSequence {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t unk18;
    uint64_t m_pkInterpArray;
    uint64_t m_pkIDTagArray;
    uint64_t unk30;
    uint64_t m_spTextKeys;
    uint64_t unk40;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float GetLastTime() const;
};

static_assert(offsetof(NiControllerSequence, m_fLastTime) == 0x50, "field offset");

// Returns the float stored at offset 0x50.
float NiControllerSequence::GetLastTime() const
{
    return m_fLastTime;
}
}   // namespace ns_NiControllerSequence_GetLastTime

// @f4 0x14042b320  gamebryo/corelibs/nianimation/NiControllerSequence.inl:342
namespace ns_NiControllerSequence_GetLastWeightedTime {
struct NiControllerSequence {
    long long unk00;
    long long unk08;
    long long m_kName;
    long long unk18;
    long long m_pkInterpArray;
    long long m_pkIDTagArray;
    long long unk30;
    long long m_spTextKeys;
    long long unk40;
    long long unk48;
    unsigned char pad50;
    unsigned char pad51;
    unsigned char pad52;
    unsigned char pad53;
    float m_fWeightedLastTime;
    float GetLastWeightedTime();
};

float NiControllerSequence::GetLastWeightedTime()
{
    return m_fWeightedLastTime;
}
}   // namespace ns_NiControllerSequence_GetLastWeightedTime

// @f4 0x14042b330  gamebryo/corelibs/nianimation/NiControllerSequence.inl:324
namespace ns_NiControllerSequence_GetLength {
struct NiControllerSequence;

struct NiControllerSequence
{
	char pad00[0x44];
	float m_fFrequency;
	float m_fBeginKeyTime;
	float m_fEndKeyTime;
    float GetLength();
};

float NiControllerSequence::GetLength()
{

	return (m_fEndKeyTime - m_fBeginKeyTime) / m_fFrequency;
}
}   // namespace ns_NiControllerSequence_GetLength

// @f4 0x14042b340  shared/tesforms/objects/BGSMovableStatic.h:83
namespace ns_BGSMovableStatic_GetLoopingSound {
class BGSSoundDescriptorForm;
struct BGSMovableStatic {
    uint8_t pad0[0x118];
    BGSSoundDescriptorForm* pSoundLoop;
    BGSSoundDescriptorForm* GetLoopingSound();
};

BGSSoundDescriptorForm* BGSMovableStatic::GetLoopingSound()
{
    return pSoundLoop;
}
}   // namespace ns_BGSMovableStatic_GetLoopingSound

// @f4 0x14042b350  shared/tesforms/objects/TESObjectACTI.h:193
namespace ns_TESObjectACTI_GetLoopingSound {
class BGSSoundDescriptorForm;
struct TESObjectACTI {
    char m_pad_0x0[0x128];
    BGSSoundDescriptorForm* pSoundLoop;
    BGSSoundDescriptorForm* GetLoopingSound();
};

BGSSoundDescriptorForm* TESObjectACTI::GetLoopingSound() { return pSoundLoop; }
}   // namespace ns_TESObjectACTI_GetLoopingSound

// @f4 0x14042b360  gamebryo/corelibs/nimain/NiTimeController.inl:54
namespace ns_NiTimeController_GetManagerControlledBit {
// An object with packed flags at +0x10.  src: reasoned name
struct NiTimeController {
    char unknown000[0x10];
    uint16_t m_uFlags;

    uint32_t NiTimeController_GetManagerControlledBit() const;
};

// The 1-bit field at bit 5.
uint32_t NiTimeController::NiTimeController_GetManagerControlledBit() const
{
    return (m_uFlags >> 5) & 1;
}
}   // namespace ns_NiTimeController_GetManagerControlledBit

// @f4 0x14042b370  shared/ai/ActorValueOwner.h:53
namespace ns_ActorValueOwner_GetModifier {
// Always returns zero.
float ActorValueOwner_GetModifier()
{
    return 0.0f;
}
}   // namespace ns_ActorValueOwner_GetModifier

// @f4 0x14042b380  shared/formcomponents/TESForm.h:544
namespace ns_TESForm_GetMustBeVisibleDistant {
struct TESForm
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
    unsigned char GetMustBeVisibleDistant() const;
};
unsigned char TESForm::GetMustBeVisibleDistant() const
{
    unsigned char bits = static_cast<unsigned char>(iFormFlags >> 15);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetMustBeVisibleDistant

// @f4 0x14042b390  shared/tesforms/world/TESObjectREFR.h:556
namespace ns_TESObjectREFR_GetMustUpdate {
// TESObjectREFR_GetMustUpdate: calls virtual function 37 of the object held at +0xE0.
// src: reasoned (name unknown)
class TESBoundObject {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();  // 128
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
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
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    TESBoundObject* data_pObjectReference;  // E0

    void TESObjectREFR_GetMustUpdate();
};

void TESObjectREFR::TESObjectREFR_GetMustUpdate()
{
    data_pObjectReference->GetMustUpdate();
}
}   // namespace ns_TESObjectREFR_GetMustUpdate

// @f4 0x14042b3b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ushort_bool {
struct BSTScatterTableEntry_unsigned_short_bool
{
    uint64_t value;     // 00
    BSTScatterTableEntry_unsigned_short_bool* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry_unsigned_short_bool* BSTScatterTableKernel_GetNewEntry_ushort_bool(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_short_bool* apTable)
{
    BSTScatterTableEntry_unsigned_short_bool* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_unsigned_short_bool* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ushort_bool

// @f4 0x14042b400  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_RefrAudioUtils {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_RefrAudioUtils(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_RefrAudioUtils(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RefrAudioUtils

// @f4 0x14042b4d0  shared/ai/ActorValueOwner.h:48
namespace ns_ActorValueOwner_GetPermanentActorValue {
class ActorValueOwner;
class ActorValueInfo;

// src: RTTI and CommonLibF4, ActorValueOwner::GetPermanentActorValue, slot 2.
extern "C" float ActorValueOwner_GetPermanentActorValue(const ActorValueOwner*, const ActorValueInfo&)
{
    return 0.0f;
}
}   // namespace ns_ActorValueOwner_GetPermanentActorValue

// @f4 0x14042b4e0  shared/formcomponents/TESForm.h:532
namespace ns_TESForm_GetPersistentFlag {
uint8_t TESForm_GetPersistentFlag(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace ns_TESForm_GetPersistentFlag

// @f4 0x14042b4f0  bssystem/BSTSmartPointer.h:74
namespace ns_GetPtr_BShkbAnimationGraph {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t pPtr;
};

// Reads the value through argument 1.
uint64_t GetPtr_BShkbAnimationGraph(Owner* aPtr) { return aPtr->pPtr; }
}   // namespace ns_GetPtr_BShkbAnimationGraph

// @f4 0x14042b500  game/dialogue/DialogueItem.h:61
namespace ns_DialogueItem_GetQuest {
class TESQuest;
struct DialogueItem {
    uint64_t lResponses_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pInfo;
    uint64_t pTopic;
    TESQuest* pQuest;
    TESQuest* GetQuest();
};

TESQuest* DialogueItem::GetQuest() {
    return pQuest;
}
}   // namespace ns_DialogueItem_GetQuest

// @f4 0x14042b510  shared/tesforms/world/TESObjectREFR.h:578
namespace ns_TESObjectREFR_GetRefOriginalPersistent {
struct TESObjectREFR
{
	char pad00[0x18];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
    bool GetRefOriginalPersistent() const;
};

bool TESObjectREFR::GetRefOriginalPersistent() const
{
	return ucField;
}
}   // namespace ns_TESObjectREFR_GetRefOriginalPersistent

// @f4 0x14042b520  shared/tesforms/world/TESObjectREFR.h:580
namespace ns_TESObjectREFR_GetRefPermanentlyDeleted {
// Only the field this accessor reads is declared: the object's flag word sits at +0x18.
struct TESObjectREFR
{
    unsigned char reserved[0x18];
    unsigned short sInGameFormFlags;
    unsigned char GetRefPermanentlyDeleted() const;
};

// Bit 7 of the flag word, widened to 0 or 1.
unsigned char TESObjectREFR::GetRefPermanentlyDeleted() const
{
    return ((sInGameFormFlags >> 7) & 1) != 0;
}
}   // namespace ns_TESObjectREFR_GetRefPermanentlyDeleted

// @f4 0x14042b530  shared/tesforms/world/TESObjectREFR.h:1533
namespace ns_TESObjectREFR_GetRefSearchForLights {
struct LOADED_REF_DATA
{
    uint8_t  unk00[0x20];
    uint16_t unkLow : 14; // 0x20
    uint16_t bit14 : 1;
    uint16_t unkHigh : 1;
    bool IsBit14() const { return bit14 ? true : false; }
};

// Reasoned: bit 14 of the data at 0xf0 (false without data).
struct TESObjectREFR
{
    bool TESObjectREFR_GetRefSearchForLights() const;

    uint8_t             unk00[0xf0];
    LOADED_REF_DATA* data; // 0xf0
};

bool TESObjectREFR::TESObjectREFR_GetRefSearchForLights() const
{
    if (data)
        return data->IsBit14();
    return false;
}
}   // namespace ns_TESObjectREFR_GetRefSearchForLights

// @f4 0x14042b550  shared/formcomponents/TESForm.h:551
namespace ns_TESForm_GetResetDestruct {
struct TESForm
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
    unsigned char GetResetDestruct() const;
};
unsigned char TESForm::GetResetDestruct() const
{
    unsigned char bits = static_cast<unsigned char>(iFormFlags >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetResetDestruct

// @f4 0x14042b560  shared/formcomponents/TESActorBaseData.h:270
namespace ns_TESActorBaseData_GetRespawn {
struct TESActorBaseData
{
    unsigned __int64 unk00;
    unsigned int actorData_iActorBaseFlags;
    unsigned char GetRespawn() const;
};
unsigned char TESActorBaseData::GetRespawn() const
{
    unsigned char bits = static_cast<unsigned char>(actorData_iActorBaseFlags >> 3);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESActorBaseData_GetRespawn

// @f4 0x14042b570  shared/tesforms/objects/TESObjectCONT.h:118
namespace ns_TESObjectCONT_GetRespawn {
// Reasoned: bit 1 of the signed flag byte at 0x149.
struct TESObjectCONT
{
    bool TESObjectCONT_GetRespawn() const;

    uint8_t unk000[0x149];
    char    Data; // 0x149
};

bool TESObjectCONT::TESObjectCONT_GetRespawn() const
{
    return (((uint32_t)Data >> 1) & 1) ? true : false;
}
}   // namespace ns_TESObjectCONT_GetRespawn

// @f4 0x14042b580  game/savegame/buffers/BGSLoadFormBuffer.h:83
namespace ns_BGSLoadFormData_GetRevertOnly {
struct BGSLoadFormData
{
	char pad00[0x20];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
    bool GetRevertOnly() const;
};

bool BGSLoadFormData::GetRevertOnly() const
{
	return ucField;
}
}   // namespace ns_BGSLoadFormData_GetRevertOnly

// @f4 0x14042b590  game/savegame/BGSSaveLoadGame.h:160
namespace ns_BGSSaveLoadGame_GetSaveGameSaving {
struct BGSSaveLoadGame
{
    unsigned __int64 SavedFiles_FileA_pBuffer;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 SavedFiles_SmallFileA_pBuffer;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 WorldspaceFormIDMap_FormIDToIndexMap_pTerminator;
    unsigned __int64 unk50;
    unsigned __int64 WorldspaceFormIDMap_FormIDToIndexMap_pTable;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 WorldspaceFormIDMap_IndexToFormIDMap_pTerminator;
    unsigned __int64 unk80;
    unsigned __int64 WorldspaceFormIDMap_IndexToFormIDMap_pTable;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 QueuedInitPackageLocationsActorMap_pTerminator;
    unsigned __int64 unkb8;
    unsigned __int64 QueuedInitPackageLocationsActorMap_pTable;
    unsigned __int64 QueuedMoveToEditorLocationArray_pBuffer;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 ReferencesMap_MovedReferencesMap_pTerminator;
    unsigned __int64 unk100;
    unsigned __int64 ReferencesMap_MovedReferencesMap_pTable;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 ReferencesMap_InteriorReferencesMap_pTerminator;
    unsigned __int64 unk130;
    unsigned __int64 ReferencesMap_InteriorReferencesMap_pTable;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 ReferencesMap_WorldspaceReferencesMap_pTerminator;
    unsigned __int64 unk160;
    unsigned __int64 ReferencesMap_WorldspaceReferencesMap_pTable;
    unsigned __int64 ReferencesMap_Lock;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 ChangedFormIDMap_pTerminator;
    unsigned __int64 unk198;
    unsigned __int64 ChangedFormIDMap_pTable;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 ReconstructForms_pTerminator;
    unsigned __int64 unk1c8;
    unsigned __int64 ReconstructForms_pTable;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 FormIDMap_FormIDToIndexMap_pTerminator;
    unsigned __int64 unk2d8;
    unsigned __int64 FormIDMap_FormIDToIndexMap_pTable;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 FormIDMap_IndexToFormIDMap_pTerminator;
    unsigned __int64 unk308;
    unsigned __int64 FormIDMap_IndexToFormIDMap_pTable;
    unsigned __int64 unk318;
    unsigned __int64 History_Notes_pBuffer;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 FormDataArray_pBuffer;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 pChangesMap;
    unsigned __int64 pOldChangesMap;
    unsigned int iGlobalFlags;
    unsigned char GetSaveGameSaving() const;
};
unsigned char BGSSaveLoadGame::GetSaveGameSaving() const
{
    unsigned char bits = static_cast<unsigned char>(iGlobalFlags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSSaveLoadGame_GetSaveGameSaving

// @f4 0x14042b5a0  shared/tesforms/character/TESTopic.h:394
namespace ns_TESTopic_GetSceneforTopic {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0


struct HashMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry* eolPtr;
    unsigned long long unk20;
    HashEntry* entries;

    HashEntry* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap TESTopic_AllTopicInSceneMap;

unsigned long long TESTopic_GetSceneforTopic(unsigned long long key)
{
    unsigned long long value = 0;
    TESTopic_AllTopicInSceneMap.GetAt(key, value);
    return value;
}
}   // namespace ns_TESTopic_GetSceneforTopic

// @f4 0x14042b600  shared/tesforms/world/TESObjectREFR.cpp:18308
namespace ns_InitWornFunctor_GetShouldAttemptVisitFavorite {
class TESForm;
struct BIPOBJECT
{
    TESForm* Parent_pObject;
    uint8_t unknown008[0x50];
};

struct BipedAnim
{
    uint8_t unknown000[0x10];
    BIPOBJECT unknown010[1];
};

struct BSTSmartPointer_BipedAnim
{
    BipedAnim* pPtr;
};

struct InitWornFunctor
{
    uint8_t unknown000[8];
    BSTSmartPointer_BipedAnim* rspBipedAnim;
};

struct Object
{
    uint8_t unknown000[0x1a];
    uint8_t cFormType;
    uint8_t unknown01b[0x2b4];
    int8_t index;
};

extern int32_t weaponToBipedObject[1];

bool InitWornFunctor_GetShouldAttemptVisitFavorite(const InitWornFunctor* holder, Object* apObj)
{
    if (apObj->cFormType == 0x2b)
    {
        BSTSmartPointer_BipedAnim* table = holder->rspBipedAnim;
        BipedAnim* list = table->pPtr;
        if (list != NULL)
        {
            int8_t index = apObj->index;
            BIPOBJECT* pbipedObject = &list->unknown010[weaponToBipedObject[index]];
            if ((pbipedObject != NULL && pbipedObject->Parent_pObject != NULL) || index == 8)
                return false;
        }
    }
    return true;
}
}   // namespace ns_InitWornFunctor_GetShouldAttemptVisitFavorite

// @f4 0x14042b650  gamebryo/corelibs/nimain/nitset.inl:43
namespace ns_NiTSet_GetSize_NiControllerSequence_NiTMallocInterface {
// Stand-in for the pointed-to type until include/ defines it.
struct NiTSet {
    uint8_t unknown0[12];
    int m_uiUsed;
};

// Reads the value through argument 1.
int NiTSet_GetSize_NiControllerSequence_NiTMallocInterface(NiTSet* p) { return p->m_uiUsed; }
}   // namespace ns_NiTSet_GetSize_NiControllerSequence_NiTMallocInterface

// @f4 0x14042b660  shared/tesforms/objects/BGSAddonNode.h:60
namespace ns_BGSAddonNode_GetSound {
class BGSSoundDescriptorForm;
struct BGSAddonNode {
    char m_pad_0x0[0xb0];
    BGSSoundDescriptorForm* pSound;
    BGSSoundDescriptorForm* GetSound();
};

BGSSoundDescriptorForm* BGSAddonNode::GetSound() { return pSound; }
}   // namespace ns_BGSAddonNode_GetSound

// @f4 0x14042b670  shared/tesforms/objects/TESLight.h:198
namespace ns_TESObjectLIGH_GetSound {
class BGSSoundDescriptorForm;
struct TESObjectLIGH {
    char m_pad_0x0[0x188];
    BGSSoundDescriptorForm* pSound;
    BGSSoundDescriptorForm* GetSound();
};

BGSSoundDescriptorForm* TESObjectLIGH::GetSound() { return pSound; }
}   // namespace ns_TESObjectLIGH_GetSound

// @f4 0x14042b680  game/ai/ActorPackage.h:196
namespace ns_ActorPackage_GetTESPackage {
class TESPackage;
struct ActorPackage {
    uint64_t PackageLock;
    TESPackage* pPackage;
    TESPackage* GetTESPackage();
};

TESPackage* ActorPackage::GetTESPackage() {
    return pPackage;
}
}   // namespace ns_ActorPackage_GetTESPackage

// @f4 0x14042b690  shared/formcomponents/BGSDestructibleObjectForm.h:238
namespace ns_BGSDestructibleObjectForm_GetTargetableInVATS {
struct BGSDestructibleObjectForm
{
    uint8_t unk00[0x8];
    void* pData;
};

struct SubStruct
{
    uint8_t unk00[0x5];
    uint8_t flag;
};

extern "C" uint8_t BGSDestructibleObjectForm_GetTargetableInVATS(BGSDestructibleObjectForm* self)
{
    if (self->pData != nullptr)
    {
        if ((static_cast<SubStruct*>(self->pData)->flag & 1) > 0)
        {
            return 1;
        }
    }

    return 0;
}
}   // namespace ns_BGSDestructibleObjectForm_GetTargetableInVATS

// @f4 0x14042b6b0  shared/tesforms/world/TESObjectREFR.h:1454
namespace ns_TESObjectREFR_GetTemplateActorBase {
class TESObjectREFR;
class TESActorBase;

// src: RTTI and CommonLibF4, TESObjectREFR::GetTemplateActorBase, slot 0x7F.
extern "C" TESActorBase* TESObjectREFR_GetTemplateActorBase(TESObjectREFR*)
{
    return nullptr;
}
}   // namespace ns_TESObjectREFR_GetTemplateActorBase

// @f4 0x14042b6c0  game/dialogue/DialogueResponse.h:50
namespace ns_DialogueResponse_GetText {
class DialogueResponse;
// Returns the object itself.
void* DialogueResponse_GetText(void* self) { return self; }
}   // namespace ns_DialogueResponse_GetText

// @f4 0x14042b6d0  shared/tesforms/world/TESObjectCELL.h:1371
namespace ns_TESObjectCELL_GetUnloading {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool ByteAt44EqualsWith1(const TESObjectCELL* fields) {
    return fields->cCellState == 0x1;
}
}   // namespace ns_TESObjectCELL_GetUnloading

// @f4 0x14042b6e0  shared/extradata/MapMarkerData.h:165
namespace ns_MapMarkerData_GetUseLocName {
struct MapMarkerData
{
    uint32_t MapMarkerData_GetUseLocName() const;

    uint8_t unk00[0x10];
    uint8_t unkBits : 3; // 0x10
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t MapMarkerData::MapMarkerData_GetUseLocName() const
{
    return flag;
}
}   // namespace ns_MapMarkerData_GetUseLocName

// @f4 0x14042b6f0  shared/formcomponents/TESForm.h:554
namespace ns_TESForm_GetVATSTargetOverride {
struct TESForm
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
    unsigned char GetVATSTargetOverride() const;
};
unsigned char TESForm::GetVATSTargetOverride() const
{
    unsigned char bits = static_cast<unsigned char>(iFormFlags >> 26);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetVATSTargetOverride

// @f4 0x14042b700  game/savegame/buffers/BGSSaveFormBuffer.h:44
namespace ns_BGSSaveFormBuffer_GetVersion {
struct BGSSaveFormBuffer {
    uint64_t unk00;
    uint64_t Buffer;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t Header_cVersion;
    unsigned int GetVersion();
};

unsigned int BGSSaveFormBuffer::GetVersion() {
    return Header_cVersion;
}
}   // namespace ns_BGSSaveFormBuffer_GetVersion

// @f4 0x14042b710  game/dialogue/DialogueResponse.h:52
namespace ns_DialogueResponse_GetVoice {
struct DialogueResponse {
    uint64_t cText;
    uint64_t pAnimFaceArchType;
    uint64_t unk10;
    void* strVoice;
    void* GetVoice();
};

void* DialogueResponse::GetVoice() {
    return &strVoice;
}
}   // namespace ns_DialogueResponse_GetVoice

// @f4 0x14042b720  game/dialogue/DialogueResponse.h:53
namespace ns_DialogueResponse_GetVoiceSound {
class BGSSoundDescriptorForm;
struct DialogueResponse {
    uint64_t cText;
    uint64_t pAnimFaceArchType;
    uint64_t unk10;
    uint64_t strVoice;
    uint64_t pSpeakerIdle;
    uint64_t pListenIdle;
    BGSSoundDescriptorForm* pVoiceSound;
    BGSSoundDescriptorForm* GetVoiceSound();
};

BGSSoundDescriptorForm* DialogueResponse::GetVoiceSound() {
    return pVoiceSound;
}
}   // namespace ns_DialogueResponse_GetVoiceSound

// @f4 0x14042b730  shared/havok/BGSZoneTargetListener.h:187
namespace ns_BGSZoneTargetListener_GetZoneEntry {
struct BSPointerHandle_TESObjectREFR;
struct Object3;

class ZoneEntry;

struct BSPointerHandle_TESObjectREFR
{
    int iBits;
};

struct Object3
{
    uint8_t pad0[0x10];
    void* pNext;
    uint8_t pad18[0x4];
    int hRef;
};

void* BGSZoneTargetListener_GetZoneEntry(BGSZoneTargetListener* apThis, BSPointerHandle_TESObjectREFR* ahZone)
{
    if (apThis->pZones != 0)
    {
        int value = ahZone->iBits;
        Object3* cur = (Object3*)apThis->pZones;
        while (cur != 0 && cur->hRef != value)
        {
            cur = (Object3*)cur->pNext;
        }
        return cur;
    }
    return 0;
}
}   // namespace ns_BGSZoneTargetListener_GetZoneEntry

// @f4 0x14042b760  shared/havok/BGSZoneTargetListener.h:139
namespace ns_ZoneEntry_GetZoneEntry_BSPointerHandle {
struct BSPointerHandle_TESObjectREFR
{
    uint32_t iBits;
};

struct TargetEntry
{
    uint64_t unk00, unk08;
    TargetEntry* pNext;
    uint32_t BodyId;
    uint32_t hRef;
};

TargetEntry* ZoneEntry_GetZoneEntry_BSPointerHandle(TargetEntry* entry, BSPointerHandle_TESObjectREFR* ahZone)
{
    BSPointerHandle_TESObjectREFR target = *ahZone;
    TargetEntry* result = entry;
    while (result != 0 && result->hRef != target.iBits)
        result = result->pNext;
    return result;
}
}   // namespace ns_ZoneEntry_GetZoneEntry_BSPointerHandle

// @f4 0x14042b780  shared/tesforms/gameplay/BGSTextureSet.h:77
namespace ns_BGSTextureSet_HasDecalData {
class DecalData;
struct BGSTextureSet {
    char m_pad_0x0[0x100];
    DecalData* pDecalData;
    bool HasDecalData();
};

bool BGSTextureSet::HasDecalData() { return pDecalData != 0; }
}   // namespace ns_BGSTextureSet_HasDecalData

// @f4 0x14042b790  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_unsigned_short_Hash {
uint64_t BSCRC32_GenerateCRC_2(uint64_t, uint32_t, uint32_t);

uint32_t BSTScatterTableDefaultHashPolicy_unsigned_short_Hash(uint64_t self, uint64_t aKey)
{
    uint32_t outputValue1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(aKey);
    BSCRC32_GenerateCRC_2(reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(value1), 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_unsigned_short_Hash

// @f4 0x14042b880  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSAnimationGraphEvent {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSAnimationGraphEvent(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSAnimationGraphEvent(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSAnimationGraphEvent

// @f4 0x14042b8c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTTuple_bhkNPCollisionObject {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BSTTuple_bhkNPCollisionObject(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_BSTTuple_bhkNPCollisionObject

// @f4 0x14042b900  bscore/BSTArray.inl:1486
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 40);
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_InitialReserve

// @f4 0x14042b940  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BipedAnim {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BipedAnim(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BipedAnim

// @f4 0x14042b9c0  shared/tesforms/world/TESObjectREFR.h:1523
namespace ns_TESObjectREFR_Is3rdPersonVisible {
class TESObjectREFR;

bool TESObjectREFR_Is3rdPersonVisible(const TESObjectREFR*)
{
    return true;
}
}   // namespace ns_TESObjectREFR_Is3rdPersonVisible

// @f4 0x14042b9d0  bsaudio/BSAudioManager.h:141
namespace ns_BSAudioManager_IsAudioRunningDisabled {
// Stand-in object: the flags word lives at offset 0x20c.
struct BSAudioManager {
    char unk00[0x20c];
    uint32_t uiStateFlags;
    uint32_t IsAudioRunningDisabled();
};

// Returns bit 5 of the flags word.  // src: reasoned name (flag test getter)
uint32_t BSAudioManager::IsAudioRunningDisabled() {
    return (uiStateFlags >> 5) & 1;
}
}   // namespace ns_BSAudioManager_IsAudioRunningDisabled

// @f4 0x14042b9e0  shared/tesforms/world/TESObjectREFR.cpp:6273
namespace ns_BSTextureExtra_IsCloneable {
// Always false (a trivial override).
bool BSTextureExtra_IsCloneable()
{
    return false;
}
}   // namespace ns_BSTextureExtra_IsCloneable

// @f4 0x14042b9f0  game/ai/Actor.h:1275
bool Actor_IsDying(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return (*reinterpret_cast<const uint32_t *>(bytes + 0x130) & 0x1e0000) ==
         0x20000;
}

// @f4 0x14042ba10  shared/tesforms/world/TESObjectREFR.h:1936
namespace ns_TESObjectREFR_IsExplosion {
class TESObjectREFR;

int TESObjectREFR_IsExplosion(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_IsExplosion

// @f4 0x14042ba20  shared/tesforms/world/TESObjectREFR.h:1939
namespace ns_TESObjectREFR_IsExplosion_2 {
class TESObjectREFR;

int TESObjectREFR_IsExplosion_2(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_IsExplosion_2

// @f4 0x14042ba30  gamebryo/corelibs/nimain/nitmapbase.inl:181
namespace ns_NiTMapBase_IsKeysEqual_TESObjectREFR {
// src: REASONED compares fields from the two input objects.
bool CompareDwordsAt0And0E(const void*, const layout::BSPointerHandle_TESObjectREFR* key1, const layout::BSPointerHandle_TESObjectREFR* key2) {
    return key1->iBits == key2->iBits;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_TESObjectREFR

// @f4 0x14042bb20  shared/tesforms/world/TESObjectREFR.h:1937
namespace ns_TESObjectREFR_IsProjectile {
class TESObjectREFR;

int TESObjectREFR_IsProjectile(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_IsProjectile

// @f4 0x14042bb30  shared/tesforms/world/TESObjectREFR.h:1940
namespace ns_TESObjectREFR_IsProjectile_2 {
class TESObjectREFR;

int TESObjectREFR_IsProjectile_2(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_IsProjectile_2

// @f4 0x14042bb40  shared/tesforms/world/TESObjectREFR.h:642
namespace ns_TESObjectREFR_IsReference {
class TESObjectREFR;

TESObjectREFR* TESObjectREFR_IsReference(TESObjectREFR* self)
{
    return self;
}
}   // namespace ns_TESObjectREFR_IsReference

// @f4 0x14042bb50  shared/tesforms/world/TESObjectREFR.h:643
namespace ns_TESObjectREFR_IsReference_2 {
class TESObjectREFR;

TESObjectREFR* TESObjectREFR_IsReference_2(TESObjectREFR* self)
{
    return self;
}
}   // namespace ns_TESObjectREFR_IsReference_2

// @f4 0x14042bb60  shared/tesforms/world/TESObjectREFR.cpp:6272
namespace ns_BSTextureExtra_IsStreamable {
// Always false (a trivial override).
bool BSTextureExtra_IsStreamable()
{
    return false;
}
}   // namespace ns_BSTextureExtra_IsStreamable

// @f4 0x14042bb70  shared/tesforms/objects/BGSObjectInstance.h:33
namespace ns_BGSObjectInstance_IsValid {
bool BGSObjectInstance_IsValid(const layout::BGSObjectInstance* block)
{
    return block->pObject != 0;
}
}   // namespace ns_BGSObjectInstance_IsValid

// @f4 0x14042bb80  shared/tesforms/world/TESObjectREFR.cpp:20145
namespace ns_GetBestAmmoFunctor_ItemQualifies {
class GetBestAmmoFunctor;
struct TargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t cFormType;
};

extern "C" bool GetBestAmmoFunctor_ItemQualifies(const GetBestAmmoFunctor* unused, TargetStruct** arObject)
{
    TargetStruct* target = (TargetStruct*)*arObject;
    if (target != nullptr)
    {
        if (target->cFormType == 0x2c)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_GetBestAmmoFunctor_ItemQualifies

// @f4 0x14042bba0  shared/tesforms/world/TESObjectREFR.cpp:20174
namespace ns_GetBestArmorFunctor_ItemQualifies {
// src: RTTI (GetBestArmorFunctor, BGSBipedObjectForm); name from the reconstructed 1.10.984 PDB (modding community), paired by vtable slot
class BGSBipedObjectForm
{
public:
    virtual ~BGSBipedObjectForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Slot5(); virtual void Slot6();
    virtual bool HasSlot(uint32_t slot);
};

struct TESForm
{
    unsigned char unknown000[0x1a];
    uint8_t cFormType;                       // 1a
    unsigned char unknown01b[0x1c5];
    BGSBipedObjectForm bipedObject;         // 1e0
};

class GetBestArmorFunctor
{
public:
    virtual ~GetBestArmorFunctor();
    virtual bool ItemQualifies(TESForm** item);

    unsigned char unknown008[0x20];
    uint32_t eBipedObject;                          // 28
};

bool GetBestArmorFunctor::ItemQualifies(TESForm** arObject)
{
    TESForm* form = *arObject;
    if (form && form->cFormType == 0x1d)
    {
        if (eBipedObject == 0xFFFFFFFF || form->bipedObject.HasSlot(eBipedObject))
            return true;
    }
    return false;
}
}   // namespace ns_GetBestArmorFunctor_ItemQualifies

// @f4 0x14042bbe0  shared/tesforms/world/TESObjectREFR.cpp:20192
namespace ns_GetBestLightFunctor_ItemQualifies {
struct TargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool GetBestLightFunctor_ItemQualifies(const GetBestLightFunctor* unused, layout::BGSObjectInstance* arObject)
{
    void* target = arObject->pObject;
    if (target != nullptr)
    {
        TargetStruct* struct_ptr = (TargetStruct*)target;
        if (struct_ptr->unk1a == 0x22)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_GetBestLightFunctor_ItemQualifies

// @f4 0x14042be30  gamebryo/corelibs/nimain/nitmapbase.inl:171
namespace ns_NiTMapBase_KeyToHashIndex_TESObjectREFR {
// Reasoned: the bucket of a 32-bit key (key modulo the bucket count at 0x08).
struct NiTMapBase
{
    uint32_t NiTMapBase_KeyToHashIndex_TESObjectREFR(const uint32_t& key) const;

    uint64_t unk00;
    uint32_t m_uiHashSize; // 0x08
};

uint32_t NiTMapBase::NiTMapBase_KeyToHashIndex_TESObjectREFR(const uint32_t& key) const
{
    return (uint32_t)((uint64_t)key % (uint64_t)m_uiHashSize);
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_TESObjectREFR

// @f4 0x14042be40  game/savegame/buffers/BGSLoadGameBuffer.h:92
namespace ns_BGSLoadGameBuffer_LoadData_NiQuaternion {
class BGSLoadGameBuffer;
class NiQuaternion;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_NiQuaternion(BGSLoadGameBuffer* apArg1, NiQuaternion* apData, void* auiSize)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apData, auiSize, 4);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_NiQuaternion

// @f4 0x14042be50  shared/ai/ActorValueOwner.h:52
namespace ns_ActorValueOwner_ModActorValue {
// Does nothing (an empty override or callback).
void ActorValueOwner_ModActorValue()
{
}
}   // namespace ns_ActorValueOwner_ModActorValue

// @f4 0x14042be60  shared/ai/ActorValueOwner.h:51
namespace ns_ActorValueOwner_ModBaseActorValue {
// Does nothing (an empty override or callback).
void ActorValueOwner_ModBaseActorValue()
{
}
}   // namespace ns_ActorValueOwner_ModBaseActorValue

// @f4 0x14042be70  shared/animation/IAnimationGraphManagerHolder.h:175
namespace ns_IAnimationGraphManagerHolder_ModifyInitialAnimationState {
struct IAnimationGraphManagerHolder
{
    virtual void unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void Call(uint32_t flags); // slot 3

    void IAnimationGraphManagerHolder_ModifyInitialAnimationState();
};

// Calls virtual function 3 with 0.
void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ModifyInitialAnimationState()
{
    Call(0);
}
}   // namespace ns_IAnimationGraphManagerHolder_ModifyInitialAnimationState

// @f4 0x14042be80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ActorValueEvents {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkActorValueEvents_ActorValueChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ActorValueEvents

// @f4 0x14042beb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSAnimationGraphEvent {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSAnimationGraphEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSAnimationGraphEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSAnimationGraphEvent

// @f4 0x14042bee0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_CountChangedEvent {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_CountChangedEvent

// @f4 0x14042bf10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActivation_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkActivation_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x14042bf40  gamebryo/corelibs/nimain/nitmap.inl:26
namespace ns_NiTMap_NewItem_TESObjectREFR {
struct EmptyPairStorage
{
    void* context;
    void* value;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void* MemoryManager_Allocate(void* allocator, size_t size, unsigned int alignment, bool enabled);

// src: reasoned name; allocates a two-pointer record and initializes its value to null.
EmptyPairStorage* AllocateEmptyPairStorage()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    EmptyPairStorage* object = static_cast<EmptyPairStorage*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 16, 0, false));
    if (object) {
        object->value = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_NiTMap_NewItem_TESObjectREFR

// @f4 0x14042bf90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ushort_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ushort_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ushort_bool

// @f4 0x14042bfa0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_RefrAudioUtils {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RefrAudioUtils()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RefrAudioUtils

// @f4 0x14042bfb0  shared/tesforms/world/TESObjectREFR.cpp:19104
namespace ns_FindEquippedObjFunctor_NoStack {
// Returns -1 (all bits set).
int FindEquippedObjFunctor_NoStack() { return -1; }
}   // namespace ns_FindEquippedObjFunctor_NoStack

// @f4 0x14042bfc0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify {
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

namespace ActorValueEvents {
class ActorValueChangedEvent;
}
class BSTEventSource_ActorValueEvents_ActorValueChangedEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const ActorValueEvents::ActorValueChangedEvent* event, BSTEventSource_ActorValueEvents_ActorValueChangedEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_ActorValueEvents_ActorValueChangedEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(const ActorValueEvents::ActorValueChangedEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent::BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(const ActorValueEvents::ActorValueChangedEvent* arEvent)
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
}   // namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify

// @f4 0x14042c2c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSAnimationGraphEvent_Notify {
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

class BSAnimationGraphEvent;
class BSTEventSource_BSAnimationGraphEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const BSAnimationGraphEvent* event, BSTEventSource_BSAnimationGraphEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BSAnimationGraphEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BSAnimationGraphEvent_Notify(const BSAnimationGraphEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BSAnimationGraphEvent::BSTEventSource_BSAnimationGraphEvent_Notify(const BSAnimationGraphEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSAnimationGraphEvent_Notify

// @f4 0x14042c5c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_Notify {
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

namespace InventoryInterface {
class CountChangedEvent;
}
class BSTEventSource_InventoryInterface_CountChangedEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const InventoryInterface::CountChangedEvent* event, BSTEventSource_InventoryInterface_CountChangedEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_InventoryInterface_CountChangedEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_InventoryInterface_CountChangedEvent_Notify(const InventoryInterface::CountChangedEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_InventoryInterface_CountChangedEvent::BSTEventSource_InventoryInterface_CountChangedEvent_Notify(const InventoryInterface::CountChangedEvent* arEvent)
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
}   // namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_Notify

// @f4 0x14042c8c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Activation_Event_Notify {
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

namespace Activation {
class Event;
}
class BSTEventSource_Activation_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const Activation::Event* event, BSTEventSource_Activation_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_Activation_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_Activation_Event_Notify(const Activation::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_Activation_Event::BSTEventSource_Activation_Event_Notify(const Activation::Event* arEvent)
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
}   // namespace ns_BSTEventSource_Activation_Event_Notify

// @f4 0x14042cbc0  shared/extradata/ExtraInitActions.h:139
namespace ns_ExtraInitActions_OnDetach {
// Stand-in for a list node: virtual dispatch through the third slot and the forward link
// right after the table pointer.
class InitActionI
{
public:
    virtual void Unk00();
    virtual void OnInit();
    virtual void OnDetach(void* arg);

    InitActionI* upNext;
};

// Stand-in for the owner of the list: only the head pointer at offset 0x18 is used.
struct ExtraInitActions
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    InitActionI* upHead;
    void OnDetach(void* arg);
};

// Hands arg to every node of the list.
void ExtraInitActions::OnDetach(void* arRef)
{
    for (InitActionI* node = upHead; node != 0; node = node->upNext)
        node->OnDetach(arRef);
}
}   // namespace ns_ExtraInitActions_OnDetach

// @f4 0x14042cc00  shared/extradata/ExtraInitActions.h:136
namespace ns_ExtraInitActions_OnInit {
// A node of the visitor chain: its vtable's second entry receives the
// visitor argument, and the node links to the next one at offset 0x08.
struct InitActionI {
    virtual void unk00();
    virtual unsigned int OnInit(void* arg);
    InitActionI* upNext;
};

// The object that owns the chain; only the head link at 0x18 is used here.
struct ExtraInitActions {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    InitActionI* upHead;
    void OnInit(void* arg);
};

void ExtraInitActions::OnInit(void* arRef)
{
    for (InitActionI* node = upHead; node != 0; node = node->upNext) {
        node->OnInit(arRef);
    }
}
}   // namespace ns_ExtraInitActions_OnInit

// @f4 0x14042ccb0  shared/tesforms/world/TESObjectREFR.cpp:15120
namespace ns_SAttach_QAttachMap {
// src: PC_PDB_2019 0x14042ccb0

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" unsigned int AttachMap_m_uiHashSize;
extern "C" char anonymous_namespace_SAttach_QAttachMap_AttachMap[];
extern "C" void* AttachMap_m_ppkHashTable;
extern "C" unsigned int AttachMap_at_18;
extern "C" unsigned int anonymous_namespace_SAttach_QAttachMap_local_static_guard;
extern "C" void* NiMalloc_uint64(unsigned __int64 size);
extern "C" void atexit_anonymous_namespace_SAttach_QAttachMap_AttachMap();

extern "C" char NiTMapBase_vftable_DFALL[];
extern "C" char NiTMap_vftable[];

namespace { typedef struct { static char* QAttachMap(); } SAttach; }

char* SAttach::QAttachMap() // src: PC_PDB_2019 0x14042ccb0
{
    typedef struct { unsigned int v; } Saved;
    Saved saved;
    saved.v = etMemContextS;
    etMemContextS = 100;

    unsigned int flags = anonymous_namespace_SAttach_QAttachMap_local_static_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        AttachMap_m_uiHashSize = 0x25;
        anonymous_namespace_SAttach_QAttachMap_local_static_guard = flags;
        *(void**)anonymous_namespace_SAttach_QAttachMap_AttachMap = NiTMapBase_vftable_DFALL;
        AttachMap_at_18 = 0;
        void* mem = NiMalloc_uint64(0x128);
        AttachMap_m_ppkHashTable = mem;
        memset(mem, 0, (unsigned __int64)AttachMap_m_uiHashSize << 3);
        *(void**)anonymous_namespace_SAttach_QAttachMap_AttachMap = NiTMap_vftable;
        atexit(&atexit_anonymous_namespace_SAttach_QAttachMap_AttachMap);
    }

    etMemContextS = saved.v;
    return anonymous_namespace_SAttach_QAttachMap_AttachMap;
}
}   // namespace ns_SAttach_QAttachMap

// @f4 0x14042cd80  shared/tesforms/world/TESObjectREFR.cpp:20059
namespace ns_InventoryScoringFunctor_QBestCandidate {
extern "C" {
    void BGSObjectInstance_ctor(void* param1, void* param2);
}

void* InventoryScoringFunctor_QBestCandidate(void* param1, void* param2) {
    BGSObjectInstance_ctor(param2, (uint8_t*)param1 + 0x10);
    return param2;
}
}   // namespace ns_InventoryScoringFunctor_QBestCandidate

// @f4 0x14042ce20  shared/ai/ActorValue.h:207
namespace ns_ActorValue_QCARRY_WEIGHT {
// ActorValue_QCARRY_WEIGHT: the pointer at +0x80 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    void*    pCARRY_WEIGHT;  // 80
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QCARRY_WEIGHT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pCARRY_WEIGHT;
}
}   // namespace ns_ActorValue_QCARRY_WEIGHT

// @f4 0x14042ce50  shared/tesforms/world/TESObjectREFR.h:563
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::QCanUpdateSync, slot 0x58.
extern "C" bool TESObjectREFR_QCanUpdateSync(const TESObjectREFR*)
{
    return true;
}

// @f4 0x14042ce60  game/dialogue/MenuTopic.h:123
namespace ns_MenuTopicManager_QCenterPoint {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword3CTo0And40To4And44To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[15];
    dest[1] = src[16];
    dest[2] = src[17];
    return dest;
}
}   // namespace ns_MenuTopicManager_QCenterPoint

// @f4 0x14042ce80  shared/tesforms/objects/BGSBendableSpline.h:58
namespace ns_BGSBendableSpline_QColor {
struct BGSBendableSpline {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    unsigned char Data_Color[0xc];
    void* QColor();
};

void* BGSBendableSpline::QColor() {
    return Data_Color;
}
}   // namespace ns_BGSBendableSpline_QColor

// @f4 0x14042ce90  game/ai/PlayerCharacter.h:1183
namespace ns_PlayerCharacter_QCommandType {
struct PlayerCharacter {
    char m_pad[0xb28];
    int PlayerCurrentCommandType_OptionalValue_AlignedBuffer;
    int QCommandType();
};

int PlayerCharacter::QCommandType() { return PlayerCurrentCommandType_OptionalValue_AlignedBuffer; }
}   // namespace ns_PlayerCharacter_QCommandType

// @f4 0x14042cea0  shared/formcomponents/TESContainer.h:250
namespace ns_TESContainer_QContainerObjectsA {
struct TESContainer;
struct Arg1;

struct TESContainer
{
	char pad00[0x8];
	unsigned __int64 pContainerObjectsA;
	unsigned int uiNumContainerObjects;
    unsigned __int64 QContainerObjectsA(Arg1* apArg1);
};

struct Arg1
{
	unsigned int u0;
};

unsigned __int64 TESContainer::QContainerObjectsA(Arg1* ruiCount)
{
	ruiCount->u0 = uiNumContainerObjects;
	return pContainerObjectsA;
}
}   // namespace ns_TESContainer_QContainerObjectsA

// @f4 0x14042ceb0  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_RefrAudioUtils {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_RefrAudioUtils(void*);

void BSTHashMapBase_QContainsKey_RefrAudioUtils(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_RefrAudioUtils(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_RefrAudioUtils

// @f4 0x14042cec0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_RefrAudioUtils {
struct BSTScatterTableEntry
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int pad0C;
    BSTScatterTableEntry* pTerminator;
};

bool BSTScatterTableKernel_QContainsKey_RefrAudioUtils(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, unsigned int auiHashValue, const layout::BSPointerHandle_TESObjectREFR* aKey)
{
    BSTScatterTableEntry* found = 0;
    BSTScatterTableEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry && entry->pNext != 0) {
            do {
                if (entry->Key == aKey->iBits) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_RefrAudioUtils

// @f4 0x14042cf20  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_RefrAudioUtils {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct BSTScatterTableEntry
{
    unsigned int Key;     // 0x00
    void* Value;          // 0x08
    BSTScatterTableEntry* pNext;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    BSTScatterTableEntry* eol;       // 0x10
    void* allocator;      // 0x18
    BSTScatterTableEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_RefrAudioUtils(HashTable* table, const layout::BSPointerHandle_TESObjectREFR* aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, aKey->iBits, 0);
    BSTScatterTableEntry* found = 0;
    if (table->entries) {
        BSTScatterTableEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == aKey->iBits) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_RefrAudioUtils

// @f4 0x14042cff0  shared/ai/ActorValue.h:212
namespace ns_ActorValue_QDAMAGE_RESISTANCE {
// ActorValue_QDAMAGE_RESISTANCE: the pointer at +0xA8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    uint64_t pCHARISMA;  // 88
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;  // 90
    uint64_t pCONFIDENCE;  // 98
    uint64_t pCRITICAL_CHANCE;  // A0
    void*    pDAMAGE_RESISTANCE;  // A8
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QDAMAGE_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pDAMAGE_RESISTANCE;
}
}   // namespace ns_ActorValue_QDAMAGE_RESISTANCE

// @f4 0x14042d1b0  shared/tesforms/character/TESTopicInfo.h:399
// src: PC_PDB_2019 0x14042d1b0

class TESTopicInfo;

struct TOPIC_INFO_DATA
{
    unsigned short usFlags;  // +0x00
    unsigned char usTimeUntilReset[0x02];
};

class TESGlobal;
class TESTopicInfo
{
public:
    bool QHasCustomOutputModel() const;

private:
    char m_kUnused00[0x20];            // +0x00
    TESTopic* pParentTopic;            // +0x20
    TESGlobal* pResetGlobal;                // +0x28
    TESTopicInfo* pDataInfo;           // +0x30
    char objConditions[0x08];          // +0x38
    unsigned short iInfoIndex;         // +0x40
    unsigned char ucSubtitlePriority;  // +0x42
    bool bSaidOnce;                    // +0x43
    TOPIC_INFO_DATA m_Data;            // +0x44
};

bool TESTopicInfo::QHasCustomOutputModel() const
{
    unsigned short usShifted;

    bool bCustom = (usShifted = m_Data.usFlags >> 13, (usShifted & 1) != 0);

    if (!bCustom)
    {
        if (pDataInfo != 0)
        {
            const bool bDataCustom = (usShifted = pDataInfo->m_Data.usFlags >> 13, (usShifted & 1) != 0);

            if (bDataCustom)
                bCustom = true;
            else
                return false;
        }
        else
        {
            return false;
        }
    }

    return true;
}

// @f4 0x14042d1e0  shared/tesforms/world/TESObjectREFR.h:677
namespace ns_TESObjectREFR_QHasExtra {
struct ExtraData;
struct InventoryList;
struct LoadedReference;
struct EventSink;

template<class T>
struct GameArray
{
    T* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

};

struct EventSource
{
    uint64_t sinkLock;
    GameArray<EventSink*> sinks;
    GameArray<EventSink*> pendingRegistrations;
    GameArray<EventSink*> pendingRemovals;
    uint8_t notifying;
};


struct BaseExtraList
{
    ExtraData* pHead;
    ExtraData** ppTail;
    const uint8_t* pFlags;
};

struct ExtraDataList
{
    uint32_t uiRefCount;
    BaseExtraList ExtraData;
    ReadWriteLock ExtraRWLock;
};

class TESFileArray;
class TESObjectCELL;
struct TESObjectREFR
{
    void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    void* referenceCountVtable;
    uint32_t m_uiRefCount;
    void* graphInactiveSink;
    void* animationGraphSink;
    void* inventoryListSink;
    void* animationGraphHolder;
    void* keywordInterface;
    void* actorValueInterface;
    EventSource mLock;
    TESObjectCELL* pParentCell;
    float data_Angle_x, data_Angle_y, data_Angle_z;
    uint32_t angleAlignment;
    float x, y, z;
    uint32_t locationAlignment;
    Form* data_pObjectReference;
    uint64_t transformAlignment;
    LoadedReference* pLoadedData;
    InventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    bool QHasExtra(uint8_t extraType) const;
};

bool BaseExtraList_HasExtra(const BaseExtraList* records, uint8_t type);
void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);

struct ExtraDataReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& recordsLock)
    {
        lock = &recordsLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

static_assert(offsetof(TESObjectREFR, spExtraList) == 0x100, "extra data offset");
static_assert(offsetof(ExtraDataList, ExtraRWLock) == 0x20, "extra data lock offset");

bool TESObjectREFR::QHasExtra(uint8_t aType) const
{
    ExtraDataList* extras = spExtraList;
    ExtraDataReadScope scope;
    scope.Enter(extras->ExtraRWLock);
    const bool present = BaseExtraList_HasExtra(&extras->ExtraData, aType);
    scope.Leave();
    return present;
}
}   // namespace ns_TESObjectREFR_QHasExtra

// @f4 0x14042d480  shared/ai/ActorValue.h:234
namespace ns_ActorValue_QMORALITY {
// ActorValue_QMORALITY: the pointer at +0x158 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    uint64_t pCHARISMA;  // 88
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;  // 90
    uint64_t pCONFIDENCE;  // 98
    uint64_t pCRITICAL_CHANCE;  // A0
    uint64_t pDAMAGE_RESISTANCE;  // A8
    uint64_t pDEAFNESS;  // B0
    uint64_t pENCHANTING;  // B8
    uint64_t pENDURANCE;  // C0
    uint64_t pENDURANCE_CONDITION;  // C8
    uint64_t pEXPERIENCE;  // D0
    uint64_t pHEALTH;  // D8
    uint64_t pHEAL_RATE_MULT;  // E0
    uint64_t pIDLE_CHATTER_TIME_MIN;  // E8
    uint64_t pIDLE_CHATTER_TIME_MAX;  // F0
    uint64_t pIGNORE_CRIPPLED_LIMBS;  // F8
    uint64_t pINTELLIGENCE;  // 100
    uint64_t pINVISIBILITY;  // 108
    uint64_t pKARMA;  // 110
    uint64_t pLEFT_ATTACK_CONDITION;  // 118
    uint64_t pLEFT_ITEM_CHARGE;  // 120
    uint64_t pLEFT_MOBILITY_CONDITION;  // 128
    uint64_t pLEFT_WEAPON_SPEED_MULT;  // 130
    uint64_t pLOCKPICKING;  // 138
    uint64_t pLUCK;  // 140
    uint64_t pMASS;  // 148
    uint64_t pMELEE_DAMAGE;  // 150
    void*    pMORALITY;  // 158
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QMORALITY()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pMORALITY;
}
}   // namespace ns_ActorValue_QMORALITY

// @f4 0x14042d7f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_Activation_Event_RegisterSink {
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
struct BSTEventSource_Activation_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Activation_Event_RegisterSink(BSTEventSource_Activation_Event* source, void* pSink)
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
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_Activation_Event_RegisterSink

// @f4 0x14042d9a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BGSInventoryListEvent_Event_RegisterSink {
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

struct BSTEventSource_BGSInventoryListEvent_Event
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BGSInventoryListEvent_Event_RegisterSink(BSTEventSource_BGSInventoryListEvent_Event* lists, void* pSink)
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
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSInventoryListEvent_Event_RegisterSink

// @f4 0x14042db50  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ushort_bool {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_short_bool
{
    unsigned short Key;
    unsigned short pad02;
    unsigned int pad04;
    BSTScatterTableEntry_unsigned_short_bool* pNext;
};

struct Table_BSTScatterTableBase_Rehash_ushort_bool
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_short_bool* entries;
};

void BSTScatterTableKernel_SetAt_ushort_bool_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_ushort_bool* table, BSTScatterTableEntry_unsigned_short_bool* entries, unsigned int hash, BSTScatterTableEntry_unsigned_short_bool* source);

void BSTScatterTableBase_Rehash_ushort_bool(Table_BSTScatterTableBase_Rehash_ushort_bool* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_short_bool* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_short_bool* entries = (BSTScatterTableEntry_unsigned_short_bool*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_short_bool), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_short_bool* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_ushort_bool_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ushort_bool

// @f4 0x14042dc60  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_RefrAudioUtils {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectREFR_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_RefrAudioUtils(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectREFR_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RefrAudioUtils
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14042dd70  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release_TESObjectREFR {
// BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release: drops one reference to a shared block; the last reference destroys its
// contents and returns the block to the pool.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct ExtraDataList
{
    volatile long uiRefCount;
};

void ExtraDataList_dtor(ExtraDataList* a_block);

void BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release(ExtraDataList* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        ExtraDataList_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release_TESObjectREFR

// @f4 0x14042ddc0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_RefrAudioUtils {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefrLoopingSoundEntry {
    volatile long uiRefCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release_RefrAudioUtils(RefrLoopingSoundEntry* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_RefrAudioUtils

// @f4 0x14042de30  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_RefrAudioUtils {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_RefrAudioUtils(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_RefrAudioUtils(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_RefrAudioUtils(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_RefrAudioUtils

// @f4 0x14042de80  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_RefrAudioUtils {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_RefrAudioUtils(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_RefrAudioUtils(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_RefrAudioUtils(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_RefrAudioUtils

// @f4 0x14042dea0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:323
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_Remove {
class BSPortal;

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class T> class NiTPointerAllocator {};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& element);
    T RemovePos(NiTListIterator& kPos);

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();
        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    NiTListItem<T>* m_pkHead;
};

typedef NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal*> PortalList;

// src: PC_PDB_2019 0x14042dea0
template <>
BSPortal* PortalList::Remove(BSPortal* const& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_Remove

// @f4 0x14042def0  gamebryo/corelibs/nimain/nitmapbase.inl:130
namespace ns_NiTMapBase_RemoveAll_TESObjectREFR {
// src: New Vegas Hash-map clear; third address reference.
struct NiTMapItem
{
    NiTMapItem* m_pkNext;
};
struct NiTMapBase
{
    virtual void vf00();
    virtual void KeyToHashIndex();
    virtual void IsKeysEqual();
    virtual void SetValue();
    virtual void ClearValue(NiTMapItem*);
    virtual void NewItem();
    virtual void DeleteItem(NiTMapItem*);

    unsigned int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    int m_kAllocator_m_uiCount;

    void __thiscall NiTMapBase_RemoveAll_TESObjectREFR();
};
void __thiscall NiTMapBase::NiTMapBase_RemoveAll_TESObjectREFR()
{
    unsigned int i;

    for (i = 0; i < this->m_uiHashSize; ++i)
    {
        while (this->m_ppkHashTable[i] != 0)
        {
            NiTMapItem* pkSave = this->m_ppkHashTable[i];
            this->m_ppkHashTable[i] = this->m_ppkHashTable[i]->m_pkNext;
            this->ClearValue(pkSave);
            this->DeleteItem(pkSave);
        }
    }

    this->m_kAllocator_m_uiCount = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_TESObjectREFR

// @f4 0x14042dfa0  shared/extradata/ExtraDataList.h:855
namespace ns_ExtraDataList_RemoveAll {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

void BaseExtraList_RemoveAll(void* table, uint8_t flag) throw();

struct ExtraDataList
{
    uint8_t pad00[8];
    uint8_t ExtraData[0x18];        // 0x08
    BSReadWriteLock ExtraRWLock;       // 0x20

    void ExtraDataList_RemoveAll(bool flag);
};

void ExtraDataList::ExtraDataList_RemoveAll(bool abDelete)
{
    BSAutoWriteLock guard(&ExtraRWLock);
    BaseExtraList_RemoveAll(ExtraData, abDelete);
}
}   // namespace ns_ExtraDataList_RemoveAll

// @f4 0x14042dff0  shared/extradata/ExtraDataList.h:856
namespace ns_ExtraDataList_RemoveAllDefault {
// The write lock.  src: traced callee
extern "C" void BSReadWriteLock_LockForWrite(void* lock);

// The locked update.  src: traced callee
extern "C" void BaseExtraList_RemoveAllDefault(void* p, bool a2);


// Holds the write lock for a scope.  src: reasoned name
struct LockGuard {
    BSReadWriteLock* m_pLock;

    LockGuard(BSReadWriteLock* lock) : m_pLock(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~LockGuard()
    {
        if (m_pLock)
            m_pLock->UnlockWrite();
    }
};

// The owner.  src: reasoned name
struct ExtraDataList {
    uint8_t m_pad000[8];
    uint8_t m_field8[0x18];
    BSReadWriteLock ExtraRWLock;   // +0x20
    void RemoveAllDefault(bool abDelete);
};

// Updates the object under its write lock.  src: reasoned name
void ExtraDataList::RemoveAllDefault(bool abDelete)
{
    LockGuard guard(&ExtraRWLock);
    BaseExtraList_RemoveAllDefault(m_field8, abDelete);
}
}   // namespace ns_ExtraDataList_RemoveAllDefault

// @f4 0x14042e040  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_RefrAudioUtils {

struct BSTScatterTableBase
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    HashEntry* field_18;
    HashEntry* pTable;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct BSTScatterTableBase_Iterator
{
    HashEntry* pCurr;
    HashEntry* pEnd;
};

extern void BSTScatterTableEntry_operator_assign_RefrAudioUtils(HashEntry* destination, HashEntry* source);
extern void BSTScatterTableKernel_DestructEntry_TESObjectREFR(HashEntry* entry);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

BSTScatterTableBase_Iterator* BSTScatterTableBase_RemoveAtImpl_RefrAudioUtils(BSTScatterTableBase* table, BSTScatterTableBase_Iterator* result, BSTScatterTableBase_Iterator* aWhere)
{
    HashEntry* current = aWhere->pCurr;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->pTerminator) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, current->key, 0);
                HashEntry* home = &table->pTable[size_t(hash) & (table->uiSize - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->pTerminator;
                }
                next = current;
                ++current;
            } else {
                BSTScatterTableEntry_operator_assign_RefrAudioUtils(current, next);
                if (next < current)
                    ++current;
            }
            BSTScatterTableKernel_DestructEntry_TESObjectREFR(next);
            ++table->uiFree;
        }
        while (IsEmptySlot(current, aWhere->pEnd))
            ++current;
    }
    result->pEnd = aWhere->pEnd;
    result->pCurr = current;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_RefrAudioUtils

// @f4 0x14042e150  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ActorValueEvents {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_ActorValueEvents(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::BSTArray_RemoveFast_ActorValueEvents(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkActorValueEvents_ActorValueChangedEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ActorValueEvents

// @f4 0x14042e1b0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSAnimationGraphEvent {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BSAnimationGraphEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_RemoveFast_BSAnimationGraphEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkBSAnimationGraphEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSAnimationGraphEvent

// @f4 0x14042e210  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_CountChangedEvent {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_CountChangedEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::BSTArray_RemoveFast_CountChangedEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_CountChangedEvent

// @f4 0x14042e270  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkActivation_EventPtrArray::BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkActivation_Event*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14042e2d0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:100
namespace ns_NiTPointerListBase_RemoveHead_BSPortal {
struct NiTListItem_BSPortal_ptr
{
    NiTListItem_BSPortal_ptr* m_pkNext;
    uint64_t m_pkPrev;
    uint64_t m_element;
};

struct NiTPointerListBase
{
    NiTListItem_BSPortal_ptr* m_pkHead;
    uint64_t m_pkTail;
    uint32_t m_kAllocator;
};

void BSPointerAllocator_Deallocate(uint32_t* value, NiTListItem_BSPortal_ptr* node);

uint64_t NiTPointerListBase_RemoveHead_BSPortal(NiTPointerListBase* object)
{
    NiTListItem_BSPortal_ptr* pkNode = object->m_pkHead;
    NiTListItem_BSPortal_ptr* nextNode = pkNode->m_pkNext;
    object->m_pkHead = nextNode;
    if (nextNode != NULL)
        nextNode->m_pkPrev = 0;
    else
        object->m_pkTail = 0;
    uint64_t element = pkNode->m_element;
    pkNode->m_element = 0;
    BSPointerAllocator_Deallocate(&object->m_kAllocator, pkNode);
    --object->m_kAllocator;
    return element;
}
}   // namespace ns_NiTPointerListBase_RemoveHead_BSPortal

// @f4 0x14042e320  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_HavokBodySaveLoad_32 {
struct Block {
    uint64_t raw[0x700 / 8];
    Block* next;
};

struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32 {
    uint64_t pScrapHeap;
    Block* pHead;
    Block** ppTail;
    Block* pCurr;
    Block* pAvail;
    uint64_t pCurrAddPos;
    Block* pCurrHeadPos;

    void BSTObjectArenaScrapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_RemoveHeadPage_HavokBodySaveLoad_32(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32::BSTObjectArena_RemoveHeadPage_HavokBodySaveLoad_32(bool abFreeMemory) {
    Block* blk = pHead;
    Block* next = blk->next;
    if (blk == pCurr) {
        ppTail = &pHead;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        pCurr = 0;
    } else {
        pCurrHeadPos = next;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        pHead = next;
        return;
    }
    blk->next = pAvail;
    pAvail = pHead;
    pHead = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_HavokBodySaveLoad_32

// @f4 0x14042e3a0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_RefrAudioUtils {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_RefrAudioUtils(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_RefrAudioUtils(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_RefrAudioUtils(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_RefrAudioUtils

// @f4 0x14042e3f0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:148
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemovePos {

typedef void* NiTListIterator;

class BSPointerAllocator
{
public:
    void Deallocate(void* apMemory);

    uint32_t m_uiCount;     // 0x00 (list count lives in the allocator base)
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T RemovePos(NiTListIterator& kPos);

    NiTListItem<T>* m_pkHead;       // 0x00
    NiTListItem<T>* m_pkTail;       // 0x08
    TheAllocator m_kAllocator;      // 0x10

    void FreeNode(NiTListItem<T>* pkNode)
    {
        pkNode->m_element = 0;
        m_kAllocator.Deallocate(pkNode);
        --m_kAllocator.m_uiCount;
    }

    T RemoveHead()
    {
        NiTListItem<T>* pkNode = m_pkHead;
        m_pkHead = pkNode->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }

    T RemoveTail()
    {
        NiTListItem<T>* pkNode = m_pkTail;
        m_pkTail = pkNode->m_pkPrev;
        if (m_pkTail)
            m_pkTail->m_pkNext = 0;
        else
            m_pkHead = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }
};

// src: PC_PDB_2019 0x14042e3f0
template <>
BSPortal* NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal*>::RemovePos(NiTListIterator& kPos)
{
    NiTListItem<BSPortal*>* pkNode = (NiTListItem<BSPortal*>*)kPos;
    if (pkNode == m_pkHead)
    {
        kPos = pkNode->m_pkNext;
        return RemoveHead();
    }
    if (pkNode == m_pkTail)
    {
        kPos = 0;
        return RemoveTail();
    }
    NiTListItem<BSPortal*>* pkPrev = pkNode->m_pkPrev;
    NiTListItem<BSPortal*>* pkNext = pkNode->m_pkNext;
    kPos = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    BSPortal* element = pkNode->m_element;
    FreeNode(pkNode);
    return element;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemovePos

// @f4 0x14042e4c0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:124
namespace ns_NiTPointerListBase_RemoveTail_BSPortal {
extern "C" {
void BSPointerAllocator_Deallocate(void* counter, void* node);
}

struct NiTListItem_BSPortal_ptr {
    void* m_pkNext;
    NiTListItem_BSPortal_ptr* m_pkPrev;
    void* m_element;
};

struct NiTPointerListBase {
    void* m_pkHead;
    NiTListItem_BSPortal_ptr* m_pkTail;
    uint32_t m_kAllocator;
};

// NiTPointerListBase_RemoveTail_BSPortal: unlink the current node and return its payload.
void* NiTPointerListBase_RemoveTail_BSPortal(NiTPointerListBase* self)
{
    void* zero = nullptr;
    NiTListItem_BSPortal_ptr* pkNode = self->m_pkTail;
    NiTListItem_BSPortal_ptr* next = pkNode->m_pkPrev;
    self->m_pkTail = next;
    if (next) {
        next->m_pkNext = zero;
    } else {
        self->m_pkHead = zero;
    }
    void* element = pkNode->m_element;
    pkNode->m_element = zero;
    BSPointerAllocator_Deallocate(&self->m_kAllocator, pkNode);
    --self->m_kAllocator;
    return element;
}
}   // namespace ns_NiTPointerListBase_RemoveTail_BSPortal

// @f4 0x14042e540  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Reserve {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x700];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32 {
    uint64_t pScrapHeap;
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Reserve(BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x700) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaScrapAlloc_Allocate(q, 0x708);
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
    q->pCurrAddPos += 0x38;
    return presult;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x14042e5d0  shared/ai/ActorValueOwner.h:54
namespace ns_ActorValueOwner_RestoreActorValue {
// Does nothing (an empty override or callback).
void ActorValueOwner_RestoreActorValue()
{
}
}   // namespace ns_ActorValueOwner_RestoreActorValue

// @f4 0x14042e5e0  shared/tesforms/world/TESObjectREFR.cpp:7192
namespace ns_CurrentPlaneCollector_Run {
struct CurrentPlaneCollector;

struct CurrentPlaneCollector
{
	char pad00[0x20];
	unsigned __int64 spRoot;
    void Run();
};

void BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector(unsigned __int64, CurrentPlaneCollector*);

void CurrentPlaneCollector::Run()
{
	BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector(spRoot, this);
}
}   // namespace ns_CurrentPlaneCollector_Run

// @f4 0x14042e5f0  bscore/bsstring.h:813
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF {
class FixedStringBuffer256;
int BSStringT_char_256_FixedLengthMemoryManagementPol_VSPrintF(FixedStringBuffer256* output, const char* format, va_list args);

// src: the formatting helper assigns the formatted text to a 256-byte inline buffer.
int FormatFixedString256(FixedStringBuffer256* output, const char* apFormat, ...)
{
    va_list args;
    va_start(args, apFormat);
    int ires = BSStringT_char_256_FixedLengthMemoryManagementPol_VSPrintF(output, apFormat, args);
    va_end(args);
    return ires;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x14042e620  game/savegame/buffers/BGSSaveGameBuffer.h:96
namespace ns_BGSSaveGameBuffer_SaveData_NiQuaternion {
class NiQuaternion;
struct __declspec(align(16)) Block16 { float v[4]; };

struct BGSSaveGameBuffer
{
    char pad00[8];
    char* Buffer;             // 0x08
    uint32_t iBufferSize;      // 0x10
    uint32_t iBufferPosition;          // 0x14

    void BGSSaveGameBuffer_SaveData_NiQuaternion(const NiQuaternion* src, uint32_t size, uint32_t extra);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buf, uint32_t newSize);
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* buf, const void* src, uint32_t size, uint32_t align, uint32_t extra);

void BGSSaveGameBuffer::BGSSaveGameBuffer_SaveData_NiQuaternion(const NiQuaternion* apData, uint32_t auiSize, uint32_t aiUnusuedMetaDataArg)
{
    if (auiSize == 16)
    {
        Block16 value;
        memcpy(&value, apData, 16);
        uint32_t newUsed = iBufferPosition + auiSize;
        if (newUsed > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, newUsed);
        memcpy(Buffer + iBufferPosition, &value, 16);
        iBufferPosition = newUsed;
    }
    else
    {
        BGSSaveGameBuffer_SaveDataEndian(this, apData, auiSize, 4, aiUnusuedMetaDataArg);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_NiQuaternion

// @f4 0x14042e690  shared/misc/handletypes.h:123
namespace ns_HandleDetail_AsKeyStorage_Set {
// src: PC_PDB_2019 0x14042e690 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void HandleDetail_AsKeyStorage_Set(uint8_t* self, uint8_t* aRhs)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    *(uint32_t*)(self) = *(uint32_t*)(aRhs);
    t0 = *(uint64_t*)(aRhs + 0x8);
    t1 = ((uint64_t*)(self + 0x8))[0];
    if ((t0 != t1)) {
        if ((t0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(uint8_t*)t0);
            v0 = t0;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x8) = v0;
        if ((t1 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)(uint8_t*)t1);
            if ((interlockedDecrement == 0)) {
                if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t1, false);
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_Set

// @f4 0x14042e700  bscore/bsstring.h:717
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_Set {
struct BSStringT_char_256_FixedLengthMemoryManagementPol {
    char pMemberString[0x100];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool BSStringT_char_256_FixedLengthMemoryManagementPol::Set(const char* apString, size_t auiMaxLen) {
    size_t slen = apString ? strlen(apString) : 0;
    if (!auiMaxLen) {
        auiMaxLen = slen + 1;
    } else {
        ++auiMaxLen;
    }
    if (auiMaxLen > sMaxLen) {
        pString = pMemberString;
        sMaxLen = 0x100;
        if (auiMaxLen > 0x100) {
            auiMaxLen = 0x100;
        }
    }
    if (auiMaxLen <= slen) {
        slen = auiMaxLen - 1;
    }
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                size_t copyCap = (sMaxLen < slen) ? sMaxLen : slen;
                if (apString + slen > pString && pString + copyCap > apString) {
                    memmove_s(pString, copyCap, apString, slen);
                } else {
                    memcpy_s(pString, copyCap, apString, slen);
                }
                pString[slen] = '\0';
                sLen = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (auiMaxLen) {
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
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_Set

// @f4 0x14042e820  shared/tesforms/world/TESObjectREFR.h:1915
// Does nothing (an empty override or callback).
void TESObjectREFR_SetActionComplete()
{
}

// @f4 0x14042e830  bshavok/bhkPhysicsSystem.h:93
namespace ns_bhkPhysicsSystem_SetActivateOnAdd {
// Stand-in for the owner class until include/ defines it.
struct bhkPhysicsSystem {
    uint8_t unknown0[32];
    bool ActivateOnAdd;
    void SetActivateOnAdd(bool value);
};

// Stores the incoming value into the object's field.
void bhkPhysicsSystem::SetActivateOnAdd(bool aActivate) { ActivateOnAdd = aActivate; }
}   // namespace ns_bhkPhysicsSystem_SetActivateOnAdd

// @f4 0x14042e850  bscore/BSTArray.inl:451
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_SetAllocSize {
// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<uint, BSTSmallArrayHeapAllocator<16>>
struct UintArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void UintArraySmall16::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 4  /* sizeof(uint) */);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_SetAllocSize

// @f4 0x14042e890  bscore/BSTArray.inl:451
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_TESObjectCELL_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14042e950  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ushort_bool_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry_unsigned_short_bool
{
    uint16_t Key;
    BSTScatterTableEntry_unsigned_short_bool* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_short_bool* pTerminator;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline BSTScatterTableEntry_unsigned_short_bool* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_short_bool* entries)
{
    BSTScatterTableEntry_unsigned_short_bool* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry_unsigned_short_bool* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_ushort_bool_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_short_bool* entries, uint32_t auiHashValue, const BSTScatterTableEntry_unsigned_short_bool* apEntry)
{
    if (entries) {
    BSTScatterTableEntry_unsigned_short_bool* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry_unsigned_short_bool* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
    BSTScatterTableEntry_unsigned_short_bool* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_bool_BSTScatterTableHeapAllocator

// @f4 0x14042eaf0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_2 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RefrAudioUtils(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESObjectREFR_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_RefrAudioUtils(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_2

// @f4 0x14042ec40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_bool_BSTScatterTableHeapAllocator {
// BSTScatterTableBase_SetAtImpl_ushort_bool_BSTScatterTableHeapAllocator: inserts a_value under a 16-bit key, growing the table until the insert
// succeeds.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_2(HashCode* a_out, unsigned int a_key, int a_unk);

struct BSTScatterTableBase
{
    unsigned char pad00[0x20];
    void* pTable;
};

bool BSTScatterTableKernel_SetAt_ushort_bool_NoOpPreviousValueFunctor(BSTScatterTableBase* a_map, void* a_entries, unsigned int a_hash, unsigned short* a_key,
                   void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_ushort_bool(BSTScatterTableBase* a_map);

void BSTScatterTableBase_SetAtImpl_ushort_bool_BSTScatterTableHeapAllocator(BSTScatterTableBase* a_map, unsigned short* a_key, void* aValue)
{
    HashCode hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    unsigned int hashValue = hash.value;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_ushort_bool_NoOpPreviousValueFunctor(a_map, a_map->pTable, hashValue, a_key, aValue, &inserted)) {
        BSTScatterTableBase_Rehash_ushort_bool(a_map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_bool_BSTScatterTableHeapAllocator

// @f4 0x14042ecd0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectREFR(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RefrAudioUtils(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESObjectREFR_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_RefrAudioUtils(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_2

// @f4 0x14042ed60  shared/ai/ActorValueOwner.h:50
namespace ns_ActorValueOwner_SetBaseActorValue {
class ActorValueInfo;
class ActorValueOwner;

// src: RTTI and CommonLibF4, ActorValueOwner::SetBaseActorValue, slot 0x04.
extern "C" void ActorValueOwner_SetBaseActorValue(ActorValueOwner*, const ActorValueInfo&, float)
{
}
}   // namespace ns_ActorValueOwner_SetBaseActorValue

// @f4 0x14042ed70  gamebryo/corelibs/nimain/niflags.h:43
namespace ns_NiTFlags_unsigned_char_BSValueNode_SetBit {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateByteBitsAt0(uint8_t* fields, bool abTF, uint8_t aMask) {
    if (abTF) {
        fields[0] |= aMask;
    } else {
        fields[0] &= ~aMask;
    }
}
}   // namespace ns_NiTFlags_unsigned_char_BSValueNode_SetBit

// @f4 0x14042ed80  bsmain/BSValueNode.h:42
namespace ns_BSValueNode_SetBit {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateByteBitsAt140(uint8_t* fields, bool bVal, uint8_t uMask) {
    if (bVal) {
        fields[320] |= uMask;
    } else {
        fields[320] &= ~uMask;
    }
}
}   // namespace ns_BSValueNode_SetBit

// @f4 0x14042eda0  game/dialogue/DialogueItem.h:74
namespace ns_DialogueItem_SetCanSkip {
struct DialogueItem {
    uint64_t lResponses_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pInfo;
    uint64_t pTopic;
    uint64_t pQuest;
    uint64_t pSpeaker;
    uint32_t CurrentResponse;
    uint8_t bEndResponse;
    uint8_t bCanSkip;
    void SetCanSkip();
};

void DialogueItem::SetCanSkip() {
    bCanSkip = 1;
}
}   // namespace ns_DialogueItem_SetCanSkip

// @f4 0x14042edb0  shared/extradata/ExtraDataObjects.h:217
namespace ns_ExtraDismemberedLimbs_SetCauseofDeath {
// Stand-in for the owner class until include/ defines it.
struct ExtraDismemberedLimbs {
    uint8_t unknown0[64];
    int eCauseofDeath;
    void SetCauseofDeath(int value);
};

// Stores the incoming value into the object's field.
void ExtraDismemberedLimbs::SetCauseofDeath(int aeDeath) { eCauseofDeath = aeDeath; }
}   // namespace ns_ExtraDismemberedLimbs_SetCauseofDeath

// @f4 0x14042edc0  shared/extradata/ExtraDataObjects.h:220
namespace ns_ExtraDismemberedLimbs_SetDeathObject {
class TESForm;
struct ExtraDismemberedLimbs {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t DismemberedLimbs_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    void* pDeathObject;
    void SetDeathObject(TESForm* value);
};

void ExtraDismemberedLimbs::SetDeathObject(TESForm* apObject) {
    pDeathObject = apObject;
}
}   // namespace ns_ExtraDismemberedLimbs_SetDeathObject

// @f4 0x14042edd0  game/dialogue/MenuTopic.h:83
namespace ns_MenuTopicManager_SetDialogueMenuOpen {
// Stand-in for the owner class until include/ defines it.
struct MenuTopicManager {
    uint8_t unknown0[76];
    bool bMenuOpen;
    void SetDialogueMenuOpen(bool value);
};

// Stores the incoming value into the object's field.
void MenuTopicManager::SetDialogueMenuOpen(bool abflag) { bMenuOpen = abflag; }
}   // namespace ns_MenuTopicManager_SetDialogueMenuOpen

// @f4 0x14042ede0  game/dialogue/MenuTopic.h:86
namespace ns_MenuTopicManager_SetDialogueMenuSlow {
// Stand-in for the owner class until include/ defines it.
struct MenuTopicManager {
    uint8_t unknown0[80];
    bool bMenuSlow;
    void SetDialogueMenuSlow(bool value);
};

// Stores the incoming value into the object's field.
void MenuTopicManager::SetDialogueMenuSlow(bool abflag) { bMenuSlow = abflag; }
}   // namespace ns_MenuTopicManager_SetDialogueMenuSlow

// @f4 0x14042edf0  game/ai/Actor.h:1864
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask400(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x400;
    } else {
        fields[272] &= ~0x400;
    }
}

// @f4 0x14042ee10  shared/tesforms/world/TESObjectREFR.h:1946
namespace ns_TESObjectREFR_SetDisplayGeometry {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetDisplayGeometry, slot 0xBB.
extern "C" void TESObjectREFR_SetDisplayGeometry(TESObjectREFR*, bool)
{
}
}   // namespace ns_TESObjectREFR_SetDisplayGeometry

// @f4 0x14042ee20  game/ai/Actor.h:2962
namespace ns_Actor_SetFlag {
class Actor;
extern "C" void Actor_SetFlag(Actor* rcx, uint32_t aeVal, bool abVal)
{
    struct TargetStruct {
        uint8_t unk00[0x43c];
        uint32_t value;
    };

    TargetStruct* target = (TargetStruct*)rcx;
    uint32_t mask = 1 << aeVal;

    if (abVal != 0)
    {
        target->value |= mask;
    }
    else
    {
        target->value &= ~mask;
    }
}
}   // namespace ns_Actor_SetFlag

// @f4 0x14042ee50  bshavok/bhkCharacterController.h:894
namespace ns_bhkCharacterController_SetGravFrictDampSpeed {
extern "C" float bhkCharacterController_fGravFrictionDampSpeed;
void bhkCharacterController_SetGravFrictDampSpeed(float afSpeed) {
    if (afSpeed > 0.0f) bhkCharacterController_fGravFrictionDampSpeed = afSpeed;
}
}   // namespace ns_bhkCharacterController_SetGravFrictDampSpeed

// @f4 0x14042ee70  shared/extradata/MultiBoundMarkerData.h:52
namespace ns_MultiBoundMarkerData_SetHalfExtents {
struct S { uint32_t a, b, c; };
void MultiBoundMarkerData_SetHalfExtents(S* dst, S* aExt) {
    dst->a = aExt->a; dst->b = aExt->b; dst->c = aExt->c;
}
}   // namespace ns_MultiBoundMarkerData_SetHalfExtents

// @f4 0x14042ee90  game/ai/PlayerCharacter.h:1328
namespace ns_PlayerCharacter_SetHolotape {
class BGSNote;
struct PlayerCharacter {
    char m_pad_0x0[0xa40];
    void* pCurrHolotape;
    void SetHolotape(BGSNote* v);
};

void PlayerCharacter::SetHolotape(BGSNote* apHolotape) { pCurrHolotape = apHolotape; }
}   // namespace ns_PlayerCharacter_SetHolotape

// @f4 0x14042eea0  bshavok/bhkWorld.h:823
namespace ns_bhkPickData_SetIncrementPickTime {
struct bhkPickData {
    char m_pad[0xdc];
    unsigned char IncrementPickTime;
    void SetIncrementPickTime(bool v);
};

void bhkPickData::SetIncrementPickTime(bool aValue) { IncrementPickTime = aValue; }
}   // namespace ns_bhkPickData_SetIncrementPickTime

// @f4 0x14042eeb0  shared/extradata/ExtraDataObjects.h:223

// Stores the incoming value into the object's field.
void ExtraDismemberedLimbs::SetLastHitLimb(int aeLimb) { eLastHitLimb = aeLimb; }

// @f4 0x14042eec0  bscore/bsstring.h:597
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SetLength {
struct BSStringT_char_256_FixedLengthMemoryManagementPol { char pad[0x108]; uint16_t sLen; };
void BSStringT_char_256_FixedLengthMemoryManagementPol_SetLength(BSStringT_char_256_FixedLengthMemoryManagementPol* self, uint64_t auiLen) {
    uint16_t x = 0xffff;
    if (auiLen <= 0xffff) x = (uint16_t)auiLen;
    self->sLen = x;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SetLength

// @f4 0x14042eee0  bsshader/BSFadeNode.h:286
namespace ns_BSFadeNode_SetMandatoryUpdate {
    struct BSFadeNode { char pad[0x108]; uint64_t m_uFlags;
    void SetMandatoryUpdate(bool set);
};
void BSFadeNode::SetMandatoryUpdate(bool abVal) {
    if (abVal) m_uFlags |= 0x10000000ull;
    else m_uFlags &= ~0x10000000ull;
}
}   // namespace ns_BSFadeNode_SetMandatoryUpdate

// @f4 0x14042ef00  bscore/bsstring.h:600
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SetMaxLength {
struct BSStringT_char_256_FixedLengthMemoryManagementPol { char pad[0x10a]; uint16_t sMaxLen; };
void BSStringT_char_256_FixedLengthMemoryManagementPol_SetMaxLength(BSStringT_char_256_FixedLengthMemoryManagementPol* self, uint64_t auiLen) {
    uint16_t x = 0xffff;
    if (auiLen <= 0xffff) x = (uint16_t)auiLen;
    self->sMaxLen = x;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SetMaxLength

// @f4 0x14042ef20  shared/tesforms/world/TESObjectREFR.h:1916
namespace ns_TESObjectREFR_SetMovementComplete {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetMovementComplete, slot 0xAF.
extern "C" void TESObjectREFR_SetMovementComplete(TESObjectREFR*, bool)
{
}
}   // namespace ns_TESObjectREFR_SetMovementComplete

// @f4 0x14042ef30  bsshader/BSLight.h:415
namespace ns_BSLight_SetOccluded {
struct BSLight {
    char m_pad[0x17c];
    unsigned char bOccluded;
    void SetOccluded(bool v);
};

void BSLight::SetOccluded(bool abOccluded) { bOccluded = abOccluded; }
}   // namespace ns_BSLight_SetOccluded

// @f4 0x14042ef40  shared/tesforms/world/TESObjectREFR.h:1199
namespace ns_TESObjectREFR_AddOutfitFunctor_SetOutfit {
class BGSOutfit;
struct AddOutfitFunctor {
    uint64_t pRef;
    void* pOutfit;
    void SetOutfit(BGSOutfit* value);
};

void AddOutfitFunctor::SetOutfit(BGSOutfit* apOutfit) {
    pOutfit = apOutfit;
}
}   // namespace ns_TESObjectREFR_AddOutfitFunctor_SetOutfit

// @f4 0x14042ef50  bshavok/bhkCharacterController.inl:62
namespace ns_bhkCharacterController_SetPitchAngle {
struct bhkCharacterController { char pad00[0x334]; float fPitchAngle; };   // the members used here

void bhkCharacterController_SetPitchAngle(bhkCharacterController* self, float afPitchAngle)
{
    self->fPitchAngle = afPitchAngle;
}
}   // namespace ns_bhkCharacterController_SetPitchAngle

// @f4 0x14042ef60  bsshader/BSFadeNode.h:241
namespace ns_BSFadeNode_SetPreviousMaxAlpha {
void BSFadeNode_SetPreviousMaxAlpha(BSFadeNode* self, float afMaxA)
{
    self->fPreviousMaxA = afMaxA;
}
}   // namespace ns_BSFadeNode_SetPreviousMaxAlpha

// @f4 0x14042ef70  shared/tesforms/world/TESObjectREFR.h:581
namespace ns_TESObjectREFR_SetRefPermanentlyDeleted {
class TESObjectREFR;
// Sets or clears one of the object's active flags.  src: reasoned name
void TESForm_SetInGameFormFlags(void* self, uint32_t mask, bool on);

// Sets the "hidden" flag on the object.  src: reasoned name
void TESObjectREFR_SetRefPermanentlyDeleted(TESObjectREFR* self, bool abVal)
{
    TESForm_SetInGameFormFlags(self, 0x80, abVal);
}
}   // namespace ns_TESObjectREFR_SetRefPermanentlyDeleted

// @f4 0x14042ef80  bshavok/bhkCharacterController.inl:68
namespace ns_bhkCharacterController_SetRollAngle {
struct bhkCharacterController { char pad00[0x338]; float fRollAngle; };   // the members used here

void bhkCharacterController_SetRollAngle(bhkCharacterController* self, float afRollAngle)
{
    self->fRollAngle = afRollAngle;
}
}   // namespace ns_bhkCharacterController_SetRollAngle

// @f4 0x14042ef90  shared/tesforms/world/TESObjectREFR.h:1855
namespace ns_TESObjectREFR_SetRunsInLow {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetRunsInLow, slot 0xA9.
extern "C" void TESObjectREFR_SetRunsInLow(TESObjectREFR*, bool)
{
}
}   // namespace ns_TESObjectREFR_SetRunsInLow

// @f4 0x14042efa0  shared/tesforms/world/TESObjectREFR.h:1236
namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_SetSecondDataAsStackIndex {
// Stand-in for the owner class until include/ defines it.
struct TESObjectREFR {
struct HandleOutfitItemsFunctor {
struct SecondData {
    int value;
};
};
};

// Stores the incoming value into the object's field.
void TESObjectREFR_HandleOutfitItemsFunctor_SetSecondDataAsStackIndex(void*, unsigned int auiStackIndex, TESObjectREFR::HandleOutfitItemsFunctor::SecondData* arSecond) { arSecond->value = auiStackIndex; }
}   // namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_SetSecondDataAsStackIndex

// @f4 0x14042efb0  gamebryo/corelibs/nimain/NiAVObject.inl:39
namespace ns_NiAVObject_SetSelectiveUpdate {
    struct NiAVObject { char pad[0x108]; uint64_t m_uFlags;
    void SetSelectiveUpdate(bool set);
};
void NiAVObject::SetSelectiveUpdate(bool bUpdate) {
    if (bUpdate) m_uFlags |= 2;
    else m_uFlags &= ~2ull;
}
}   // namespace ns_NiAVObject_SetSelectiveUpdate

// @f4 0x14042efd0  gamebryo/corelibs/nimain/NiAVObject.inl:69
namespace ns_NiAVObject_SetSelectiveUpdateRigid {
    struct NiAVObject { char pad[0x108]; uint64_t m_uFlags;
    void SetSelectiveUpdateRigid(bool set);
};
void NiAVObject::SetSelectiveUpdateRigid(bool bRigid) {
    if (bRigid) m_uFlags |= 0x10;
    else m_uFlags &= ~0x10ull;
}
}   // namespace ns_NiAVObject_SetSelectiveUpdateRigid

// @f4 0x14042eff0  gamebryo/corelibs/nimain/NiAVObject.inl:49
struct S { char pad[0x108]; uint64_t m_uFlags; };
void NiAVObject_SetSelectiveUpdateTransforms(S* self, bool bUpdate) {
    if (bUpdate) self->m_uFlags |= 4;
    else self->m_uFlags &= ~4ull;
}

// @f4 0x14042f010  bshavok/bhkNPCollisionObject.h:86
namespace ns_bhkNPCollisionObjectBase_SetSetLocal {
    struct bhkNPCollisionObjectBase { char pad[0x18]; uint16_t m_uFlags;
    void SetSetLocal(bool set);
};
void bhkNPCollisionObjectBase::SetSetLocal(bool abTF) {
    if (abTF) m_uFlags |= 8;
    else m_uFlags = (uint16_t)(m_uFlags & (uint16_t)~8);
}
}   // namespace ns_bhkNPCollisionObjectBase_SetSetLocal

// @f4 0x14042f030  game/ai/ActorState.h:39
namespace ns_ActorState_SetSitSleepState {
struct ActorState;

struct ActorState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    void SetSitSleepState();
};


void ActorState::SetSitSleepState()
{
    DoSetSitSleepState();
}
}   // namespace ns_ActorState_SetSitSleepState

// @f4 0x14042f040  bscore/BSTArray.inl:380
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_SetSize {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<uint, BSTSmallArrayHeapAllocator<16>>
struct UintArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UintArraySmall16::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                bres = Allocate(aiNewSize, 4  /* sizeof(uint) */);
            } else {
                bres = Reallocate(aiNewSize, size, 0, 0, 4  /* sizeof(uint) */);
            }
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_SetSize

// @f4 0x14042f130  shared/tesforms/world/TESObjectREFR.h:1455
namespace ns_TESObjectREFR_SetTemplateActorBase {
// Does nothing (an empty override or callback).
void TESObjectREFR_SetTemplateActorBase()
{
}
}   // namespace ns_TESObjectREFR_SetTemplateActorBase

// @f4 0x14042f140  bsmain/BSValueNode.h:64
namespace ns_BSValueNode_SetUsePlayerAdjust {
    struct BSValueNode { char pad[0x140]; uint8_t m_uFlags;
    void SetUsePlayerAdjust(bool set);
};
void BSValueNode::SetUsePlayerAdjust(bool abTF) {
    if (abTF) m_uFlags |= 2;
    else m_uFlags &= 0xfd;
}
}   // namespace ns_BSValueNode_SetUsePlayerAdjust

// @f4 0x14042f160  shared/misc/handletypes.h:119
namespace ns_HandleDetail_AsKeyStorage_SetValue_BSTSmartPointer {
struct RefrLoopingSoundEntry
{
    long uiRefCount;
};

struct HandleDetail_AsKeyStorage
{
    uint8_t unknown000[8];
    RefrLoopingSoundEntry* Value;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void HandleDetail_AsKeyStorage_SetValue_BSTSmartPointer(HandleDetail_AsKeyStorage* reference, RefrLoopingSoundEntry** aValue)
{
    RefrLoopingSoundEntry* newObject = *aValue;
    RefrLoopingSoundEntry* oldObject = reference->Value;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->uiRefCount);
        reference->Value = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->uiRefCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldObject, 0);
            }
        }
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_SetValue_BSTSmartPointer

// @f4 0x14042f1f0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_RefrAudioUtils {
struct RefrLoopingSoundEntry
{
    long uiRefCount;
};

struct BSTScatterTableEntry
{
    uint8_t unknown000[8];
    RefrLoopingSoundEntry* Value;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_SetValue_RefrAudioUtils(BSTScatterTableEntry* reference, RefrLoopingSoundEntry** aValue)
{
    RefrLoopingSoundEntry* newObject = *aValue;
    RefrLoopingSoundEntry* oldObject = reference->Value;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->uiRefCount);
        reference->Value = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->uiRefCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldObject, 0);
            }
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_SetValue_RefrAudioUtils

// @f4 0x14042f260  gamebryo/corelibs/nimain/nitmapbase.inl:189
namespace ns_NiTMapBase_SetValue_TESObjectREFR {
struct NiTMapItem
{
    NiTMapItem* m_pkNext;
    ReferenceHandle m_key;
    ReferenceHandle m_val;
};

class ReferenceHandleMap
{
public:
    void NiTMapBase_SetValue_TESObjectREFR(NiTMapItem* item, const ReferenceHandle& key, const ReferenceHandle& value);
};

void ReferenceHandleMap::NiTMapBase_SetValue_TESObjectREFR(NiTMapItem* pkItem, const ReferenceHandle& key, const ReferenceHandle& val)
{
    pkItem->m_key = key;
    pkItem->m_val = val;
}
}   // namespace ns_NiTMapBase_SetValue_TESObjectREFR

// @f4 0x14042f270  shared/water/BGSWaterCollisionManager.h:105
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetWaterType {
class TESWaterForm;
struct BGSWaterUpdateI {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t ObjectA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pNext;
    void* pWaterType;
    void SetWaterType(TESWaterForm* value);
};

void BGSWaterUpdateI::SetWaterType(TESWaterForm* apType) {
    pWaterType = apType;
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetWaterType

// @f4 0x14042f280  shared/misc/BGSInventoryList.h:179
namespace ns_BGSInventoryList_StandardObjectCompareCallbackFn {
class TESBoundObject;
bool BGSInventoryList_StandardObjectCompareCallbackFn(TESBoundObject* apObj1, TESBoundObject* apObj2)
{
    return apObj1 == apObj2;
}
}   // namespace ns_BGSInventoryList_StandardObjectCompareCallbackFn

// @f4 0x14042f290  bshavok/BSConnectPoint.h:134
namespace ns_BSConnectPoint_Children_Tag {
// src: reasoned name

extern unsigned char BSConnectPoint_Children_TagS[];

void* BSConnectPoint_Children_Tag()
{
    return BSConnectPoint_Children_TagS;
}
}   // namespace ns_BSConnectPoint_Children_Tag

// @f4 0x14042f2a0  shared/misc/bipedanimdef.h:45
namespace ns_BipedUtils_ToMask {
uint32_t BipedUtils_ToMask(uint32_t uiBip) {
    if (uiBip <= 31) return 1u << uiBip;
    return 0;
}
}   // namespace ns_BipedUtils_ToMask

// @f4 0x14042f2b0  shared/tesforms/world/TESObjectREFR.h:1945
namespace ns_TESObjectREFR_TryChangeSkyCellActorsProcessLevel {
class TESObjectREFR;

bool TESObjectREFR_TryChangeSkyCellActorsProcessLevel(const TESObjectREFR*)
{
    return false;
}
}   // namespace ns_TESObjectREFR_TryChangeSkyCellActorsProcessLevel

// @f4 0x14042f2c0  shared/tesforms/world/TESObjectREFR.h:1944
namespace ns_TESObjectREFR_TryMoveToMiddleLow {
// Does nothing (an empty override or callback).
void TESObjectREFR_TryMoveToMiddleLow()
{
}
}   // namespace ns_TESObjectREFR_TryMoveToMiddleLow

// @f4 0x14042f2d0  shared/tesforms/world/TESObjectREFR.h:1947
namespace ns_TESObjectREFR_TryUpdateActorLastSeenTime {
// Does nothing (an empty override or callback).
void TESObjectREFR_TryUpdateActorLastSeenTime()
{
}
}   // namespace ns_TESObjectREFR_TryUpdateActorLastSeenTime

// @f4 0x14042f2e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_Activation_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_Activation_Event {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_Activation_Event_UnregisterSink(BSTEventSource_Activation_Event* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_Activation_Event_UnregisterSink

// @f4 0x14042f480  bscore/bstevent.h:166
namespace ns_BSTEventSource_BGSInventoryListEvent_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_BGSInventoryListEvent_Event {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BGSInventoryListEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BGSInventoryListEvent_Event_UnregisterSink(BSTEventSource_BGSInventoryListEvent_Event* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BGSInventoryListEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BGSInventoryListEvent_Event_UnregisterSink

// @f4 0x14042f620  bscore/bsstring.h:779
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_VSPrintF {
struct BSStringT_char_256_FixedLengthMemoryManagementPol {
    uint8_t pMemberString[0x100];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_14042f620(char* fmt, va_list args);
};

int BSStringT_char_256_FixedLengthMemoryManagementPol::Format_14042f620(char* apFormat, va_list aList) {
    char pstring[0x1000];
    if (strlen(apFormat) > 0x1000) {
        apFormat[0xfff] = '\0';
    }
    int r = vsprintf_s(pstring, 0x1000, apFormat, aList);
    size_t slen = strlen(pstring);
    size_t needed = slen + 1;
    if (needed > sMaxLen) {
        size_t target = 0x100;
        pString = (char*)this;
        sMaxLen = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (pString) {
        if (sMaxLen >= 1) {
            size_t dstSize = (sMaxLen < slen) ? sMaxLen : slen;
            if (pstring + slen > pString && pString + dstSize > pstring) {
                memmove_s(pString, dstSize, pstring, slen);
            } else {
                memcpy_s(pString, dstSize, pstring, slen);
            }
            pString[slen] = '\0';
            sLen = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            sLen = 0;
        }
    }
    return r;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x14042f750  shared/tesforms/world/TESObjectREFR.cpp:4469
namespace ns_ClearOriginalReferenceFunctor_WriteDataImpl {
uint64_t ExtraDataList_SetOriginalReferenceHandle(ExtraDataList*, uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint64_t ClearOriginalReferenceFunctor_WriteDataImpl(uint64_t self, uint64_t arg2, layout::BGSInventoryItem_Stack* arStack)
{
    uint32_t outputValue1;
    const uint32_t value1 = BSUntypedPointerHandle_21_5_hNull;
    ExtraDataList* value2 = arStack->spExtra.pPtr;
    outputValue1 = value1;
    const uint64_t callResult1 = ExtraDataList_SetOriginalReferenceHandle(value2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_ClearOriginalReferenceFunctor_WriteDataImpl

// @f4 0x14042f980  Havok/common/base/types/hkSignalSlots.hxx:40
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpEventHandlerInput_hknpEvent_call {
class hknpWorld;
struct hknpEventHandlerInput {
    hknpWorld* m_world;
    uint8_t unk08[8];
    uint32_t count;
    uint8_t unk14[4];
};

struct hknpEvent {
    void* value;
};

struct hkSignal2_GlobalSlot {
    void* unk00;
    void* m_next;
    void* m_object;
    hknpEvent* (*m_method)(hknpEventHandlerInput*, hknpEvent*);
};

hknpEvent* hkSignal2_GlobalSlot_void_cdecl_hknpEventHandlerInput_hknpEvent_call(hkSignal2_GlobalSlot* holder, hknpEventHandlerInput* p0, hknpEvent* p1)
{
    return holder->m_method(p0, p1);
}

hknpEvent* computeEnd_14042f980(hknpEventHandlerInput* source, hknpEvent* out)
{
    uint32_t count = source->count;
    if (count == 0) {
        out->value = 0;
        return out;
    }
    void* base = source->m_world;
    out->value = (uint8_t*)base + count * 8;
    return out;
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpEventHandlerInput_hknpEvent_call

// @f4 0x14042f990  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_ActorValueEvents {
// Returns an iterator one past the last element of a pointer array, or a null iterator when the array is empty. Name unknown.
struct BSTArray_end_ActorValueEvents_Array
{
    void** pData;            // 00
    unsigned int uiCapacity; // 08
    unsigned int uiPad0C;    // 0C
    unsigned int uiSize;     // 10

    struct Iterator
    {
        Iterator(void** apCurrent) : pCurrent(apCurrent) {}
        void** pCurrent;
    };

    Iterator BSTArray_end_ActorValueEvents() const;
};

BSTArray_end_ActorValueEvents_Array::Iterator BSTArray_end_ActorValueEvents_Array::BSTArray_end_ActorValueEvents() const
{
    unsigned int uiCount = uiSize;
    if (uiCount == 0)
    {
        return Iterator(nullptr);
    }
    return Iterator(&pData[uiCount]);
}
}   // namespace ns_BSTArray_end_ActorValueEvents

// @f4 0x14042f9c0  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_end

// @f4 0x14042f9f0  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_CountChangedEvent {
extern "C" uint64_t* BSTArray_end_CountChangedEvent(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_CountChangedEvent

// @f4 0x14042fa20  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_end

// @f4 0x14042fa50  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_end {
struct BSTArray
{
    uint8_t unknown000[0x8];
    uint64_t* pBuffer;
    uint8_t unknown010[0x8];
    uint32_t iSize;

    uint64_t** BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_end(uint64_t** result);
};

uint64_t** BSTArray::BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_end(uint64_t** result)
{
    if (iSize == 0)
    {
        *result = 0;
        return result;
    }
    *result = pBuffer + iSize;
    return result;
}
}   // namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_end

// @f4 0x14042fa80  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BGSHeadPart_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x14042fab0  bscore/BSTArray.inl:308
// A small pointer array with inline storage.  src: reasoned name
struct SmallPtrArray {
    uint32_t m_uFlags;          // +0x00
    union {
        void* m_pData;          // +0x08
        uint8_t m_inline[0x200];
    };
    uint32_t iSize;           // +0x208
};

// Returns a pointer to the slot at the current size.  src: reasoned name
void** BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_end(SmallPtrArray* self, void** pOut)
{
    uint32_t n = self->iSize;
    if (n == 0) {
        *pOut = 0;
        return pOut;
    }

    void** pBase;
    if (self->m_uFlags & 0x80000000)
        pBase = (void**)self->m_inline;
    else
        pBase = (void**)self->m_pData;

    *pOut = pBase + n;
    return pOut;
}

// @f4 0x14042faf0  bscore/BSTArray.inl:308
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_end {
uint64_t BSTArray_TESBoundObject_BSScrapArrayAllocator_end(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2) = value2 + (static_cast<uint64_t>(value1) * 8);
    return arg2;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_end

// @f4 0x14042fb20  bscore/BSTArray.inl:308
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_TESBoundObject_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_end

// @f4 0x14042fb50  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_TESBoundObject {
extern "C" uint64_t* BSTArray_end_TESBoundObject(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_TESBoundObject

// @f4 0x14042fb70  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_bhkNPCollisionObjectBase {
struct Element
{
    uint8_t unknown000[0x10];
};

struct BSTArray
{
    uint8_t unknown000[0x8];
    Element* pBuffer;
    uint8_t unknown010[0x8];
    uint32_t iSize;
};

Element** BSTArray_end_bhkNPCollisionObjectBase(BSTArray* object, Element** result)
{
    if (object->iSize == 0)
    {
        *result = nullptr;
        return result;
    }
    *result = &object->pBuffer[object->iSize];
    return result;
}
}   // namespace ns_BSTArray_end_bhkNPCollisionObjectBase

// @f4 0x14042fba0  bscore/BSTArray.inl:297
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_end {
struct BSTArray_CALCED_OBJECT_BSScrapArrayAllocator { char pad00[0x8]; void* pBuffer; char pad10[0x8]; unsigned int iSize; };   // the members used here

uint64_t BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_end(BSTArray_CALCED_OBJECT_BSScrapArrayAllocator* arg1, uint64_t arg2)
{
    const uint32_t value1 = arg1->iSize;
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = reinterpret_cast<uint64_t>(arg1->pBuffer);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) * 0x58) + value2);
    return arg2;
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_end

// @f4 0x14042fbd0  bscore/BSTArray.inl:308
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_end {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 pBuffer;
	char pad10[0x8];
	unsigned int iSize;
};

struct Arg1
{
	unsigned __int64 pCurrent;
};

Arg1* BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_end(Object* apThis, Arg1* apArg1)
{
	if (!apThis->iSize)
	{
	apArg1->pCurrent = 0;
	return apArg1;
	}
	apArg1->pCurrent = apThis->pBuffer + (((unsigned __int64)apThis->iSize * 5) * 8);
	return apArg1;
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_end

// @f4 0x14042fc00  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_BipedAnim {
struct BSTArray { char pad00[0x8]; void* pBuffer; char pad10[0x8]; unsigned int iSize; };   // the members used here

uint64_t BSTArray_end_BipedAnim(BSTArray* arg1, uint64_t arg2)
{
    const uint32_t value1 = arg1->iSize;
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = reinterpret_cast<uint64_t>(arg1->pBuffer);
    *reinterpret_cast<uint64_t*>(arg2) = value2 + (static_cast<uint64_t>(value1) * 8);
    return arg2;
}
}   // namespace ns_BSTArray_end_BipedAnim

// @f4 0x14042fc30  Havok/common/base/math/vector/sse/hkssevector4.inl:185
namespace ns_hkVector4f_equal {
// src: Havok hkVector4Comparison
struct hkVector4Comparison_14042fc30
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkVector4f
{
    hkVector4Comparison_14042fc30 hkVector4f_equal(const hkVector4f& other) const; // equal
    __m128 m_quad;
};

hkVector4Comparison_14042fc30 hkVector4f::hkVector4f_equal(const hkVector4f& a) const
{
    hkVector4Comparison_14042fc30 result;
    result.mask = _mm_cmpeq_ps(a.m_quad, m_quad);
    return result;
}
}   // namespace ns_hkVector4f_equal

// @f4 0x14042fc40  Havok/common/base/math/vector/hkVector4f.inl:921
namespace ns_hkVector4f_equals3 {

int hkVector4f_equals3(const Vector3& object, const Vector3& v, float epsilon)
{
    __m128 delta = _mm_load_ps(&object.x);
    __m128 epsilon_v = _mm_set1_ps(epsilon);
    delta = _mm_sub_ps(delta, _mm_load_ps(&v.x));
    delta = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(delta), 1), 1));
    return (_mm_movemask_ps(_mm_cmple_ps(delta, epsilon_v)) & 7) == 7;
}
}   // namespace ns_hkVector4f_equals3

// @f4 0x14042fc70  Havok/common/base/types/geometry/aabb/hkAabb.inl:184
namespace ns_hkAabb_equals {
struct hkAabb {
    uint32_t hkAabb_equals(const hkAabb& other) const;

    __m128 m_min;
    __m128 m_max;
};

// True when the x, y and z lanes of both vectors are equal.
uint32_t hkAabb::hkAabb_equals(const hkAabb& aabb) const {
    __m128 co = _mm_and_ps(_mm_cmpeq_ps(aabb.m_max, m_max), _mm_cmpeq_ps(aabb.m_min, m_min));
    return (_mm_movemask_ps(co) & 7) == 7;
}
}   // namespace ns_hkAabb_equals

// @f4 0x14042fca0  Havok/common/base/types/hkSignalSlots.hxx:41
namespace ns_hkSignal2_GlobalSlot_matchMethod_hknpEventHandlerInput {
// src: reasoned name; compares a pointer payload only for value type 8.
int MatchesTypedPointerPayload(void* object, void* const* methodData, unsigned int methodLength)
{
    if (methodLength == 8 && *methodData == *reinterpret_cast<void**>(static_cast<char*>(object) + 0x18))
        return 1;
    return 0;
}
}   // namespace ns_hkSignal2_GlobalSlot_matchMethod_hknpEventHandlerInput

// @f4 0x14042fcc0  Havok/common/base/types/hkBaseTypes.h:799
namespace ns_hkFlags_void_int_orWith {
struct hkFlags_void_int { int m_storage; };   // the members used here

// src: REASONED enables all bits selected by the mask.
void EnableMaskedFlags(hkFlags_void_int* flags, uint32_t s) {
    flags->m_storage |= s;
}
}   // namespace ns_hkFlags_void_int_orWith
