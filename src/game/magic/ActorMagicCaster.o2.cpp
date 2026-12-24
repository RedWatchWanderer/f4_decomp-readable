// Functions of game/magic/ActorMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <Windows.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140c56030
namespace ns_BSAnimationGraphChannel_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSAnimationGraphChannel_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* BSAnimationGraphChannel_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(&apArg1->m10, apArg2);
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
}   // namespace ns_BSAnimationGraphChannel_scalar_deleting_dtor

// @f4 0x140c560a0
namespace ns_MagicItemDataCollector_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MagicItemTraversalFunctor_vftable[];
extern unsigned char MagicItemDataCollector_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

void* MagicItemDataCollector_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = MagicItemDataCollector_vftable;
    if ((&apArg1->m10)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    apArg1->m0 = MagicItemTraversalFunctor_vftable;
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
}   // namespace ns_MagicItemDataCollector_scalar_deleting_dtor

// @f4 0x140c56140
namespace ns_RefAttachTechniqueInput_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);
void* BSAttachTechniques_AttachTechniqueInput_dtor(void*);

void* RefAttachTechniqueInput_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m40, apArg2);
    BSAttachTechniques_AttachTechniqueInput_dtor(apArg1);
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
}   // namespace ns_RefAttachTechniqueInput_scalar_deleting_dtor

// @f4 0x140c561c0
namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Add {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140c561c0 {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140c561c0::BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Add(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Add

// @f4 0x140c56240
namespace ns_ReticuleController_Add {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }
    uint32_t* GetData() throw() { return (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct IntArray_140c56240 : public BSTSmallArrayHeapAllocator<4>
{
    BSTArrayBase base;          // 0x10

    void ReticuleController_Add(uint32_t value);
};

void IntArray_140c56240::ReticuleController_Add(uint32_t value)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < base.size && found == 0xffffffff; ++i)
        if (((capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap)[i] == value)
            found = i;
    if (found >= base.size)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(uint32_t));
        if (index != 0xffffffff)
        {
            uint32_t* p = &((capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap)[index];
            if (p)
                *p = value;
        }
    }
}
}   // namespace ns_ReticuleController_Add

// @f4 0x140c562f0
namespace ns_BSTArray_AddUninitialized_ActorMagicCaster {
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ActorMagicCaster

// @f4 0x140c56330
namespace ns_BSTArray_AddUninitialized_ActorMagicCaster_2 {
// The allocator functor's vtable for a four-element small array.
// src: RTTI (??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$03@@@@6B@)
extern "C" char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable[];

// The small-array allocator: a capacity-and-flags word, a count and the heap block.
struct SmallArrayAllocator {
    uint32_t capacityAndFlags;  // +0x00
    uint32_t size;              // +0x04
    void* data;                 // +0x08
};

// The small array: the allocator followed by the shared array base.  src: reasoned name
struct SmallArray {
    SmallArrayAllocator allocator;  // +0x00
    BSTArrayBase base;              // +0x10
};

// The stack allocator functor handed to the array.  src: reasoned name
struct AllocatorFunctor {
    void* vtable;     // +0x00
    void* allocator;  // +0x08
};

// Appends one four-byte element and returns its index, or -1 when the array is full.
uint32_t BSTArray_AddUninitialized_ActorMagicCaster(SmallArray* self)
{
    uint32_t capacity = self->allocator.capacityAndFlags;

    AllocatorFunctor functor;
    functor.allocator = self;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable;

    return self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity & 0x7fffffff, 4);
}
}   // namespace ns_BSTArray_AddUninitialized_ActorMagicCaster_2

// @f4 0x140c56370
namespace ns_ReticuleController_CheckUpdate {
struct TimedInlineWordArray {
  uint32_t capacityFlags;
  union Storage {
    const uint32_t *heap;
    uint32_t inlineValues[2];
  } storage;
  BSTArrayBase elements;
  uint64_t nextTick;
  const uint32_t *Data() const {
    return capacityFlags & 0x80000000 ? storage.inlineValues : storage.heap;
  }
};
// src: reasoned — accepts a matching first key at most once per 200 system
// ticks.
bool AcceptTimedFirstKey(TimedInlineWordArray *object, uint32_t key) {
  if (object->elements.size && object->Data()[0] == key &&
      GetTickCount64() >= object->nextTick) {
    object->nextTick = GetTickCount64() + 200;
    return true;
  }
  return false;
}
}   // namespace ns_ReticuleController_CheckUpdate

// @f4 0x140c563c0
namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Clear {
// BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c563c0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140c563c0 {
    void BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Clear(bool a_freeMemory);

    SmallArrayAllocator_140c563c0 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140c563c0::BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Clear

// @f4 0x140c56410
namespace ns_BSTArray_DestructItems_ActorMagicCaster {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ActorMagicCaster()
{
}
}   // namespace ns_BSTArray_DestructItems_ActorMagicCaster

// @f4 0x140c56420
namespace ns_BSLight_GetLight {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* BSLight_GetLight(Object* obj)
{
    return obj->field;
}
}   // namespace ns_BSLight_GetLight

// @f4 0x140c56430
namespace ns_ActorMagicCaster_IsFlagSet {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActorMagicCaster_IsFlagSet(char* arg0, uint32_t arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0xF8));
    bool value2 = (value1 & arg1) != 0;
    return value2;
}
}   // namespace ns_ActorMagicCaster_IsFlagSet

// @f4 0x140c56440
namespace ns_BSTempEffect_IsKindOf_NiRTTI {
struct Node
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
    Node* next;
};

bool BSTempEffect_IsKindOf_NiRTTI(Node* object, Node* target)
{
    Node* current = object->unknown010();
    while (current != NULL)
    {
        if (current == target)
            return true;
        current = current->next;
    }
    return false;
}
}   // namespace ns_BSTempEffect_IsKindOf_NiRTTI

// @f4 0x140c56480
namespace ns_BSTempEffect_IsKindOf_NiRTTI_BSTempEffect {
struct Node
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
    Node* next;
};

bool BSTempEffect_IsKindOf_NiRTTI_BSTempEffect(Node* object, Node* target)
{
    if (target != nullptr)
    {
        Node* current = target->unknown010();
        if (current != nullptr)
        {
            do
            {
                if (current == object)
                    return true;
                current = current->next;
            } while (current != nullptr);
        }
    }
    return false;
}
}   // namespace ns_BSTempEffect_IsKindOf_NiRTTI_BSTempEffect

// @f4 0x140c564c0
namespace ns_ReticuleController_LoadGame {
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
bool BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_SetSize(void*, uint32_t);
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

void ReticuleController_LoadGame(void* pThis, void* stream) {
    char* self = (char*)pThis;
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_SetSize(self, count);

    for (uint32_t i = 0; i < count; ++i) {
        uint32_t* arr = (*(uint32_t*)self & 0x80000000) ? (uint32_t*)(self + 8) : *(uint32_t**)(self + 8);
        uint32_t val;
        BGSLoadGameBuffer_LoadDataEndian(stream, &val, 4, 4);
        arr[i] = val;
    }
}
}   // namespace ns_ReticuleController_LoadGame

// @f4 0x140c56550
namespace ns_BSTArray_MoveItems_ActorMagicCaster {
extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_140c56550 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void BSTArray_MoveItems_ActorMagicCaster(Array_140c56550* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->base, items, destIndex, srcIndex, count, 4);
}
}   // namespace ns_BSTArray_MoveItems_ActorMagicCaster

// @f4 0x140c56590
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorMagicCaster {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void ActorWardHealthChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorMagicCaster(Object* object, uint8_t flag)
{
    float result;
    ActorWardHealthChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown020, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorMagicCaster

// @f4 0x140c56710
namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Remove {
extern "C" void BSTArrayBase_MoveItems(void* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Cls_140c56710 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t size;
};

extern "C" void BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Remove(Cls_140c56710* self, uint32_t srcIndex, uint32_t count)
{
    uint32_t size = self->size;
    if (count == size) {
        void* data;
        if (self->flags & 0x80000000U) {
            data = &self->unk08;
        } else {
            data = *reinterpret_cast<void**>(&self->unk08);
        }
        if (data != nullptr) {
            self->size = 0;
        }
        return;
    }
    uint32_t remaining = size - srcIndex - count;
    void* data;
    if (self->flags & 0x80000000U) {
        data = &self->unk08;
    } else {
        data = *reinterpret_cast<void**>(&self->unk08);
    }
    BSTArrayBase_MoveItems(&self->size, data, srcIndex, srcIndex + count, remaining, 4);
    self->size -= count;
}
}   // namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_Remove

// @f4 0x140c56800
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorMagicCaster {
class Actor;

class ActorWardHealthChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_ActorMagicCaster(BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorMagicCaster

// @f4 0x140c56810
namespace ns_ReticuleController_SaveGame {
// src: PC_PDB_2019 (BGSSaveGameBuffer, 24 bytes: the buffer at 0x8, its size at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveVariableSizedValue(unsigned int auiValue) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&Buffer[iBufferPosition]) = kValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* Buffer;                      // 0x08 (BGSSaveLoadBuffer)
    unsigned int iBufferSize;          // 0x10
    unsigned int iBufferPosition;      // 0x14
};

namespace
{
    // src: PC_PDB_2019 (ReticuleController: a small array of form ids (local storage while bit 31 of the capacity is set))
    class ReticuleController
    {
    public:
        void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

        // The id count; a controller that was never created has none.
        unsigned int QSize() const { return this ? uiSize : 0; }

        unsigned int uiCapacityAndFlags;   // 0x00
        unsigned int uiPad04;
        unsigned int* pHeapData;           // 0x08
        unsigned int uiSize;               // 0x10
    };

    // Saves the controller's form ids: their count, then each one.
    // src: PC_PDB_2019 0x140c56810
    void ReticuleController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
    {
        const unsigned int uiCount = QSize();
        apSaveGameBuffer->SaveVariableSizedValue(uiCount);
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            const unsigned int* pIds = (uiCapacityAndFlags & 0x80000000) ? reinterpret_cast<const unsigned int*>(&pHeapData) : pHeapData;
            const unsigned int uiFormID = pIds[i];
            apSaveGameBuffer->SaveData(uiFormID);
        }
    }
}
}   // namespace ns_ReticuleController_SaveGame

// @f4 0x140c56920
namespace ns_BSAttachTechniques_AttachTechniqueInput_SetRoot {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSAttachTechniques_AttachTechniqueInput_SetRoot(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        long value1 = _InterlockedIncrement(reinterpret_cast<long*>((arg1 + 0x8)));
    }
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value2 != arg1) {
        if (arg1 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((arg1 + 0x8)));
        }
        *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
        if (value2 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value2);
                (*reinterpret_cast<void (***)(char*)>(value2))[1](value2);
            }
        }
    }
    if (arg1 != 0) {
        long value10 = _InterlockedDecrement(reinterpret_cast<long*>((arg1 + 0x8)));
        if (value10 == 0) {
            char* value11 = *reinterpret_cast<char**>(arg1);
            (*reinterpret_cast<void (***)(char*)>(arg1))[1](arg1);
        }
    }
}
}   // namespace ns_BSAttachTechniques_AttachTechniqueInput_SetRoot

// @f4 0x140c56980
namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_SetSize {
struct MagicSystem_CastingSource;  // MagicSystem::CastingSource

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

// BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>
struct MagicSystem_CastingSourceArraySmall4 : BSTSmallArrayHeapAllocator<4>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool MagicSystem_CastingSourceArraySmall4::SetSize(uint32_t newSize)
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
                result = Allocate(newSize, 4  /* sizeof(MagicSystem::CastingSource) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(MagicSystem::CastingSource) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_MagicSystem_CastingSource_BSTSmallArrayHeapAllocator_4_SetSize

// @f4 0x140c56a30
namespace ns_MagicItem_UsesProjectile {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool MagicItem_UsesProjectile(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*)>(arg0))[107](arg0);
    bool value3 = result2 == 2;
    return value3;
}
}   // namespace ns_MagicItem_UsesProjectile
