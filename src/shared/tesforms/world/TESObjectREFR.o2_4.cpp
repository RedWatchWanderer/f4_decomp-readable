// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14042f010
namespace ns_bhkNPCollisionObjectBase_SetSetLocal {
struct S { char pad[0x18]; uint16_t flags; };
void bhkNPCollisionObjectBase_SetSetLocal(S* self, bool set) {
    if (set) self->flags |= 8;
    else self->flags = (uint16_t)(self->flags & (uint16_t)~8);
}
}   // namespace ns_bhkNPCollisionObjectBase_SetSetLocal

// @f4 0x14042f030
namespace ns_ActorState_SetSitSleepState {
struct Object;

struct Object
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
};


void ActorState_SetSitSleepState(Object* apArg1)
{
    apArg1->vf35();
}
}   // namespace ns_ActorState_SetSitSleepState

// @f4 0x14042f040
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
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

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
bool UintArraySmall16::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 4  /* sizeof(uint) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(uint) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_SetSize

// @f4 0x14042f130
namespace ns_TESObjectREFR_SetTemplateActorBase {
// Does nothing (an empty override or callback).
void TESObjectREFR_SetTemplateActorBase()
{
}
}   // namespace ns_TESObjectREFR_SetTemplateActorBase

// @f4 0x14042f140
namespace ns_BSValueNode_SetUsePlayerAdjust {
struct S { char pad[0x140]; uint8_t flags; };
void BSValueNode_SetUsePlayerAdjust(S* self, bool set) {
    if (set) self->flags |= 2;
    else self->flags &= 0xfd;
}
}   // namespace ns_BSValueNode_SetUsePlayerAdjust

// @f4 0x14042f160
namespace ns_HandleDetail_AsKeyStorage_SetValue_TESObjectREFR {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void HandleDetail_AsKeyStorage_SetValue_TESObjectREFR(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldObject, 0);
            }
        }
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_SetValue_TESObjectREFR

// @f4 0x14042f1f0
namespace ns_BSTScatterTableEntry_SetValue_TESObjectREFR_2 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_SetValue_TESObjectREFR_2(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldObject, 0);
            }
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_SetValue_TESObjectREFR_2

// @f4 0x14042f260
namespace ns_NiTMapBase_SetValue_TESObjectREFR {
struct ReferenceHandle
{
    uint32_t value;
};

struct ReferenceHandleMapItem
{
    ReferenceHandleMapItem* next;
    ReferenceHandle key;
    ReferenceHandle value;
};

class ReferenceHandleMap
{
public:
    void NiTMapBase_SetValue_TESObjectREFR(ReferenceHandleMapItem* item, const ReferenceHandle& key, const ReferenceHandle& value);
};

void ReferenceHandleMap::NiTMapBase_SetValue_TESObjectREFR(ReferenceHandleMapItem* item, const ReferenceHandle& key, const ReferenceHandle& value)
{
    item->key = key;
    item->value = value;
}
}   // namespace ns_NiTMapBase_SetValue_TESObjectREFR

// @f4 0x14042f270
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetWaterType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_SetWaterType(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetWaterType

// @f4 0x14042f280
namespace ns_BGSInventoryList_StandardObjectCompareCallbackFn {
bool BGSInventoryList_StandardObjectCompareCallbackFn(const void* left, const void* right)
{
    return left == right;
}
}   // namespace ns_BGSInventoryList_StandardObjectCompareCallbackFn

// @f4 0x14042f290
namespace ns_BSConnectPoint_Children_Tag {
// src: reasoned name

extern unsigned char BSConnectPoint_Children_TagS[];

void* BSConnectPoint_Children_Tag()
{
    return BSConnectPoint_Children_TagS;
}
}   // namespace ns_BSConnectPoint_Children_Tag

// @f4 0x14042f2a0
namespace ns_BipedUtils_ToMask {
uint32_t BipedUtils_ToMask(uint32_t n) {
    if (n <= 31) return 1u << n;
    return 0;
}
}   // namespace ns_BipedUtils_ToMask

// @f4 0x14042f2b0
namespace ns_TESObjectREFR_TryChangeSkyCellActorsProcessLevel {
class TESObjectREFR;

bool TESObjectREFR_TryChangeSkyCellActorsProcessLevel(const TESObjectREFR*)
{
    return false;
}
}   // namespace ns_TESObjectREFR_TryChangeSkyCellActorsProcessLevel

// @f4 0x14042f2c0
namespace ns_TESObjectREFR_TryMoveToMiddleLow {
// Does nothing (an empty override or callback).
void TESObjectREFR_TryMoveToMiddleLow()
{
}
}   // namespace ns_TESObjectREFR_TryMoveToMiddleLow

// @f4 0x14042f2d0
namespace ns_TESObjectREFR_TryUpdateActorLastSeenTime {
// Does nothing (an empty override or callback).
void TESObjectREFR_TryUpdateActorLastSeenTime()
{
}
}   // namespace ns_TESObjectREFR_TryUpdateActorLastSeenTime

// @f4 0x14042f2e0
namespace ns_BSTEventSource_Activation_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_Activation_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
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

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_Activation_Event_UnregisterSink

// @f4 0x14042f480
namespace ns_BSTEventSource_BGSInventoryListEvent_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BGSInventoryList(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BGSInventoryListEvent_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BGSInventoryList(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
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

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BGSInventoryListEvent_Event_UnregisterSink

// @f4 0x14042f620
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_VSPrintF {
struct _14042f620_BSString {
    uint8_t inlineBuf[0x100];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_14042f620(char* fmt, va_list args);
};

int _14042f620_BSString::Format_14042f620(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x100;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x14042f750
namespace ns_ClearOriginalReferenceFunctor_WriteDataImpl {
uint64_t ExtraDataList_SetOriginalReferenceHandle(uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint64_t ClearOriginalReferenceFunctor_WriteDataImpl(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    const uint32_t value1 = BSUntypedPointerHandle_21_5_hNull;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3 + 0x18);
    outputValue1 = value1;
    const uint64_t callResult1 = ExtraDataList_SetOriginalReferenceHandle(value2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_ClearOriginalReferenceFunctor_WriteDataImpl

// @f4 0x14042f980
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpEventHandlerInput_hknpEvent_call {
struct Source_14042f980 {
    void* base;
    uint8_t unk08[8];
    uint32_t count;
    uint8_t unk14[4];
};

struct Result_14042f980 {
    void* value;
};

struct Holder_14042f980 {
    void* unk00;
    void* unk08;
    void* unk10;
    Result_14042f980* (*unk18)(Source_14042f980*, Result_14042f980*);
};

Result_14042f980* hkSignal2_GlobalSlot_void_cdecl_hknpEventHandlerInput_hknpEvent_call(Holder_14042f980* holder, Source_14042f980* source, Result_14042f980* out)
{
    return holder->unk18(source, out);
}

Result_14042f980* computeEnd_14042f980(Source_14042f980* source, Result_14042f980* out)
{
    uint32_t count = source->count;
    if (count == 0) {
        out->value = 0;
        return out;
    }
    void* base = source->base;
    out->value = (uint8_t*)base + count * 8;
    return out;
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpEventHandlerInput_hknpEvent_call

// @f4 0x14042f990
namespace ns_BSTArray_end_TESObjectREFR {
// Returns an iterator one past the last element of a pointer array, or a null iterator when the array is empty. Name unknown.
struct BSTArray_end_TESObjectREFR_Array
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

    Iterator BSTArray_end_TESObjectREFR() const;
};

BSTArray_end_TESObjectREFR_Array::Iterator BSTArray_end_TESObjectREFR_Array::BSTArray_end_TESObjectREFR() const
{
    unsigned int uiCount = uiSize;
    if (uiCount == 0)
    {
        return Iterator(nullptr);
    }
    return Iterator(&pData[uiCount]);
}
}   // namespace ns_BSTArray_end_TESObjectREFR

// @f4 0x14042f9c0
namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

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

// @f4 0x14042f9f0
namespace ns_BSTArray_end_TESObjectREFR_2 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_TESObjectREFR_2(SourceStruct* self, uint64_t* dest) {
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
}   // namespace ns_BSTArray_end_TESObjectREFR_2

// @f4 0x14042fa20
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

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

// @f4 0x14042fa50
namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_end {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;

    uint64_t** BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_end(uint64_t** result);
};

uint64_t** Object::BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_end(uint64_t** result)
{
    if (count == 0)
    {
        *result = 0;
        return result;
    }
    *result = entries + count;
    return result;
}
}   // namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_end

// @f4 0x14042fa80
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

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
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_end

// @f4 0x14042fab0
namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_end {
// A small pointer array with inline storage.  src: reasoned name
struct SmallPtrArray {
    uint32_t m_uFlags;          // +0x00
    union {
        void* m_pData;          // +0x08
        uint8_t m_inline[0x200];
    };
    uint32_t m_uSize;           // +0x208
};

// Returns a pointer to the slot at the current size.  src: reasoned name
void** BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_end(SmallPtrArray* self, void** pOut)
{
    uint32_t n = self->m_uSize;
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
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_end

// @f4 0x14042faf0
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

// @f4 0x14042fb20
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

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

// @f4 0x14042fb50
namespace ns_BSTArray_end_TESObjectREFR_3 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_TESObjectREFR_3(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_TESObjectREFR_3

// @f4 0x14042fb70
namespace ns_BSTArray_end_TESObjectREFR_4 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Element* elements;
    uint8_t unknown010[0x8];
    uint32_t count;
};

Element** BSTArray_end_TESObjectREFR_4(Object* object, Element** result)
{
    if (object->count == 0)
    {
        *result = nullptr;
        return result;
    }
    *result = &object->elements[object->count];
    return result;
}
}   // namespace ns_BSTArray_end_TESObjectREFR_4

// @f4 0x14042fba0
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_end {
uint64_t BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_end(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) * 0x58) + value2);
    return arg2;
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_end

// @f4 0x14042fbd0
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_end {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned int u18;
};

struct Arg1
{
	unsigned __int64 u0;
};

Arg1* BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_end(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u18)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = apThis->u8 + (((unsigned __int64)apThis->u18 * 5) * 8);
	return apArg1;
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_end

// @f4 0x14042fc00
namespace ns_BSTArray_end_TESObjectREFR_5 {
uint64_t BSTArray_end_TESObjectREFR_5(uint64_t arg1, uint64_t arg2)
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
}   // namespace ns_BSTArray_end_TESObjectREFR_5

// @f4 0x14042fc30
namespace ns_hkVector4f_equal {
// src: Havok hkVector4Comparison
struct hkVector4Comparison_14042fc30
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkVector4_14042fc30
{
    hkVector4Comparison_14042fc30 hkVector4f_equal(const hkVector4_14042fc30& other) const; // equal
    __m128 quad;
};

hkVector4Comparison_14042fc30 hkVector4_14042fc30::hkVector4f_equal(const hkVector4_14042fc30& other) const
{
    hkVector4Comparison_14042fc30 result;
    result.mask = _mm_cmpeq_ps(other.quad, quad);
    return result;
}
}   // namespace ns_hkVector4f_equal

// @f4 0x14042fc40
namespace ns_hkVector4f_equals3 {
struct Vector3
{
    float x;
    float y;
    float z;
    float unknown00c;
};

int hkVector4f_equals3(const Vector3& object, const Vector3& other, float tolerance)
{
    __m128 delta = _mm_load_ps(&object.x);
    __m128 limit = _mm_set1_ps(tolerance);
    delta = _mm_sub_ps(delta, _mm_load_ps(&other.x));
    delta = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(delta), 1), 1));
    return (_mm_movemask_ps(_mm_cmple_ps(delta, limit)) & 7) == 7;
}
}   // namespace ns_hkVector4f_equals3

// @f4 0x14042fc70
namespace ns_hkAabb_equals {
struct BoundPair {
    uint32_t hkAabb_equals(const BoundPair& other) const;

    __m128 center;
    __m128 extent;
};

// True when the x, y and z lanes of both vectors are equal.
uint32_t BoundPair::hkAabb_equals(const BoundPair& other) const {
    __m128 equal = _mm_and_ps(_mm_cmpeq_ps(other.extent, extent), _mm_cmpeq_ps(other.center, center));
    return (_mm_movemask_ps(equal) & 7) == 7;
}
}   // namespace ns_hkAabb_equals

// @f4 0x14042fca0
namespace ns_hkSignal2_GlobalSlot_matchMethod_TESObjectREFR {
// src: reasoned name; compares a pointer payload only for value type 8.
int MatchesTypedPointerPayload(void* object, void* const* value, unsigned int type)
{
    if (type == 8 && *value == *reinterpret_cast<void**>(static_cast<char*>(object) + 0x18))
        return 1;
    return 0;
}
}   // namespace ns_hkSignal2_GlobalSlot_matchMethod_TESObjectREFR

// @f4 0x14042fcc0
namespace ns_hkFlags_void_int_orWith {
// src: REASONED enables all bits selected by the mask.
void EnableMaskedFlags(uint32_t* flags, uint32_t mask) {
    *flags |= mask;
}
}   // namespace ns_hkFlags_void_int_orWith

// @f4 0x14042fcd0
namespace ns_hkVector4fComparison_setAnd {
// src: Havok hkVector4
struct hkVector4_14042fcd0
{
    void hkVector4fComparison_setAnd(const hkVector4_14042fcd0& a, const hkVector4_14042fcd0& b); // setAnd
    __m128 quad;
};

void hkVector4_14042fcd0::hkVector4fComparison_setAnd(const hkVector4_14042fcd0& a, const hkVector4_14042fcd0& b)
{
    quad = _mm_and_ps(a.quad, b.quad);
}
}   // namespace ns_hkVector4fComparison_setAnd

// @f4 0x14042fce0
namespace ns_hkVector4f_setMul4 {
void hkVector4f_setMul4(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_mul_ps(*a, *b);
}
}   // namespace ns_hkVector4f_setMul4

// @f4 0x14042fcf0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdRay_setOriginDirection {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

// src: reasoned name (hkcdRay from the SDK's hkcdRay.h/.inl, members under their real names)
struct hkcdRay
{
    void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction);
    void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction);
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

void hkcdRay::setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = origin;
}
}   // namespace ns_hkcdRay_setOriginDirection
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
