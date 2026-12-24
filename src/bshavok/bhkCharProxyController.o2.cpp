// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x141dc7200
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_bhkCharProxyController {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_bhkCharProxyController(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_bhkCharProxyController

// @f4 0x141dc7250
namespace ns_bhkCharProxyController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharProxyController_dtor(void*, int);

void* bhkCharProxyController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharProxyController_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkCharProxyController_scalar_deleting_dtor

// @f4 0x141dc72b0
namespace ns_bhkCharProxyControllerCinfo_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x98];
    void* ma0; // +0xa0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char bhkCharProxyControllerCinfo_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* bhkCharacterControllerCinfo_dtor(Object*, int);

void* bhkCharProxyControllerCinfo_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = bhkCharProxyControllerCinfo_vftable;
    apArg1->ma0 = hkBaseObject_vftable;
    bhkCharacterControllerCinfo_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkCharProxyControllerCinfo_scalar_deleting_dtor

// @f4 0x141dc7320
namespace ns_bhkCharacterProxy_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterProxy_dtor(void*, int);

void* bhkCharacterProxy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharacterProxy_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkCharacterProxy_scalar_deleting_dtor

// @f4 0x141dc7380
namespace ns_hknpCharacterProxyListener_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter
{
    char pad00[0x58];
    hkMemoryAllocator* heap;   // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

class hknpCharacterProxyListener : public hkReferencedObject
{
public:
    void* hknpCharacterProxyListener_scalar_deleting_dtor(uint32_t flags);

};

// Destroys the listener and returns its memory to the Havok heap when bit 0 of the flags is set.
void* hknpCharacterProxyListener::hknpCharacterProxyListener_scalar_deleting_dtor(uint32_t flags)
{
    this->hknpCharacterProxyListener::~hknpCharacterProxyListener();
    if (flags & 1)
        operator delete(this, sizeof(hknpCharacterProxyListener));
    return this;
}
}   // namespace ns_hknpCharacterProxyListener_scalar_deleting_dtor

// @f4 0x141dc73e0
namespace ns_BSTArray_Add_BSTEventSink_bhkNonSupportContactEvent {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBhkNonSupportContactEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBhkNonSupportContactEventPtrArray::Add(BSTEventSinkBhkNonSupportContactEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBhkNonSupportContactEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBhkNonSupportContactEvent**>(data)[index]) BSTEventSinkBhkNonSupportContactEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_bhkNonSupportContactEvent

// @f4 0x141dc7440
namespace ns_BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_Add {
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

typedef BSTSmallArrayHeapAllocator<160> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to twenty pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0xa8
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_Add(SmallPointerArray* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_Add

// @f4 0x141dc74c0
namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_hknpBody_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_Add

// @f4 0x141dc7520
namespace ns_BSTArray_Add_bhkCharProxyManager_AddDynamicBodyContactCmd {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;  // 10
};

// src: reasoned name. One 0x50-byte item of the array.
struct ArrayItem150 {
    char unk[0x50];
};

void BSTArray_ConstructItems_u_int_u_int_bhkCharProxyManager_AddDynamicBodyContactCmd(AlignedHeapArrayParts* array, uint32_t index, uint32_t count, const ArrayItem150& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x50-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t BSTArray_Add_bhkCharProxyManager_AddDynamicBodyContactCmd(AlignedHeapArrayParts* array, const ArrayItem150& value)
{
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x50);
    if (index != 0xffffffff) {
        BSTArray_ConstructItems_u_int_u_int_bhkCharProxyManager_AddDynamicBodyContactCmd(array, index, 1, value);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_bhkCharProxyManager_AddDynamicBodyContactCmd

// @f4 0x141dc7590
namespace ns_BSTArray_Add_bhkCharProxyManager_DeferredHkObjectInteractionsCmd {
// src: PC_PDB_2019 0x141dc7590 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
extern uint8_t BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
void bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor(uint8_t*, uint8_t*);

uint32_t BSTArray_Add_bhkCharProxyManager_DeferredHkObjectInteractionsCmd(uint8_t* self, uint8_t* a1)
{
    uint64_t l18[2];
    uint32_t t0;
    uint32_t r1;
    t0 = *(uint32_t*)(self + 0x8);
    *(uint64_t*)((uint8_t*)l18 + 0x8) = (uint64_t)self;
    *(uint64_t*)((uint8_t*)l18) = (uint64_t)BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    r1 = BSTArrayBase_AddUninitialized((uint8_t*)((uint64_t)self + (uint64_t)0x10), ((uint8_t*)l18), t0, 0x18);
    *(uint64_t*)((uint8_t*)l18) = (uint64_t)BSTArrayBase_IAllocatorFunctor_vftable;
    if ((r1 != 0xffffffffu)) {
        if (((*(uint64_t*)(self) + (((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)2)) * (uint64_t)8)) != (uint64_t)0)) {
            bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor((uint8_t*)(*(uint64_t*)(self) + (((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)2)) * (uint64_t)8)), a1);
        }
    }
    return r1;
}
}   // namespace ns_BSTArray_Add_bhkCharProxyManager_DeferredHkObjectInteractionsCmd

// @f4 0x141dc7610
namespace ns_BSTArray_Add_bhkCharProxyManager_HandleBumpedCharacterCmd {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    uint8_t m10;
};

struct Object2
{
    __m128 m0;
    __m128 m10;
    void* m20;
    void* m28;
};

struct Object3
{
    __m128 m0;
    __m128 m10;
    void* m20;
    void* m28;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSTArray_Add_bhkCharProxyManager_HandleBumpedCharacterCmd(Object* aValue, Object2* apArg1)
{
    StackObj20 tmp;
    uint32_t value = aValue->m8;
    tmp.m8 = aValue;
    tmp.m0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    uint32_t result = BSTArrayBase_AddUninitialized((uint8_t*)aValue + 0x10, &tmp, value, 0x30);
    if (result != 0xFFFFFFFF)
    {
        uint64_t offset = ((uint64_t)result + (uint64_t)result * 2) * 16;
        void* dst = (uint8_t*)aValue->m0 + offset;
        if (dst != 0)
        {
            Object3* sub = (Object3*)dst;
            sub->m0 = apArg1->m0;
            sub->m10 = apArg1->m10;
            sub->m20 = apArg1->m20;
            sub->m28 = apArg1->m28;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_bhkCharProxyManager_HandleBumpedCharacterCmd

// @f4 0x141dc7690
namespace ns_BSTArray_Add_bhkCharProxyManager_TriggerVolumeEventCmd {
namespace bhkCharProxyManager {
// A trigger-volume event command: 24 bytes.
struct TriggerVolumeEventCmd {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};
}

// The heap block of a 16-byte-aligned BSTArray: data and capacity, the array's first subobject.
struct AlignedBlock : BSTArrayHeapAllocator {
};

// A 16-byte-aligned heap array allocator: its block is the array's first subobject, its functor is the
// allocator-side helper AddUninitialized grows through.  src: RTTI (vtable ??_7AllocatorFunctor@?$BSTAlignedHeapArrayAllocator@$0BA@@@6B@)
template <int Alignment>
struct BSTAlignedHeapArrayAllocator {
    typedef AlignedBlock Allocator;

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(Allocator* apAllocator) : allocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    uint32_t Add(const T& item);
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
// src: PC_PDB_2019 0x141dc7690
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::Add(const T& item)
{
    uint32_t currentCapacity = capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, currentCapacity, sizeof(T));
    if (index != (uint32_t)-1) {
        new (&static_cast<T*>(data)[index]) T(item);
    }
    return index;
}

template uint32_t BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(
    const bhkCharProxyManager::TriggerVolumeEventCmd& item);
}   // namespace ns_BSTArray_Add_bhkCharProxyManager_TriggerVolumeEventCmd

// @f4 0x141dc7730
namespace ns_BSTArray_AddUninitialized_bhkCharProxyController {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBhkNonSupportContactEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBhkNonSupportContactEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharProxyController

// @f4 0x141dc7770
namespace ns_BSTArray_AddUninitialized_bhkCharProxyController_2 {
struct BhkCharProxyController;  // bhkCharProxyController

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

// BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>
struct BhkCharProxyControllerPtrArraySmall160 : BSTSmallArrayHeapAllocator<160>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkCharProxyControllerPtrArraySmall160::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkCharProxyController*));
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharProxyController_2

// @f4 0x141dc77b0
namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_AddUninitialized {
struct HknpBody;  // hknpBody
class ScrapHeap;

// BSTArray<hknpBody*, BSScrapArrayAllocator>
struct HknpBodyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpBodyPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpBody*));
}
}   // namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141dc77f0
namespace ns_BSTArray_AddUninitialized_bhkCharProxyController_3 {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized_bhkCharProxyController(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x50);
    return result2;
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharProxyController_3

// @f4 0x141dc7830
namespace ns_BSTArray_AddUninitialized_bhkCharProxyController_4 {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized_bhkCharProxyController_2(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x18);
    return result2;
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharProxyController_4

// @f4 0x141dc7870
namespace ns_BSTArray_AddUninitialized_bhkCharProxyController_5 {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized_bhkCharProxyController_3(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x30);
    return result2;
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharProxyController_5

// @f4 0x141dc78b0
namespace ns_BSTArray_AddUninitialized_bhkCharProxyController_6 {
// Aligned heap allocator (16-byte alignment); the array's element data lives in front of the count.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;             // 0x00
    uint32_t capacity;      // 0x08
};

class AlignedArray : public BSTAlignedHeapArrayAllocator<16>
{
public:
    BSTArrayBase base;      // 0x10
};

uint32_t BSTArray_AddUninitialized_bhkCharProxyController_4(AlignedArray* array)
{
    uint32_t capacity = array->capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(array);
    return array->base.AddUninitialized(functor, capacity, 0x18);
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharProxyController_6

// @f4 0x141dc78f0
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_160_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_160_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 160); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_160_Allocate

// @f4 0x141dc7900
namespace ns_BSTSmallArrayHeapAllocator_160_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_160_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0xa0);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_160_Allocate

// @f4 0x141dc7910
namespace ns_bhkCharacterProxy_CheckSupport {
class hkVector4f;
struct hknpCharacterSurfaceInfo;
class bhkCharacterProxy
{
public:
    void CheckSupport(const hkVector4f& arDirection, hknpCharacterSurfaceInfo& arGround);
};

extern "C" void* bhkCharacterProxy_GethknpBSWorld(void* self);
extern "C" void hknpBSWorld_markForRead(void* world);
extern "C" void hknpBSWorld_unmarkForRead(void* world);
extern "C" void hknpBSWorld_unmarkForWrite(void* world);
extern "C" void bhkCharacterPointCollector_ctor(void* collector, unsigned int bodyId, void* userData, void* ignored);
extern "C" void bhkCharacterPointCollector_dtor(void* collector);
extern "C" void hknpCharacterProxy_checkSupportWithCollector(void* proxy, const hkVector4f* dir, hknpCharacterSurfaceInfo* ground, void* collector);

extern "C" __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;

// bhkCharacterProxy::CheckSupport  // src: PC_PDB_2019 0x141dc7910
void bhkCharacterProxy::CheckSupport(const hkVector4f& arDirection, hknpCharacterSurfaceInfo& arGround)
{
    char* self = (char*)this;
    void* sub = *(void**)(self + 0x10);
    if (sub == nullptr) return;
    void* owner = bhkCharacterProxy_GethknpBSWorld(self);
    void* userData;
    if (owner != nullptr) userData = *(void**)((char*)owner + 0x6d0);
    else userData = nullptr;
    int state = 0;
    void* world;
    if (bhkAutoWorldMark_UseEmptyMarks == 0) {
        if (userData != nullptr) {
            world = *(void**)((char*)userData + 0x60);
            if (world != nullptr) hknpBSWorld_markForRead(world);
            goto LABEL;
        }
    } else {
        state = 2;
    }
    world = nullptr;
LABEL:

    char collector[0x420];
    bhkCharacterPointCollector_ctor(collector, *(unsigned int*)((char*)sub + 0x30), userData, self + 0x20);
    *(void**)(self + 0x420) = userData;
    hknpCharacterProxy_checkSupportWithCollector(sub, &arDirection, &arGround, collector);
    *(void**)(self + 0x420) = nullptr;
    bhkCharacterPointCollector_dtor(collector);
    if (world != nullptr) {
        if (state == 0) hknpBSWorld_unmarkForRead(world);
        else hknpBSWorld_unmarkForWrite(world);
    }
}
}   // namespace ns_bhkCharacterProxy_CheckSupport

// @f4 0x141dc7a30
namespace ns_BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_Clear {
// BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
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
};

struct SmallArray {
    void BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // A8
};

void SmallArray::BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_Clear

// @f4 0x141dc7ab0
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_160_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_160_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_160_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_160_Deallocate

// @f4 0x141dc7ac0
namespace ns_BSTSmallArrayHeapAllocator_160_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_160_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_160_Deallocate

// @f4 0x141dc7ad0
namespace ns_BSTArray_DestructItems_bhkCharProxyController {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_bhkCharProxyController()
{
}
}   // namespace ns_BSTArray_DestructItems_bhkCharProxyController

// @f4 0x141dc7ae0
namespace ns_bhkCharacterProxy_GetRTTI {
struct NiRTTI;
extern const NiRTTI bhkCharacterProxy_ms_RTTI;

class bhkCharacterProxy {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkCharacterProxy::GetRTTI() const
{
    return &bhkCharacterProxy_ms_RTTI;
}
}   // namespace ns_bhkCharacterProxy_GetRTTI

// @f4 0x141dc7af0
namespace ns_bhkCharacterController_GetUp {
struct Obj { char m_pad[1]; };
Obj* bhkCharacterController_GetUp(Obj* self) { return (Obj*)((char*)self + 0x1d0); }
}   // namespace ns_bhkCharacterController_GetUp

// @f4 0x141dc7b00
namespace ns_bhkCharacterProxy_Gethk {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* bhkCharacterProxy_Gethk(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace ns_bhkCharacterProxy_Gethk

// @f4 0x141dc7b10
namespace ns_bhkCharacterProxy_GethkBodyId {
class hknpBodyId
{
public:
    hknpBodyId() : m_value(0x7FFFFFFF)
    {
    }

    explicit hknpBodyId(unsigned int auiValue) : m_value(auiValue)
    {
    }

    unsigned int m_value;                                   // +0x00
};

class bhkCharacterProxy
{
public:
    unsigned char m_pad_0000[0x30];                         // +0x00
    unsigned int m_uiBodyId;                                // +0x30
};

class bhkCharacterProxyOwner
{
public:
    hknpBodyId GethkBodyId() const;

    unsigned char m_pad_0000[0x10];                         // +0x00
    bhkCharacterProxy* m_pProxy;                            // +0x10
};

// src: PC_PDB_2019 0x141dc7b10
hknpBodyId bhkCharacterProxyOwner::GethkBodyId() const
{
    return m_pProxy ? hknpBodyId(m_pProxy->m_uiBodyId) : hknpBodyId();
}
}   // namespace ns_bhkCharacterProxy_GethkBodyId

// @f4 0x141dc7b50
namespace ns_bhkCharacterProxy_GethkLinearVelocity {
extern char g_vectorfConstants_2_m128_f32_0;  // the default value

// Returns the part at +0xA0 of the object's target (+0x10), or the default g_vectorfConstants_2_m128_f32_0 without a target.
char* bhkCharacterProxy_GethkLinearVelocity(const char* object)
{
    char* target = *reinterpret_cast<char* const*>(object + 0x10);
    if (target) {
        return target + 0xA0;
    }
    return &g_vectorfConstants_2_m128_f32_0;
}
}   // namespace ns_bhkCharacterProxy_GethkLinearVelocity

// @f4 0x141dc7b70
namespace ns_bhkCharacterProxy_GethkPosition {
struct Data70
{
    uint64_t unk00;
};

struct Target
{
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
    Data70 unk70;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    Target* target;
};

extern Data70 g_vectorfConstants_2_m128_f32_0;

Data70* bhkCharacterProxy_GethkPosition(Holder* holder)
{
    if (holder->target)
        return &holder->target->unk70;
    return &g_vectorfConstants_2_m128_f32_0;
}
}   // namespace ns_bhkCharacterProxy_GethkPosition

// @f4 0x141dc7d00
namespace ns_BSTArray_MoveItems_bhkCharProxyController {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBhkNonSupportContactEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBhkNonSupportContactEvent*));
}
}   // namespace ns_BSTArray_MoveItems_bhkCharProxyController

// @f4 0x141dc7d30
namespace ns_BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_MoveItems {
struct BhkCharProxyController;  // bhkCharProxyController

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

// BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>
struct BhkCharProxyControllerPtrArraySmall160 : BSTSmallArrayHeapAllocator<160>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BhkCharProxyControllerPtrArraySmall160::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, sizeof(BhkCharProxyController*));
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_MoveItems

// @f4 0x141dc7d70
namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_Notify {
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

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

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
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_bhkCharacterMoveFinishEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_bhkCharacterMoveFinishEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_Notify

// @f4 0x142c00700
namespace ns_atexit_ProxyControllerA {
extern uint32_t ProxyControllerA;
extern uint64_t ProxyControllerA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t ProxyControllerA_iSize;

void BSTArray_DestructItems_bhkCharProxyController(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void atexit_ProxyControllerA()
{
    if ((ProxyControllerA & 0x80000000u) != 0 || ProxyControllerA_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_DestructItems_bhkCharProxyController(&ProxyControllerA, 0, ProxyControllerA_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&ProxyControllerA);
        ProxyControllerA_iSize = 0;
    }
    BSTArrayBase_dtor(&ProxyControllerA_iSize);
}
}   // namespace ns_atexit_ProxyControllerA
