// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"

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
struct ReferenceFactory
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const TESObjectREFRFactory_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(ReferenceFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

ReferenceFactory* TESObjectREFRFactory_scalar_deleting_dtor(ReferenceFactory* factory, uint32_t deleteFlags)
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

// @f4 0x140429350
namespace ns_BSTArray_Add_BSTEventSink_ActorValueEvents_ActorValueChangedEvent {
struct Item;

// A BSTArray of item pointers: the heap block, its capacity and the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer to the array; returns its index, or UINT32_MAX when no slot could be added.
uint32_t BSTArray_Add_BSTEventSink_ActorValueEvents_ActorValueChangedEvent(ItemArray* array, Item* const& item)
{
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                             sizeof(Item*));
    if (index != UINT32_MAX)
    {
        Item** slot = static_cast<Item**>(array->data) + index;
        if (slot)
        {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_ActorValueEvents_ActorValueChangedEvent

// @f4 0x1404293b0
namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBSAnimationGraphEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBSAnimationGraphEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSAnimationGraphEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSAnimationGraphEvent**>(data)[index]) BSTEventSinkBSAnimationGraphEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Add

// @f4 0x140429410
namespace ns_BSTArray_Add_BSTEventSink_InventoryInterface_CountChangedEvent {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_InventoryInterface_CountChangedEvent(BSTEventSinkInventoryInterface_CountChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryInterface_CountChangedEventPtrArray::BSTArray_Add_BSTEventSink_InventoryInterface_CountChangedEvent(BSTEventSinkInventoryInterface_CountChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(data)[index]) BSTEventSinkInventoryInterface_CountChangedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_InventoryInterface_CountChangedEvent

// @f4 0x140429470
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Add(BSTEventSinkActivation_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkActivation_EventPtrArray::BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Add(BSTEventSinkActivation_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkActivation_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkActivation_Event**>(data)[index]) BSTEventSinkActivation_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Add

// @f4 0x1404294d0
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Add_TESObjectREFR {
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
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_NiAVObject_BSScrapArrayAllocator_Add_TESObjectREFR(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Add_TESObjectREFR

// @f4 0x140429530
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
uint32_t BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Add(SmallPointerArray* array, void* const& entry)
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
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Add

// @f4 0x1404295b0
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Add_TESObjectREFR {
// src: RTTI (class key)
class TESBoundObject;

class ScrapHeap;

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
struct TESBoundObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(TESBoundObject*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESBoundObjectPtrArrayScrap::Add(TESBoundObject*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESBoundObject*));
    new (&static_cast<TESBoundObject**>(data)[index]) TESBoundObject*(static_cast<TESBoundObject*&&>(item));
    return index;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Add_TESObjectREFR

// @f4 0x140429610
namespace ns_BSTArray_Add_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject {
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
uint32_t BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap::Add(BSTTupleBhkNPCollisionObjectBhkNPCollisionObject&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBhkNPCollisionObjectBhkNPCollisionObject));
    new (&static_cast<BSTTupleBhkNPCollisionObjectBhkNPCollisionObject*>(data)[index]) BSTTupleBhkNPCollisionObjectBhkNPCollisionObject(static_cast<BSTTupleBhkNPCollisionObjectBhkNPCollisionObject&&>(item));
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject

// @f4 0x140429670
namespace ns_BSTArray_Add_BSTTuple_NiPointer_bhkNPCollisionObjectBase_u_int {
struct Object;
struct Arg1;
struct Elem2_8;
struct Type3_0;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	Type3_0* p0;
	unsigned int u8;
};

struct Elem2_8
{
	Type3_0* p0;
	unsigned int u8;
	char pad0c[0x4];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_Add_BSTTuple_NiPointer_bhkNPCollisionObjectBase_u_int(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x10);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	unsigned int v2 = (unsigned int)r0;
	if (v1)
	{
	v1->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v1->p0 = v3;
	v1->u8 = apArg1->u8;
	}
	return v2;
}
}   // namespace ns_BSTArray_Add_BSTTuple_NiPointer_bhkNPCollisionObjectBase_u_int

// @f4 0x1404296f0
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Add {
struct Entry
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
};

// A scrap-heap array of 0x28-byte entries.
struct EntryStorage
{
	uint32_t BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Add(const Entry& a_value);

	BSScrapArrayAllocator allocator;  // 00
	BSTArrayBase          base;       // 18
};

void ConstructScrapArrayEntries(EntryStorage* a_storage, uint32_t a_index, uint32_t a_count, const Entry& a_value);

// src: reasoned - appends a copy of a_value; returns its index, or -1 when the array could not grow.
uint32_t EntryStorage::BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Add(const Entry& a_value)
{
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
	uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Entry));
	if (index != (uint32_t)-1)
		ConstructScrapArrayEntries(this, index, 1, a_value);
	return index;
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Add

// @f4 0x140429760
namespace ns_BSTArray_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount {
class ScrapHeap; // src: PDB 1.10.155

// The object held by an intrusive smart pointer; its first word is the ref count.  // src: PDB 1.10.155
struct BipedAnim
{
    volatile long refCount;
};

// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BipedAnimPtr
{
    BipedAnim* pPtr;
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    BipedAnimPtr* pBuffer;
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
uint32_t BSTArray_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(BipedAnimScrapArray* array, const BipedAnimPtr* value)
{
    ScrapAllocatorFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.pAllocator = &array->allocator;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocator.uiAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        BipedAnimPtr* dest = &array->allocator.pBuffer[index];
        if (dest != nullptr)
        {
            dest->pPtr = value->pPtr;
            if (value->pPtr != nullptr)
                _InterlockedIncrement(&value->pPtr->refCount);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount

// @f4 0x1404297d0
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_TESObjectREFR {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_TESObjectREFR(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_TESObjectREFR

// @f4 0x140429800
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Add {
// Ten values copied as one block.
struct EntryData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
};

// Three flag bytes copied as one block.
struct EntryFlags {
    uint8_t unk0;
    uint8_t unk1;
    uint8_t unk2;
};

// A 0x38-byte record kept in a pooled list.
struct PoolEntry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    EntryData data;
    uint8_t unk34;
    EntryFlags flags;
};

// A list of records allocated from fixed-size blocks.
struct PoolList {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t count;

    PoolEntry* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Reserve();
    uint32_t BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Add(const PoolEntry& entry);
};

// Appends a copy of the entry to the list and returns the new entry's index.
uint32_t PoolList::BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Add(const PoolEntry& entry)
{
    PoolEntry* slot = BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Reserve();
    if (slot) {
        slot->unk00 = entry.unk00;
        slot->unk04 = entry.unk04;
        slot->unk08 = entry.unk08;
        slot->data = entry.data;
        slot->unk34 = entry.unk34;
        slot->flags = entry.flags;
    }
    return count - 1;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x1404298a0
namespace ns_AddAliasContainerListFunctor_AddAliasContainerObject {
// src: PC_PDB_2019 0x1404298a0
class TESQuest;
class TESGlobal;
class TESObjectCELL;
class BGSKeyword;
class BGSPreviewTransformData;
class ScrapHeap;
class BSExtraData;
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
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFlags;
    FormType formType;
};

// src: modding community
class TESObject : public TESForm {};

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

namespace BGSMod {
namespace Template {
class Items : public BaseFormComponent {
    BSTArrayHeapAllocator itemAllocator;
    BSTArrayBase items;
};
}
}

// src: RTTI
class BGSPreviewTransform : public BaseFormComponent {
    BGSPreviewTransformData* transform;
};

// The tag set is indexed separately from the form component.
// src: PC_PDB_2019 0x140055080
class BGSSoundTagComponent : public BaseFormComponent {};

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

// src: modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    long refCount;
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

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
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
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        if (ptr)
            ptr->DecRef();
    }
    BSTSmartPointer& operator=(T* value) {
        if (value != ptr) {
            if (value)
                value->IncRef();
            if (ptr)
                ptr->DecRef();
            ptr = value;
        }
        return *this;
    }
    T* operator->() const { return ptr; }

private:
    T* ptr;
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

// src: PC_PDB_2019 0x141b10910
class BSReadWriteLock {
    unsigned int writerThread;
    unsigned int lockState;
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

// @f4 0x140429ba0
namespace ns_TESObjectREFR_AddDynamicIdleCRC {
// Does nothing (an empty override or callback).
void TESObjectREFR_AddDynamicIdleCRC()
{
}
}   // namespace ns_TESObjectREFR_AddDynamicIdleCRC

// @f4 0x140429bb0
namespace ns_BSTArray_AddUninitialized_TESObjectREFR {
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
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR

// @f4 0x140429bf0
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_2 {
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
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_2

// @f4 0x140429c30
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_3 {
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
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_3

// @f4 0x140429c70
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_4 {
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
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_4

// @f4 0x140429cb0
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_5 {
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
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_5

// @f4 0x140429cf0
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

// @f4 0x140429d30
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_6 {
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
    uint32_t BSTArray_AddUninitialized_TESObjectREFR();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_TESObjectREFR()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_6

// @f4 0x140429d70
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

// @f4 0x140429db0
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_7 {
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
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_7

// @f4 0x140429df0
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_8 {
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
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_8

// @f4 0x140429e30
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_9 {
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
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_9

// @f4 0x140429e70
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

// @f4 0x140429eb0
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_10 {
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
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_10

// @f4 0x140429ef0
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 512); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Allocate

// @f4 0x140429f00
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectREFR {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESObjectREFR(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectREFR

// @f4 0x140429f50
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_2 {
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
    void* BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_2

// @f4 0x140429fb0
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

// @f4 0x14042a050
namespace ns_CalcContainerWeight_CalcItemWeight {
extern void BGSInventoryItem_ForEachStack_CalcContainerWeight(void *entry, void *calculator);
// src: RTTI for CalcContainerWeight, reasoned reset and evaluation of one
// entry.
float CalculateContainerEntryWeight(void *calculator, void *entry) {
  void *object = *static_cast<void **>(entry);
  uint8_t *data = static_cast<uint8_t *>(calculator);
  *reinterpret_cast<float *>(data + 0x20) = 0.0f;
  *reinterpret_cast<void **>(data + 0x18) = object;
  BGSInventoryItem_ForEachStack_CalcContainerWeight(entry, calculator);
  return *reinterpret_cast<float *>(data + 0x20);
}
}   // namespace ns_CalcContainerWeight_CalcItemWeight

// @f4 0x14042a080
namespace ns_TESMagicTargetForm_CanBeMagicTarget {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESMagicTargetForm_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

bool TESMagicTargetForm_CanBeMagicTarget(uint64_t arg1)
{
    const uint64_t callResult1 = RTDynamicCast(arg1, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESMagicTargetForm_RTTI_Type_Descriptor), 0);
    return callResult1 != 0;
}
}   // namespace ns_TESMagicTargetForm_CanBeMagicTarget

// @f4 0x14042a0b0
namespace ns_TESObjectREFR_CheckForCurrentAliasPackage {
class TESObjectREFR;

int TESObjectREFR_CheckForCurrentAliasPackage(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_CheckForCurrentAliasPackage

// @f4 0x14042a0c0
namespace ns_BSTArray_Clear_TESObjectREFR {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectREFR

// @f4 0x14042a0f0
namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSAnimationGraphEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14042a120
namespace ns_BSTArray_Clear_TESObjectREFR_2 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectREFR_2

// @f4 0x14042a150
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActivation_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_Clear

// @f4 0x14042a180
namespace ns_BSTArray_Clear_TESObjectREFR_3 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_TESObjectREFR(bool enable);
};

void NiCamera::BSTArray_Clear_TESObjectREFR(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectREFR_3

// @f4 0x14042a1b0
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

void NiCamera::BSTArray_NiAVObject_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Clear

// @f4 0x14042a1e0
namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Clear {
// BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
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

struct SmallArray {
    void BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray::BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Clear

// @f4 0x14042a220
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

void NiCamera::BSTArray_TESBoundObject_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Clear

// @f4 0x14042a250
namespace ns_BSTArray_Clear_TESObjectREFR_4 {
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondData;  // BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>

// BSTArray<BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectREFR_4

// @f4 0x14042a280
namespace ns_BSTArray_Clear_TESObjectREFR_5 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_TESObjectREFR_2(bool enable);
};

void NiCamera::BSTArray_Clear_TESObjectREFR_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectREFR_5

// @f4 0x14042a2b0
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

void NiCamera::BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_Clear

// @f4 0x14042a2e0
namespace ns_BSTArray_Clear_TESObjectREFR_6 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_TESObjectREFR_3(bool enable);
};

void NiCamera::BSTArray_Clear_TESObjectREFR_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectREFR_6

// @f4 0x14042a310
namespace ns_BSTArray_Clear_TESObjectREFR_7 {
class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct SharedData;
void BipedAnim_dtor(SharedData* data);

struct SharedData
{
    long refCount;

    ~SharedData() { BipedAnim_dtor(this); }

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }
};

class BSScrapArrayAllocator
{
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

struct SharedDataArray : BSScrapArrayAllocator, BSTArrayBase
{
    void BSScrapArrayAllocator_Deallocate();
    void BSTArray_Clear_TESObjectREFR_4(bool freeMemory);
};

// Releases every element, optionally frees the block, and empties the array.
void SharedDataArray::BSTArray_Clear_TESObjectREFR_4(bool freeMemory)
{
    SharedData** items = static_cast<SharedData**>(data);
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            SharedData* item = items[i];
            if (item && _InterlockedDecrement(&item->refCount) == 0)
                delete item;
        }
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectREFR_7

// @f4 0x14042a3c0
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[56];
    };

    struct Page {
        Elem items[32];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void Clear(bool freePages);
};

void BSTObjectArena::Clear(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 32) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x14042a510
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

struct QueuePage
{
    QueueRecord records[32];
    QueuePage* next;
};

struct PagedQueue
{
    PagePool* pool;
    QueuePage* firstPage;
    QueuePage** appendLink;
    QueuePage* lastPage;
    QueuePage* freePages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ClearFront(PagedQueue* queue, bool releasePage)
{
    ++queue->readCursor;
    QueuePage*& head = queue->firstPage;
    QueuePage* page = head;
    if (queue->readCursor >= page->records + 32)
    {
        QueuePage* next = page->next;
        if (page == queue->lastPage)
        {
            queue->appendLink = &head;
            queue->writeCursor = 0;
            queue->readCursor = 0;
            queue->lastPage = 0;
        }
        else
        {
            queue->readCursor = next->records;
        }

        if (releasePage)
            BSTObjectArenaScrapAlloc_Deallocate(queue, page);
        else
        {
            page->next = queue->freePages;
            queue->freePages = head;
        }
        head = next;
    }
    --queue->count;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x14042a5a0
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

// @f4 0x14042a600
namespace ns_TESObjectREFR_CollectPickNodes {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::CollectPickNodes, slot 0xA0.
extern "C" void TESObjectREFR_CollectPickNodes(TESObjectREFR*)
{
}
}   // namespace ns_TESObjectREFR_CollectPickNodes

// @f4 0x14042a610
namespace ns_BSTArray_ConstructDefaultItems_TESObjectREFR {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_TESObjectREFR()
{
}
}   // namespace ns_BSTArray_ConstructDefaultItems_TESObjectREFR

// @f4 0x14042a620
namespace ns_BSTScatterTableKernel_ConstructEntry_TESObjectREFR {
struct BSTScatterTableKernel_ConstructEntry_TESObjectREFR_Target
{
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    uint64_t unk08;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_TESObjectREFR(BSTScatterTableKernel_ConstructEntry_TESObjectREFR_Target* self, uint64_t val_rdx, uint16_t* val_r8, uint8_t* val_r9)
{
    if (self != nullptr)
    {
        uint16_t r8_val = *val_r8;
        self->unk00 = r8_val;
        uint8_t r9_val = *val_r9;
        self->unk08 = val_rdx;
        self->unk02 = r9_val;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_TESObjectREFR

// @f4 0x14042a640
namespace ns_BSTScatterTableKernel_ConstructEntry_TESObjectREFR_2 {
struct RefCounted {
    long refCount;
};

struct Entry {
    uint32_t type;
    RefCounted* object;
    void* data;
};

void BSTScatterTableKernel_ConstructEntry_TESObjectREFR_2(Entry* entry, void* data, const uint32_t* type, RefCounted** object) {
    if (!entry)
        return;

    entry->type = *type;
    entry->object = *object;

    if (*object)
        _InterlockedIncrement(&(*object)->refCount);

    entry->data = data;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_TESObjectREFR_2

// @f4 0x14042a670
namespace ns_TESObjectREFR_ConvertScale {
// Factor that turns an incoming scale into the game's scaled units, and the
// fractional part at or above which the scaled value is rounded up.
extern float real_42c80000;
extern float real_3f000000;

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
    afScale *= real_42c80000;

    int iScaled = (int)afScale;
    int iRound = afScale - (float)iScaled >= real_3f000000 ? 1 : 0;

    ScaleField scaled;
    scaled.uValue = (unsigned short)(iRound + (unsigned short)iScaled);

    return scaled.uValue;
}
}   // namespace ns_TESObjectREFR_ConvertScale

// @f4 0x14042a6a0
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_CopyFrom {
void BSStringT_char_256_FixedLengthMemoryManagementPol_CopyFrom(void* self, uint64_t auiDestOffset, const char* apSrcStart, uint64_t auiElemCount)
{
    uint64_t count = auiElemCount;
    uint64_t available = *(uint16_t*)((uint8_t*)self + 0x10a) - auiDestOffset;
    if (available < count)
        count = available;
    char* pString = *(char**)((uint8_t*)self + 0x100);
    char* dest = pString + auiDestOffset;
    if (apSrcStart + auiElemCount > dest && pString + count > apSrcStart)
        memmove_s(dest, count, apSrcStart, auiElemCount);
    else
        memcpy_s(dest, count, apSrcStart, auiElemCount);
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_CopyFrom

// @f4 0x14042a6f0
namespace ns_TESObjectREFRFactory_Create {
struct MemoryManager;
struct ObjectReference;
struct ReferenceHandle {
    uint32_t value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool);
ObjectReference* TESObjectREFR_ctor(void*);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ReferenceHandle*, ObjectReference*);

struct ObjectReferenceFactory {
    ObjectReference* TESObjectREFRFactory_Create();
};

ObjectReference* ObjectReferenceFactory::TESObjectREFRFactory_Create()
{
    const size_t referenceSize = 0x110;
    const size_t referenceAlignment = 16;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, referenceSize, referenceAlignment, true);
    ObjectReference* reference = storage ? TESObjectREFR_ctor(storage) : 0;
    ReferenceHandle handle;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, reference);
    return reference;
}
}   // namespace ns_TESObjectREFRFactory_Create

// @f4 0x14042a760
namespace ns_NiControllerManager_DeactivateAll {
struct Cls {
    uint8_t unk00[0x60];
    void** items;
    uint8_t unk68[0x4];
    uint32_t count;
};

extern "C" void NiControllerManager_DeactivateAll(Cls* self, float value)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* obj = self->items[i];
            void** vtable = *reinterpret_cast<void***>(obj);
            typedef void (*Fn)(void*, float, uint32_t);
            Fn fn = reinterpret_cast<Fn>(vtable[0x140 / 8]);
            fn(obj, value, 0);
            ++i;
        } while (i < self->count);
    }
}
}   // namespace ns_NiControllerManager_DeactivateAll

// @f4 0x14042a7b0
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_512_Deallocate

// @f4 0x14042a7c0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR

// @f4 0x14042a800
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_2

// @f4 0x14042a850
namespace ns_DFALL_Deallocate_TESObjectREFR {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_Deallocate_TESObjectREFR(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_DFALL_Deallocate_TESObjectREFR

// @f4 0x14042a8a0
namespace ns_NiTMap_DeleteItem_TESObjectREFR {
extern "C" void MemoryManager_UpdateInitState(void* self, void* lock);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void NiTMap_DeleteItem_TESObjectREFR(void* self, void* ptr)
{
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ptr) + 0xC) = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, 0);
}
}   // namespace ns_NiTMap_DeleteItem_TESObjectREFR

// @f4 0x14042a920
namespace ns_BSTScatterTableKernel_DestructEntry_TESObjectREFR {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct SharedStorage
{
    long references;
};

struct SharedView
{
    void* vtable;
    SharedStorage* storage;
    void* data;

    void BSTScatterTableKernel_DestructEntry_TESObjectREFR();
};

void SharedView::BSTScatterTableKernel_DestructEntry_TESObjectREFR()
{
    SharedStorage* previous = storage;
    data = 0;
    if (previous && _InterlockedDecrement(&previous->references) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
    }
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_TESObjectREFR

// @f4 0x14042a9b0
namespace ns_BSTArray_DestructItems_TESObjectREFR {
void BSTArray_DestructItems_TESObjectREFR()
{
}
}   // namespace ns_BSTArray_DestructItems_TESObjectREFR

// @f4 0x14042a9c0
namespace ns_BSTArray_DestructItems_TESObjectREFR_2 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESObjectREFR_2()
{
}
}   // namespace ns_BSTArray_DestructItems_TESObjectREFR_2

// @f4 0x14042a9d0
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NiAVObject_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_DestructItems

// @f4 0x14042a9e0
namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_DestructItems()
{
}
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_DestructItems

// @f4 0x14042a9f0
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESBoundObject_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_DestructItems

// @f4 0x14042aa00
namespace ns_BSTArray_DestructItems_TESObjectREFR_3 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESObjectREFR_3()
{
}
}   // namespace ns_BSTArray_DestructItems_TESObjectREFR_3

// @f4 0x14042aa10
namespace ns_BSTArray_DestructItems_TESObjectREFR_4 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESObjectREFR_4()
{
}
}   // namespace ns_BSTArray_DestructItems_TESObjectREFR_4

// @f4 0x14042aa20
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_DestructItems

// @f4 0x14042aa30
namespace ns_BSTArray_DestructItems_TESObjectREFR_5 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESObjectREFR_5()
{
}
}   // namespace ns_BSTArray_DestructItems_TESObjectREFR_5

// @f4 0x14042aa40
namespace ns_BSTArray_DestructItems_TESObjectREFR_6 {
class MemoryManager;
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
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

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
    BipedPtr* next = static_cast<BipedPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BipedPtr();
}
}   // namespace ns_BSTArray_DestructItems_TESObjectREFR_6

// @f4 0x14042aac0
namespace ns_TESObjectREFR_DoMoveToHigh {
// Does nothing (an empty override or callback).
void TESObjectREFR_DoMoveToHigh()
{
}
}   // namespace ns_TESObjectREFR_DoMoveToHigh

// @f4 0x14042aad0
namespace ns_BSTScatterTableBase_EndImpl_TESObjectREFR {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_TESObjectREFR(TargetObject* this_ptr, void** out_ptr_pair) {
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
}   // namespace ns_BSTScatterTableBase_EndImpl_TESObjectREFR

// @f4 0x14042ab00
namespace ns_GetBestArmorFunctor_EvaluateObject {
extern uint64_t BGSInventoryItem_IsEquipped_BIPED_OBJECT(uint64_t, uint64_t);
extern uint64_t BGSInventoryItem_IsAnyStackFlagged(uint64_t, uint64_t);
extern void BGSObjectInstance_operator_assign(uint64_t, uint64_t);
extern uint64_t InventoryScoringFunctor_EvaluateObject(uint64_t, uint64_t, uint64_t);

uint64_t GetBestArmorFunctor_EvaluateObject(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  char value1;
  uint64_t value2;

  if (*(char *)(argument1 + 0x2c) != '\0') {
    value1 = (char)(BGSInventoryItem_IsAnyStackFlagged((uint64_t)(argument2), (uint64_t)(3)));
    if (value1 != '\0') {
      value1 = (char)(BGSInventoryItem_IsEquipped_BIPED_OBJECT((uint64_t)(argument2), (uint64_t)(*(uint32_t *)(argument1 + 0x28))));
      if (value1 != '\0') {
        BGSObjectInstance_operator_assign((uint64_t)(argument1 + 0x10), (uint64_t)(argument3));
        return 0;
      }
    }
  }
  value2 = InventoryScoringFunctor_EvaluateObject((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  return value2;
}
}   // namespace ns_GetBestArmorFunctor_EvaluateObject

// @f4 0x14042ab80
namespace ns_GetBestWeaponFunctor_EvaluateObject {
extern uint64_t BGSInventoryItem_IsEquipped_BIPED_OBJECT(uint64_t, uint64_t);
extern uint64_t BGSInventoryItem_IsAnyStackFlagged(uint64_t, uint64_t);
extern void BGSObjectInstance_operator_assign(uint64_t, uint64_t);
extern uint64_t InventoryScoringFunctor_EvaluateObject(uint64_t, uint64_t, uint64_t);

uint64_t GetBestWeaponFunctor_EvaluateObject(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  char value1;
  uint64_t value2;

  if (*(int *)(argument1 + 0x30) != -1) {
    value1 = (char)(BGSInventoryItem_IsAnyStackFlagged((uint64_t)(argument2), (uint64_t)(3)));
    if (value1 != '\0') {
      value1 = (char)(BGSInventoryItem_IsEquipped_BIPED_OBJECT((uint64_t)(argument2), (uint64_t)(*(uint32_t *)(argument1 + 0x30))));
      if (value1 != '\0') {
        BGSObjectInstance_operator_assign((uint64_t)(argument1 + 0x10), (uint64_t)(argument3));
        return 0;
      }
    }
  }
  value2 = InventoryScoringFunctor_EvaluateObject((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  return value2;
}
}   // namespace ns_GetBestWeaponFunctor_EvaluateObject

// @f4 0x14042ac00
namespace ns_InventoryScoringFunctor_EvaluateObject {
class RangeTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual float GetDistance(void* other, void* origin);
};

struct RangeCandidate {
    RangeTarget* target;
    void* other;
};

struct CandidateHandle {
    uint64_t unk00;
    uint64_t unk08;
};

void BGSObjectInstance_operator_assign(CandidateHandle* handle, const RangeCandidate* candidate);
uint32_t BGSInventoryItem_SumStackCounts(void* source);

// Keeps the farthest candidate that passes the filter.
class FarthestFinder {
public:
    virtual void Unk00();
    virtual bool Accept(const RangeCandidate* candidate);

    uint32_t InventoryScoringFunctor_EvaluateObject(void* source, const RangeCandidate* candidate);

    void* origin;
    CandidateHandle best;
    uint32_t bestId;
    float bestDistance;
};

uint32_t FarthestFinder::InventoryScoringFunctor_EvaluateObject(void* source, const RangeCandidate* candidate) {
    if (Accept(candidate)) {
        float distance = candidate->target->GetDistance(candidate->other, origin);
        if (distance > bestDistance) {
            BGSObjectInstance_operator_assign(&best, candidate);
            bestDistance = distance;
            bestId = BGSInventoryItem_SumStackCounts(source);
        }
    }
    return 1;
}
}   // namespace ns_InventoryScoringFunctor_EvaluateObject

// @f4 0x14042acf0
namespace ns_CollectUsedUniqueIDsVisitor_FindUnusedID {
struct Entry
{
    uint16_t key;                     // 0x00
    char pad02[6];
    Entry* next;            // 0x08: null when the slot is empty
};

struct Owner
{
    char pad00[0xc];
    uint32_t capacity;                // 0x0c: power of two
    char pad10[8];
    Entry* sentinel;        // 0x18
    char pad20[8];
    Entry* entries;         // 0x28

    uint16_t CollectUsedUniqueIDsVisitor_FindUnusedID();
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

static inline Entry* Find(Owner* table, Entry* entries, uint32_t hash, uint16_t key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

uint16_t Owner::CollectUsedUniqueIDsVisitor_FindUnusedID()
{
    uint16_t result = 0;
    uint16_t id = result;
    do
    {
        if (id >= 0xffff)
            break;
        ++id;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
        if (!Find(this, entries, hash, id))
            result = id;
    } while (result == 0);
    return result;
}
}   // namespace ns_CollectUsedUniqueIDsVisitor_FindUnusedID

// @f4 0x14042ad90
namespace ns_TESObjectREFR_Get3D_bool {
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
    virtual void vf140();
};


void TESObjectREFR_Get3D_bool(Object* apArg1)
{
    apArg1->vf140();
}
}   // namespace ns_TESObjectREFR_Get3D_bool

// @f4 0x14042ada0
namespace ns_ActorValueOwner_GetActorValue {
class ActorValueOwner;
class ActorValueInfo;

// src: RTTI and CommonLibF4, ActorValueOwner::GetActorValue, slot 1.
extern "C" float ActorValueOwner_GetActorValue(const ActorValueOwner*, const ActorValueInfo&)
{
    return 0.0f;
}
}   // namespace ns_ActorValueOwner_GetActorValue

// @f4 0x14042adb0
namespace ns_BSTHashMapBase_GetAt_u_short_bool {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_u_short_bool(void*);

void BSTHashMapBase_GetAt_u_short_bool(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_u_short_bool(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_short_bool

// @f4 0x14042adc0
namespace ns_BSTHashMapBase_GetAt_TESTopic_BGSScene {
struct BSTHashMapBase_GetAt_TESTopic_BGSScene_Entry {
    uint64_t key;
    uint64_t value;
    BSTHashMapBase_GetAt_TESTopic_BGSScene_Entry* next;
};

struct BSTHashMapBase_GetAt_TESTopic_BGSScene_Table {
    uint8_t base[0xc];
    uint32_t capacity;
    uint8_t reserved[8];
    BSTHashMapBase_GetAt_TESTopic_BGSScene_Entry* sentinel;
    uint8_t pad[8];
    BSTHashMapBase_GetAt_TESTopic_BGSScene_Entry* entries;
};

// Looks up the key (hashed by its pointer bits) and copies the found value to the output; false when absent.
bool BSTHashMapBase_GetAt_TESTopic_BGSScene(BSTHashMapBase_GetAt_TESTopic_BGSScene_Table* table, const uint64_t* key, uint64_t* value)
{
    BSTHashMapBase_GetAt_TESTopic_BGSScene_Entry* result = 0;
    if (table->entries) {
        uint64_t search = *key;
        BSTHashMapBase_GetAt_TESTopic_BGSScene_Entry* entry = &table->entries[(uint32_t)(search >> 3) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == search) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}
}   // namespace ns_BSTHashMapBase_GetAt_TESTopic_BGSScene

// @f4 0x14042ae20
namespace ns_BSTScatterTableKernel_GetAt_TESObjectREFR_3 {
// A hash node.  src: reasoned name
struct Node {
    uint16_t m_uField0;    // +0x00
    uint8_t m_pad002[6];
    Node* m_pField8;       // +0x08
};

// The hash table.  src: reasoned name
struct Self {
    uint32_t m_uField0;    // +0x00
    uint32_t m_uField4;    // +0x04
    uint8_t m_pad008[8];
    Node* m_pField10;      // +0x10
};

// Looks the key up in the bucket chain.  src: reasoned name
Node* BSTScatterTableKernel_GetAt_TESObjectREFR_3(Self* self, Node* buckets, uint32_t hash, uint16_t* key)
{
    Node* found = 0;

    if (buckets)
    {
        Node* node = (Node*)((char*)buckets + (uint64_t)((self->m_uField4 - 1) & hash) * 0x10);
        if (node)
        {
            if (node->m_pField8)
            {
                uint16_t k = *key;

                do
                {
                    if (node->m_uField0 == k)
                    {
                        found = node;
                        break;
                    }

                    node = node->m_pField8;
                } while (node && node != self->m_pField10);
            }
        }
    }

    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectREFR_3

// @f4 0x14042ae70
namespace ns_BSTScatterTableKernel_GetAt_TESObjectREFR_4 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESObjectREFR_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESObjectREFR_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectREFR_4

// @f4 0x14042aed0
namespace ns_BSTScatterTableKernel_GetAt_TESObjectREFR_5 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESObjectREFR_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESObjectREFR_5(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectREFR_5

// @f4 0x14042af40
namespace ns_BSTScatterTableBase_GetAtImpl_u_short_bool {
// CRC32-style hash used by the engine's keyed lookups.  src: modding community
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t value, uint32_t seed);

struct LookupKey {
    uint16_t id;
};

struct MapNode {
    uint16_t key;    // +0
    uint8_t  value;  // +2
    uint8_t  pad[5]; // +3
    MapNode* next;   // +8
};

struct KeyedMap {
    uint8_t  pad0[4];    // +0
    uint32_t count;      // +4
    uint8_t  pad8[8];    // +8
    MapNode* end;        // +0x10
    uint8_t  pad18[8];   // +0x18
    MapNode* buckets;    // +0x20
};

// Looks up key->id in the hash table and, on a hit, copies the node's byte.
bool BSTScatterTableBase_GetAtImpl_u_short_bool(KeyedMap* self, const LookupKey* key, uint8_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key->id, 0);

    MapNode* found = nullptr;
    MapNode* buckets = self->buckets;
    if (buckets) {
        uint32_t index = hash & (self->count - 1);
        MapNode* node = buckets + index;
        if (node && node->next) {
            do {
                if (node->key == key->id) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != self->end);
        }
    }

    bool hit = (found != nullptr);
    if (hit) {
        *out = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_short_bool

// @f4 0x14042b030
namespace ns_ActorValueOwner_GetBaseActorValue {
// Returns a zero distance.
float ActorValueOwner_GetBaseActorValue()
{
    return 0.0f;
}
}   // namespace ns_ActorValueOwner_GetBaseActorValue

// @f4 0x14042b040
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

const BSTSmartPointer<BipedAnim>& TESObjectREFR::GetBiped(bool firstPerson) const
{
    // The base reference uses the same biped for either perspective.
    const size_t getBipedSlot = 0xA2;
    return virtualMethods[getBipedSlot](this);
}
}   // namespace ns_TESObjectREFR_GetBiped_bool

// @f4 0x14042b050
namespace ns_BGSSaveGameBuffer_GetBufferPosition {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[20];
    int value;
};

// Reads the value through argument 1.
int BGSSaveGameBuffer_GetBufferPosition(Owner* p) { return p->value; }
}   // namespace ns_BGSSaveGameBuffer_GetBufferPosition

// @f4 0x14042b080
namespace ns_ExtraDismemberedLimbs_GetCauseofDeath {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[64];
    int value;
};

// Reads the value through argument 1.
int ExtraDismemberedLimbs_GetCauseofDeath(Owner* p) { return p->value; }
}   // namespace ns_ExtraDismemberedLimbs_GetCauseofDeath

// @f4 0x14042b090
namespace ns_NiControllerManager_GetCumulativeAnimations {
// movzx eax, byte ptr [rcx + 0xa8]. // src: reasoned name

unsigned char NiControllerManager_GetCumulativeAnimations(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xa8);
}
}   // namespace ns_NiControllerManager_GetCumulativeAnimations

// @f4 0x14042b0a0
namespace ns_TESObjectREFR_GetCurrent3D {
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
    virtual void vf140();
};


void TESObjectREFR_GetCurrent3D(Object* apArg1)
{
    apArg1->vf140();
}
}   // namespace ns_TESObjectREFR_GetCurrent3D

// @f4 0x14042b0b0
namespace ns_PlayerCharacter_GetCurrentAmmo {
extern int BGSEquipIndex_DEFAULT;
void Actor_GetCurrentAmmo(void*, int);

void PlayerCharacter_GetCurrentAmmo(void* apArg1)
{
    Actor_GetCurrentAmmo(apArg1, BGSEquipIndex_DEFAULT);
}
}   // namespace ns_PlayerCharacter_GetCurrentAmmo

// @f4 0x14042b0c0
namespace ns_PlayerCharacter_GetCurrentCommandTarget {
struct Obj {
    char m_pad_0x0[0xd28];
    void* m_value;
};

void* PlayerCharacter_GetCurrentCommandTarget(Obj* self) { return self->m_value; }
}   // namespace ns_PlayerCharacter_GetCurrentCommandTarget

// @f4 0x14042b0d0
namespace ns_AIProcess_GetCurrentPackage {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* AIProcess_GetCurrentPackage(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_AIProcess_GetCurrentPackage

// @f4 0x14042b0e0
namespace ns_PlayerCharacter_GetCurrentWeapon {
extern int BGSEquipIndex_DEFAULT;
void Actor_GetCurrentWeapon(void*, void*, int);

void* PlayerCharacter_GetCurrentWeapon(void* apArg1, void* apArg2)
{
    Actor_GetCurrentWeapon(apArg1, apArg2, BGSEquipIndex_DEFAULT);
    return apArg2;
}
}   // namespace ns_PlayerCharacter_GetCurrentWeapon

// @f4 0x14042b200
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
int* TESRace_GetEquipIndex(SearchOwner* self, int* out, void* value)
{
    int found = -1;

    for (unsigned int i = 0; i < self->base.size && found == -1; ++i)
    {
        SearchEntry* entries = static_cast<SearchEntry*>(self->alloc.data);
        if (entries[i].item == value)
            found = static_cast<int>(i);
    }

    *out = found;
    return out;
}
}   // namespace ns_TESRace_GetEquipIndex

// @f4 0x14042b270
namespace ns_TESObjectREFR_GetFaceNode {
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
};


void TESObjectREFR_GetFaceNode(Object* apArg1)
{
    apArg1->vf129();
}
}   // namespace ns_TESObjectREFR_GetFaceNode

// @f4 0x14042b280
namespace ns_TESObjectREFR_GetFaceNodeSkinned {
class TESObjectREFR;

int TESObjectREFR_GetFaceNodeSkinned(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_GetFaceNodeSkinned

// @f4 0x14042b290
namespace ns_BSAudioManager_GetFlag {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAt20CHasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[131] & mask) != 0;
}
}   // namespace ns_BSAudioManager_GetFlag

// @f4 0x14042b2a0
namespace ns_TESObjectREFRFactory_GetFormID {
enum class ENUM_FORM_ID : int32_t { kREFR = 0x40 };
namespace {
class TESObjectREFRFactory;
}

// src: RTTI and the modding community form factory interface.
ENUM_FORM_ID GetFormID(const TESObjectREFRFactory*)
{
    return ENUM_FORM_ID::kREFR;
}
}   // namespace ns_TESObjectREFRFactory_GetFormID

// @f4 0x14042b2b0
namespace ns_TESObjectREFRFactory_GetFormName {
// The display name of the reference factory's product.
const char* TESObjectREFRFactory_GetFormName()
{
    return "Reference";
}
}   // namespace ns_TESObjectREFRFactory_GetFormName

// @f4 0x14042b2c0
namespace ns_MultiBoundMarkerData_GetHalfExtents {
// Returns the object itself.
void* MultiBoundMarkerData_GetHalfExtents(void* self) { return self; }
}   // namespace ns_MultiBoundMarkerData_GetHalfExtents

// @f4 0x14042b2d0
namespace ns_DialogueResponse_GetInterruptPercent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

unsigned int DialogueResponse_GetInterruptPercent(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_DialogueResponse_GetInterruptPercent

// @f4 0x14042b2e0
namespace ns_BGSInventoryList_GetItemAt {
struct TargetStruct
{
    uint8_t unk00[0x58];
    uintptr_t arrayBase;
    uint8_t unk58[0x8];
    uint32_t size;
};

extern "C" uintptr_t BGSInventoryList_GetItemAt(TargetStruct* self, uint32_t index)
{
    if (index < self->size)
    {
        return self->arrayBase + ((uintptr_t)index << 4);
    }

    return 0;
}
}   // namespace ns_BGSInventoryList_GetItemAt

// @f4 0x14042b300
namespace ns_ExtraDismemberedLimbs_GetLastHitLimb {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[68];
    int value;
};

// Reads the value through argument 1.
int ExtraDismemberedLimbs_GetLastHitLimb(Owner* p) { return p->value; }
}   // namespace ns_ExtraDismemberedLimbs_GetLastHitLimb

// @f4 0x14042b310
namespace ns_NiControllerSequence_GetLastTime {
// Object whose stored float this getter returns; fields named at their offsets.
struct Unk42B310 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float unk48;
    float unk4c;
    float unk50;
};

static_assert(offsetof(Unk42B310, unk50) == 0x50, "field offset");

// Returns the float stored at offset 0x50.
float NiControllerSequence_GetLastTime(const Unk42B310* obj)
{
    return obj->unk50;
}
}   // namespace ns_NiControllerSequence_GetLastTime

// @f4 0x14042b320
namespace ns_NiControllerSequence_GetLastWeightedTime {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    unsigned char pad50;
    unsigned char pad51;
    unsigned char pad52;
    unsigned char pad53;
    float unk54;
};

float NiControllerSequence_GetLastWeightedTime(C* self)
{
    return self->unk54;
}
}   // namespace ns_NiControllerSequence_GetLastWeightedTime

// @f4 0x14042b330
namespace ns_NiControllerSequence_GetLength {
struct Object;

struct Object
{
	char pad00[0x44];
	float f44;
	float f48;
	float f4c;
};

float NiControllerSequence_GetLength(Object* apThis)
{

	return (apThis->f4c - apThis->f48) / apThis->f44;
}
}   // namespace ns_NiControllerSequence_GetLength

// @f4 0x14042b340
namespace ns_BGSMovableStatic_GetLoopingSound {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* BGSMovableStatic_GetLoopingSound(Object* obj)
{
    return obj->field;
}
}   // namespace ns_BGSMovableStatic_GetLoopingSound

// @f4 0x14042b350
namespace ns_TESObjectACTI_GetLoopingSound {
struct Obj {
    char m_pad_0x0[0x128];
    void* m_value;
};

void* TESObjectACTI_GetLoopingSound(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectACTI_GetLoopingSound

// @f4 0x14042b360
namespace ns_NiTimeController_GetManagerControlledBit {
// An object with packed flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint16_t bits;

    uint32_t NiTimeController_GetManagerControlledBit() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::NiTimeController_GetManagerControlledBit() const
{
    return (bits >> 5) & 1;
}
}   // namespace ns_NiTimeController_GetManagerControlledBit

// @f4 0x14042b370
namespace ns_ActorValueOwner_GetModifier {
// Always returns zero.
float ActorValueOwner_GetModifier()
{
    return 0.0f;
}
}   // namespace ns_ActorValueOwner_GetModifier

// @f4 0x14042b380
namespace ns_TESForm_GetMustBeVisibleDistant {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetMustBeVisibleDistant(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 15);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetMustBeVisibleDistant

// @f4 0x14042b390
namespace ns_TESObjectREFR_GetMustUpdate {
// TESObjectREFR_GetMustUpdate: calls virtual function 37 of the object held at +0xE0.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();  // 128
};

struct Object {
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
    Inner* inner;  // E0

    void TESObjectREFR_GetMustUpdate();
};

void Object::TESObjectREFR_GetMustUpdate()
{
    inner->Unk25();
}
}   // namespace ns_TESObjectREFR_GetMustUpdate

// @f4 0x14042b3b0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR

// @f4 0x14042b400
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR_2 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_2(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectREFR_2(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR_2

// @f4 0x14042b4d0
namespace ns_ActorValueOwner_GetPermanentActorValue {
class ActorValueOwner;
class ActorValueInfo;

// src: RTTI and CommonLibF4, ActorValueOwner::GetPermanentActorValue, slot 2.
extern "C" float ActorValueOwner_GetPermanentActorValue(const ActorValueOwner*, const ActorValueInfo&)
{
    return 0.0f;
}
}   // namespace ns_ActorValueOwner_GetPermanentActorValue

// @f4 0x14042b4e0
namespace ns_TESForm_GetPersistentFlag {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t TESForm_GetPersistentFlag(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace ns_TESForm_GetPersistentFlag

// @f4 0x14042b4f0
namespace ns_GetPtr_TESObjectREFR {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t GetPtr_TESObjectREFR(Owner* p) { return p->value; }
}   // namespace ns_GetPtr_TESObjectREFR

// @f4 0x14042b500
namespace ns_DialogueItem_GetQuest {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* DialogueItem_GetQuest(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_DialogueItem_GetQuest

// @f4 0x14042b510
namespace ns_TESObjectREFR_GetRefOriginalPersistent {
struct Flags
{
	char pad00[0x18];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
};

bool TESObjectREFR_GetRefOriginalPersistent(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_TESObjectREFR_GetRefOriginalPersistent

// @f4 0x14042b520
namespace ns_TESObjectREFR_GetRefPermanentlyDeleted {
// Only the field this accessor reads is declared: the object's flag word sits at +0x18.
struct FlagOwner
{
    unsigned char reserved[0x18];
    unsigned short flags;
};

// Bit 7 of the flag word, widened to 0 or 1.
unsigned char TESObjectREFR_GetRefPermanentlyDeleted(const FlagOwner* owner)
{
    return ((owner->flags >> 7) & 1) != 0;
}
}   // namespace ns_TESObjectREFR_GetRefPermanentlyDeleted

// @f4 0x14042b530
namespace ns_TESObjectREFR_GetRefSearchForLights {
struct TESObjectREFR_GetRefSearchForLights_Data
{
    uint8_t  unk00[0x20];
    uint16_t unkLow : 14; // 0x20
    uint16_t bit14 : 1;
    uint16_t unkHigh : 1;
    bool IsBit14() const { return bit14 ? true : false; }
};

// Reasoned: bit 14 of the data at 0xf0 (false without data).
struct TESObjectREFR_GetRefSearchForLights_Owner
{
    bool TESObjectREFR_GetRefSearchForLights() const;

    uint8_t             unk00[0xf0];
    TESObjectREFR_GetRefSearchForLights_Data* data; // 0xf0
};

bool TESObjectREFR_GetRefSearchForLights_Owner::TESObjectREFR_GetRefSearchForLights() const
{
    if (data)
        return data->IsBit14();
    return false;
}
}   // namespace ns_TESObjectREFR_GetRefSearchForLights

// @f4 0x14042b550
namespace ns_TESForm_GetResetDestruct {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetResetDestruct(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetResetDestruct

// @f4 0x14042b560
namespace ns_TESActorBaseData_GetRespawn {
struct Record
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char TESActorBaseData_GetRespawn(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 3);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESActorBaseData_GetRespawn

// @f4 0x14042b570
namespace ns_TESObjectCONT_GetRespawn {
// Reasoned: bit 1 of the signed flag byte at 0x149.
struct TESObjectCONT_GetRespawn_Object
{
    bool TESObjectCONT_GetRespawn() const;

    uint8_t unk000[0x149];
    char    flags; // 0x149
};

bool TESObjectCONT_GetRespawn_Object::TESObjectCONT_GetRespawn() const
{
    return (((uint32_t)flags >> 1) & 1) ? true : false;
}
}   // namespace ns_TESObjectCONT_GetRespawn

// @f4 0x14042b580
namespace ns_BGSLoadFormData_GetRevertOnly {
struct Flags
{
	char pad00[0x20];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool BGSLoadFormData_GetRevertOnly(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_BGSLoadFormData_GetRevertOnly

// @f4 0x14042b590
namespace ns_BGSSaveLoadGame_GetSaveGameSaving {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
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
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned int flags;
};
unsigned char BGSSaveLoadGame_GetSaveGameSaving(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSSaveLoadGame_GetSaveGameSaving

// @f4 0x14042b5a0
namespace ns_TESTopic_GetSceneforTopic {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0

struct HashEntry
{
    unsigned long long key;
    unsigned long long value;
    HashEntry* next;
};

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

// @f4 0x14042b600
namespace ns_InitWornFunctor_GetShouldAttemptVisitFavorite {
struct Entry
{
    void* unknown000;
    uint8_t unknown008[0x50];
};

struct List
{
    uint8_t unknown000[0x10];
    Entry unknown010[1];
};

struct Table
{
    List* unknown000;
};

struct Holder
{
    uint8_t unknown000[8];
    Table* unknown008;
};

struct Object
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0x2b4];
    int8_t index;
};

extern int32_t weaponToBipedObject[1];

bool InitWornFunctor_GetShouldAttemptVisitFavorite(Holder* holder, Object* object)
{
    if (object->unknown01a == 0x2b)
    {
        Table* table = holder->unknown008;
        List* list = table->unknown000;
        if (list != NULL)
        {
            int8_t index = object->index;
            Entry* entry = &list->unknown010[weaponToBipedObject[index]];
            if ((entry != NULL && entry->unknown000 != NULL) || index == 8)
                return false;
        }
    }
    return true;
}
}   // namespace ns_InitWornFunctor_GetShouldAttemptVisitFavorite

// @f4 0x14042b650
namespace ns_NiTSet_GetSize_TESObjectREFR {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[12];
    int value;
};

// Reads the value through argument 1.
int NiTSet_GetSize_TESObjectREFR(Owner* p) { return p->value; }
}   // namespace ns_NiTSet_GetSize_TESObjectREFR

// @f4 0x14042b660
namespace ns_BGSAddonNode_GetSound {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* BGSAddonNode_GetSound(Obj* self) { return self->m_value; }
}   // namespace ns_BGSAddonNode_GetSound

// @f4 0x14042b670
namespace ns_TESObjectLIGH_GetSound {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* TESObjectLIGH_GetSound(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectLIGH_GetSound

// @f4 0x14042b680
namespace ns_ActorPackage_GetTESPackage {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ActorPackage_GetTESPackage(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ActorPackage_GetTESPackage

// @f4 0x14042b690
namespace ns_BGSDestructibleObjectForm_GetTargetableInVATS {
struct TargetStruct
{
    uint8_t unk00[0x8];
    void* unk08;
};

struct SubStruct
{
    uint8_t unk00[0x5];
    uint8_t flag;
};

extern "C" uint8_t BGSDestructibleObjectForm_GetTargetableInVATS(TargetStruct* self)
{
    if (self->unk08 != nullptr)
    {
        if ((static_cast<SubStruct*>(self->unk08)->flag & 1) > 0)
        {
            return 1;
        }
    }

    return 0;
}
}   // namespace ns_BGSDestructibleObjectForm_GetTargetableInVATS

// @f4 0x14042b6b0
namespace ns_TESObjectREFR_GetTemplateActorBase {
class TESObjectREFR;
class TESActorBase;

// src: RTTI and CommonLibF4, TESObjectREFR::GetTemplateActorBase, slot 0x7F.
extern "C" TESActorBase* TESObjectREFR_GetTemplateActorBase(TESObjectREFR*)
{
    return nullptr;
}
}   // namespace ns_TESObjectREFR_GetTemplateActorBase

// @f4 0x14042b6c0
namespace ns_DialogueResponse_GetText {
// Returns the object itself.
void* DialogueResponse_GetText(void* self) { return self; }
}   // namespace ns_DialogueResponse_GetText

// @f4 0x14042b6d0
namespace ns_TESObjectCELL_GetUnloading {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool ByteAt44EqualsWith1(const uint8_t* fields) {
    return fields[68] == 0x1;
}
}   // namespace ns_TESObjectCELL_GetUnloading

// @f4 0x14042b6e0
namespace ns_MapMarkerData_GetUseLocName {
struct Object
{
    uint32_t MapMarkerData_GetUseLocName() const;

    uint8_t unk00[0x10];
    uint8_t unkBits : 3; // 0x10
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object::MapMarkerData_GetUseLocName() const
{
    return flag;
}
}   // namespace ns_MapMarkerData_GetUseLocName

// @f4 0x14042b6f0
namespace ns_TESForm_GetVATSTargetOverride {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetVATSTargetOverride(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 26);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetVATSTargetOverride

// @f4 0x14042b700
namespace ns_BGSSaveFormBuffer_GetVersion {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

unsigned int BGSSaveFormBuffer_GetVersion(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BGSSaveFormBuffer_GetVersion

// @f4 0x14042b710
namespace ns_DialogueResponse_GetVoice {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* DialogueResponse_GetVoice(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_DialogueResponse_GetVoice

// @f4 0x14042b720
namespace ns_DialogueResponse_GetVoiceSound {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* DialogueResponse_GetVoiceSound(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_DialogueResponse_GetVoiceSound

// @f4 0x14042b730
namespace ns_BGSZoneTargetListener_GetZoneEntry {
struct BGSZoneTargetListener;
struct Object2;
struct Object3;

struct BGSZoneTargetListener
{
    uint8_t pad0[0x8];
    void* pZones;
};

struct Object2
{
    int m0;
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x4];
    int m1c;
};

void* BGSZoneTargetListener_GetZoneEntry(BGSZoneTargetListener* apThis, Object2* ahZone)
{
    if (apThis->pZones != 0)
    {
        int value = ahZone->m0;
        Object3* cur = (Object3*)apThis->pZones;
        while (cur != 0 && cur->m1c != value)
        {
            cur = (Object3*)cur->m10;
        }
        return cur;
    }
    return 0;
}
}   // namespace ns_BGSZoneTargetListener_GetZoneEntry

// @f4 0x14042b760
namespace ns_ZoneEntry_GetZoneEntry_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
struct TargetHandle
{
    uint32_t handle;
};

struct TargetEntry
{
    uint64_t unk00, unk08;
    TargetEntry* next;
    uint32_t unk18;
    uint32_t handle;
};

TargetEntry* ZoneEntry_GetZoneEntry_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(TargetEntry* entry, TargetHandle* ahTarget)
{
    TargetHandle target = *ahTarget;
    TargetEntry* result = entry;
    while (result != 0 && result->handle != target.handle)
        result = result->next;
    return result;
}
}   // namespace ns_ZoneEntry_GetZoneEntry_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x14042b780
namespace ns_BGSTextureSet_HasDecalData {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

bool BGSTextureSet_HasDecalData(Obj* self) { return self->m_value != 0; }
}   // namespace ns_BGSTextureSet_HasDecalData

// @f4 0x14042b790
namespace ns_BSTScatterTableDefaultHashPolicy_unsigned_short_Hash {
uint64_t BSCRC32_GenerateCRC_u_int_u_int_u_int(uint64_t, uint32_t, uint32_t);

uint32_t BSTScatterTableDefaultHashPolicy_unsigned_short_Hash(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2);
    BSCRC32_GenerateCRC_u_int_u_int_u_int(reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(value1), 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_unsigned_short_Hash

// @f4 0x14042b880
namespace ns_BSTArray_InitialReserve_TESObjectREFR {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_TESObjectREFR(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_TESObjectREFR(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_TESObjectREFR

// @f4 0x14042b8c0
namespace ns_BSTArray_InitialReserve_TESObjectREFR_2 {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_TESObjectREFR_2(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_TESObjectREFR_2

// @f4 0x14042b900
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 40);
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_InitialReserve

// @f4 0x14042b940
namespace ns_BSTArray_InitialReserve_TESObjectREFR_3 {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_TESObjectREFR_3(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace ns_BSTArray_InitialReserve_TESObjectREFR_3

// @f4 0x14042b9c0
namespace ns_TESObjectREFR_Is3rdPersonVisible {
class TESObjectREFR;

bool TESObjectREFR_Is3rdPersonVisible(const TESObjectREFR*)
{
    return true;
}
}   // namespace ns_TESObjectREFR_Is3rdPersonVisible

// @f4 0x14042b9d0
namespace ns_BSAudioManager_IsAudioRunningDisabled {
// Stand-in object: the flags word lives at offset 0x20c.
struct FlagOwner {
    char unk00[0x20c];
    uint32_t flags;
};

// Returns bit 5 of the flags word.  // src: reasoned name (flag test getter)
uint32_t BSAudioManager_IsAudioRunningDisabled(FlagOwner* self) {
    return (self->flags >> 5) & 1;
}
}   // namespace ns_BSAudioManager_IsAudioRunningDisabled

// @f4 0x14042b9e0
namespace ns_BSTextureExtra_IsCloneable {
// Always false (a trivial override).
bool BSTextureExtra_IsCloneable()
{
    return false;
}
}   // namespace ns_BSTextureExtra_IsCloneable

// @f4 0x14042b9f0
namespace ns_Actor_IsDying {
bool Actor_IsDying(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return (*reinterpret_cast<const uint32_t *>(bytes + 0x130) & 0x1e0000) ==
         0x20000;
}
}   // namespace ns_Actor_IsDying

// @f4 0x14042ba10
namespace ns_TESObjectREFR_IsExplosion_TESObjectREFR {
class TESObjectREFR;

int TESObjectREFR_IsExplosion_TESObjectREFR(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_IsExplosion_TESObjectREFR

// @f4 0x14042ba20
namespace ns_TESObjectREFR_IsExplosion_TESObjectREFR_2 {
class TESObjectREFR;

int TESObjectREFR_IsExplosion_TESObjectREFR_2(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_IsExplosion_TESObjectREFR_2

// @f4 0x14042ba30
namespace ns_NiTMapBase_IsKeysEqual_TESObjectREFR {
// src: REASONED compares fields from the two input objects.
bool CompareDwordsAt0And0E(const void*, const uint32_t* left, const uint32_t* right) {
    return left[0] == right[0];
}
}   // namespace ns_NiTMapBase_IsKeysEqual_TESObjectREFR

// @f4 0x14042bb20
namespace ns_TESObjectREFR_IsProjectile_TESObjectREFR {
class TESObjectREFR;

int TESObjectREFR_IsProjectile_TESObjectREFR(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_IsProjectile_TESObjectREFR

// @f4 0x14042bb30
namespace ns_TESObjectREFR_IsProjectile_TESObjectREFR_2 {
class TESObjectREFR;

int TESObjectREFR_IsProjectile_TESObjectREFR_2(const TESObjectREFR*)
{
    return 0;
}
}   // namespace ns_TESObjectREFR_IsProjectile_TESObjectREFR_2

// @f4 0x14042bb40
namespace ns_TESObjectREFR_IsReference_TESObjectREFR {
class TESObjectREFR;

TESObjectREFR* TESObjectREFR_IsReference_TESObjectREFR(TESObjectREFR* self)
{
    return self;
}
}   // namespace ns_TESObjectREFR_IsReference_TESObjectREFR

// @f4 0x14042bb50
namespace ns_TESObjectREFR_IsReference_TESObjectREFR_2 {
class TESObjectREFR;

TESObjectREFR* TESObjectREFR_IsReference_TESObjectREFR_2(TESObjectREFR* self)
{
    return self;
}
}   // namespace ns_TESObjectREFR_IsReference_TESObjectREFR_2

// @f4 0x14042bb60
namespace ns_BSTextureExtra_IsStreamable {
// Always false (a trivial override).
bool BSTextureExtra_IsStreamable()
{
    return false;
}
}   // namespace ns_BSTextureExtra_IsStreamable

// @f4 0x14042bb70
namespace ns_BGSObjectInstance_IsValid {
bool BGSObjectInstance_IsValid(void *const *block)
{
    return block[0] != 0;
}
}   // namespace ns_BGSObjectInstance_IsValid

// @f4 0x14042bb80
namespace ns_GetBestAmmoFunctor_ItemQualifies {
struct TargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool GetBestAmmoFunctor_ItemQualifies(void* unused, TargetStruct** ptr_to_ptr)
{
    TargetStruct* target = (TargetStruct*)*ptr_to_ptr;
    if (target != nullptr)
    {
        if (target->unk1a == 0x2c)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_GetBestAmmoFunctor_ItemQualifies

// @f4 0x14042bba0
namespace ns_GetBestArmorFunctor_ItemQualifies {
// src: RTTI (GetBestArmorFunctor, BGSBipedObjectForm); name from the reconstructed 1.10.984 PDB (modding community), paired by vtable slot
class BGSBipedObjectForm
{
public:
    virtual ~BGSBipedObjectForm();
    virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual bool HasSlot(uint32_t slot);
};

struct TESForm
{
    unsigned char unknown000[0x1a];
    uint8_t formType;                       // 1a
    unsigned char unknown01b[0x1c5];
    BGSBipedObjectForm bipedObject;         // 1e0
};

class GetBestArmorFunctor
{
public:
    virtual ~GetBestArmorFunctor();
    virtual bool ItemQualifies(TESForm** item);

    unsigned char unknown008[0x20];
    uint32_t slot;                          // 28
};

bool GetBestArmorFunctor::ItemQualifies(TESForm** item)
{
    TESForm* form = *item;
    if (form && form->formType == 0x1d)
    {
        if (slot == 0xFFFFFFFF || form->bipedObject.HasSlot(slot))
            return true;
    }
    return false;
}
}   // namespace ns_GetBestArmorFunctor_ItemQualifies

// @f4 0x14042bbe0
namespace ns_GetBestLightFunctor_ItemQualifies {
struct TargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool GetBestLightFunctor_ItemQualifies(void* unused, void** ptr_to_ptr)
{
    void* target = ptr_to_ptr[0];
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

// @f4 0x14042be30
namespace ns_NiTMapBase_KeyToHashIndex_TESObjectREFR {
// Reasoned: the bucket of a 32-bit key (key modulo the bucket count at 0x08).
struct NiTMapBase_KeyToHashIndex_TESObjectREFR_Table
{
    uint32_t NiTMapBase_KeyToHashIndex_TESObjectREFR(const uint32_t& key) const;

    uint64_t unk00;
    uint32_t bucketCount; // 0x08
};

uint32_t NiTMapBase_KeyToHashIndex_TESObjectREFR_Table::NiTMapBase_KeyToHashIndex_TESObjectREFR(const uint32_t& key) const
{
    return (uint32_t)((uint64_t)key % (uint64_t)bucketCount);
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_TESObjectREFR

// @f4 0x14042be40
namespace ns_BGSLoadGameBuffer_LoadData_NiQuaternion_u_int {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_NiQuaternion_u_int(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apArg2, apArg3, 4);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_NiQuaternion_u_int

// @f4 0x14042be50
namespace ns_ActorValueOwner_ModActorValue {
// Does nothing (an empty override or callback).
void ActorValueOwner_ModActorValue()
{
}
}   // namespace ns_ActorValueOwner_ModActorValue

// @f4 0x14042be60
namespace ns_ActorValueOwner_ModBaseActorValue {
// Does nothing (an empty override or callback).
void ActorValueOwner_ModBaseActorValue()
{
}
}   // namespace ns_ActorValueOwner_ModBaseActorValue

// @f4 0x14042be70
namespace ns_IAnimationGraphManagerHolder_ModifyInitialAnimationState {
struct Object
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Call(uint32_t flags); // slot 3

    void IAnimationGraphManagerHolder_ModifyInitialAnimationState();
};

// Calls virtual function 3 with 0.
void Object::IAnimationGraphManagerHolder_ModifyInitialAnimationState()
{
    Call(0);
}
}   // namespace ns_IAnimationGraphManagerHolder_ModifyInitialAnimationState

// @f4 0x14042be80
namespace ns_BSTArray_MoveItems_TESObjectREFR {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorValueEvents_ActorValueChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_TESObjectREFR

// @f4 0x14042beb0
namespace ns_BSTArray_MoveItems_TESObjectREFR_2 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSAnimationGraphEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSAnimationGraphEvent*));
}
}   // namespace ns_BSTArray_MoveItems_TESObjectREFR_2

// @f4 0x14042bee0
namespace ns_BSTArray_MoveItems_TESObjectREFR_3 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_TESObjectREFR_3

// @f4 0x14042bf10
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActivation_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActivation_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x14042bf40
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

// @f4 0x14042bf90
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_short_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_short_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_short_bool

// @f4 0x14042bfa0
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectREFR {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESObjectREFR()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectREFR

// @f4 0x14042bfb0
namespace ns_FindEquippedObjFunctor_NoStack {
// Returns -1 (all bits set).
int FindEquippedObjFunctor_NoStack() { return -1; }
}   // namespace ns_FindEquippedObjFunctor_NoStack

// @f4 0x14042bfc0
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

    void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify

// @f4 0x14042c2c0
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

    void BSTEventSource_BSAnimationGraphEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSAnimationGraphEvent_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_BSAnimationGraphEvent_Notify

// @f4 0x14042c5c0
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

    void BSTEventSource_InventoryInterface_CountChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_InventoryInterface_CountChangedEvent_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_Notify

// @f4 0x14042c8c0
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

    void BSTEventSource_Activation_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Activation_Event_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_Activation_Event_Notify

// @f4 0x14042cbc0
namespace ns_ExtraInitActions_OnDetach {
// Stand-in for a list node: virtual dispatch through the third slot and the forward link
// right after the table pointer.
class ListNode
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10(void* arg);

    ListNode* next;
};

// Stand-in for the owner of the list: only the head pointer at offset 0x18 is used.
struct ListOwner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    ListNode* unk18;
};

// Hands arg to every node of the list.
void ExtraInitActions_OnDetach(ListOwner* owner, void* arg)
{
    for (ListNode* node = owner->unk18; node != 0; node = node->next)
        node->Unk10(arg);
}
}   // namespace ns_ExtraInitActions_OnDetach

// @f4 0x14042cc00
namespace ns_ExtraInitActions_OnInit {
// A node of the visitor chain: its vtable's second entry receives the
// visitor argument, and the node links to the next one at offset 0x08.
struct VisitorNode {
    virtual void unk00();
    virtual void visit(void* arg);
    VisitorNode* next;
};

// The object that owns the chain; only the head link at 0x18 is used here.
struct VisitorChain {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    VisitorNode* head;
};

void ExtraInitActions_OnInit(VisitorChain* chain, void* arg)
{
    VisitorNode* node = chain->head;
    while (node != 0) {
        node->visit(arg);
        node = node->next;
    }
}
}   // namespace ns_ExtraInitActions_OnInit

// @f4 0x14042ccb0
namespace ns_SAttach_QAttachMap {
// src: PC_PDB_2019 0x14042ccb0

extern "C" __declspec(thread) unsigned int etMemContextS_2;
extern "C" unsigned int AttachMap_m_uiHashSize;
extern "C" char anonymous_namespace_SAttach_QAttachMap_AttachMap[];
extern "C" void* AttachMap_m_ppkHashTable;
extern "C" unsigned int AttachMap_at_18;
extern "C" unsigned int anonymous_namespace_SAttach_QAttachMap_local_static_guard;
extern "C" void* NiMalloc_u_int64(unsigned __int64 size);
extern "C" void atexit_anonymous_namespace_SAttach_QAttachMap_AttachMap();

extern "C" char NiTMapBase_vftable_3[];
extern "C" char NiTMap_vftable_2[];

namespace { typedef struct { static char* QAttachMap(); } SAttach; }

char* SAttach::QAttachMap() // src: PC_PDB_2019 0x14042ccb0
{
    typedef struct { unsigned int v; } Saved;
    Saved saved;
    saved.v = etMemContextS_2;
    etMemContextS_2 = 100;

    unsigned int flags = anonymous_namespace_SAttach_QAttachMap_local_static_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        AttachMap_m_uiHashSize = 0x25;
        anonymous_namespace_SAttach_QAttachMap_local_static_guard = flags;
        *(void**)anonymous_namespace_SAttach_QAttachMap_AttachMap = NiTMapBase_vftable_3;
        AttachMap_at_18 = 0;
        void* mem = NiMalloc_u_int64(0x128);
        AttachMap_m_ppkHashTable = mem;
        memset(mem, 0, (unsigned __int64)AttachMap_m_uiHashSize << 3);
        *(void**)anonymous_namespace_SAttach_QAttachMap_AttachMap = NiTMap_vftable_2;
        atexit(&atexit_anonymous_namespace_SAttach_QAttachMap_AttachMap);
    }

    etMemContextS_2 = saved.v;
    return anonymous_namespace_SAttach_QAttachMap_AttachMap;
}
}   // namespace ns_SAttach_QAttachMap

// @f4 0x14042cd80
namespace ns_InventoryScoringFunctor_QBestCandidate {
extern "C" {
    void BGSObjectInstance_ctor_BGSObjectInstance(void* param1, void* param2);
}

void* InventoryScoringFunctor_QBestCandidate(void* param1, void* param2) {
    BGSObjectInstance_ctor_BGSObjectInstance(param2, (uint8_t*)param1 + 0x10);
    return param2;
}
}   // namespace ns_InventoryScoringFunctor_QBestCandidate

// @f4 0x14042ce20
namespace ns_ActorValue_QCARRY_WEIGHT {
// ActorValue_QCARRY_WEIGHT: the pointer at +0x80 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    void*    value;  // 80
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QCARRY_WEIGHT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QCARRY_WEIGHT

// @f4 0x14042ce50
namespace ns_TESObjectREFR_QCanUpdateSync {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::QCanUpdateSync, slot 0x58.
extern "C" bool TESObjectREFR_QCanUpdateSync(const TESObjectREFR*)
{
    return true;
}
}   // namespace ns_TESObjectREFR_QCanUpdateSync

// @f4 0x14042ce60
namespace ns_MenuTopicManager_QCenterPoint {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword3CTo0And40To4And44To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[15];
    dest[1] = src[16];
    dest[2] = src[17];
    return dest;
}
}   // namespace ns_MenuTopicManager_QCenterPoint

// @f4 0x14042ce80
namespace ns_BGSBendableSpline_QColor {
struct UnkObject {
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
    uint8_t unk70;
};

void* BGSBendableSpline_QColor(UnkObject* self) {
    return &self->unk70;
}
}   // namespace ns_BGSBendableSpline_QColor

// @f4 0x14042ce90
namespace ns_PlayerCharacter_QCommandType {
struct Obj {
    char m_pad[0xb28];
    int m_value;
};

int PlayerCharacter_QCommandType(Obj* self) { return self->m_value; }
}   // namespace ns_PlayerCharacter_QCommandType

// @f4 0x14042cea0
namespace ns_TESContainer_QContainerObjectsA {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
};

struct Arg1
{
	unsigned int u0;
};

unsigned __int64 TESContainer_QContainerObjectsA(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u10;
	return apThis->u8;
}
}   // namespace ns_TESContainer_QContainerObjectsA

// @f4 0x14042ceb0
namespace ns_BSTHashMapBase_QContainsKey_TESObjectREFR_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_TESObjectREFR(void*);

void BSTHashMapBase_QContainsKey_TESObjectREFR_2(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_TESObjectREFR(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_TESObjectREFR_2

// @f4 0x14042cec0
namespace ns_BSTScatterTableKernel_QContainsKey_TESObjectREFR {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_TESObjectREFR(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_TESObjectREFR

// @f4 0x14042cf20
namespace ns_BSTScatterTableBase_QContainsKeyImpl_TESObjectREFR {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_TESObjectREFR(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_TESObjectREFR

// @f4 0x14042cff0
namespace ns_ActorValue_QDAMAGE_RESISTANCE {
// ActorValue_QDAMAGE_RESISTANCE: the pointer at +0xA8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    void*    value;  // A8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QDAMAGE_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QDAMAGE_RESISTANCE

// @f4 0x14042d1b0
namespace ns_TESTopicInfo_QHasCustomOutputModel {
// src: PC_PDB_2019 0x14042d1b0

class TESTopic;
class TESTopicInfo;

struct TOPIC_INFO_DATA
{
    unsigned short uiFlags;  // +0x00
    unsigned char m_ucPad0[0x02];
};

class TESTopicInfo
{
public:
    bool QHasCustomOutputModel() const;

private:
    char m_kUnused00[0x20];            // +0x00
    TESTopic* pParentTopic;            // +0x20
    void* pResetGlobal;                // +0x28
    TESTopicInfo* pDataInfo;           // +0x30
    char m_kConditions[0x08];          // +0x38
    unsigned short iInfoIndex;         // +0x40
    unsigned char ucSubtitlePriority;  // +0x42
    bool bSaidOnce;                    // +0x43
    TOPIC_INFO_DATA m_Data;            // +0x44
};

bool TESTopicInfo::QHasCustomOutputModel() const
{
    unsigned short usShifted;

    bool bCustom = (usShifted = m_Data.uiFlags >> 13, (usShifted & 1) != 0);

    if (!bCustom)
    {
        if (pDataInfo != 0)
        {
            const bool bDataCustom = (usShifted = pDataInfo->m_Data.uiFlags >> 13, (usShifted & 1) != 0);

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
}   // namespace ns_TESTopicInfo_QHasCustomOutputModel

// @f4 0x14042d1e0
namespace ns_TESObjectREFR_QHasExtra {
struct Form;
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

struct ReadWriteLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct ExtraDataRecords
{
    ExtraData* head;
    ExtraData** tail;
    const uint8_t* presenceBits;
};

struct ExtraDataList
{
    uint32_t referenceCount;
    ExtraDataRecords records;
    ReadWriteLock lock;
};

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formRevision;
    uint8_t formType;
    void* referenceCountVtable;
    uint32_t referenceCount;
    void* graphInactiveSink;
    void* animationGraphSink;
    void* inventoryListSink;
    void* animationGraphHolder;
    void* keywordInterface;
    void* actorValueInterface;
    EventSource actorValueEvents;
    void* parentCell;
    float pitch, roll, yaw;
    uint32_t angleAlignment;
    float x, y, z;
    uint32_t locationAlignment;
    Form* baseForm;
    uint64_t transformAlignment;
    LoadedReference* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraData;
};

bool BaseExtraList_HasExtra(const ExtraDataRecords* records, uint8_t type);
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

static_assert(offsetof(ObjectReference, extraData) == 0x100, "extra data offset");
static_assert(offsetof(ExtraDataList, lock) == 0x20, "extra data lock offset");

bool TESObjectREFR_QHasExtra(const ObjectReference* reference, uint8_t extraType)
{
    ExtraDataList* extras = reference->extraData;
    ExtraDataReadScope scope;
    scope.Enter(extras->lock);
    const bool present = BaseExtraList_HasExtra(&extras->records, extraType);
    scope.Leave();
    return present;
}
}   // namespace ns_TESObjectREFR_QHasExtra

// @f4 0x14042d480
namespace ns_ActorValue_QMORALITY {
// ActorValue_QMORALITY: the pointer at +0x158 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    void*    value;  // 158
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QMORALITY()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QMORALITY

// @f4 0x14042d7f0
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Activation_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Activation_Event_RegisterSink

// @f4 0x14042d9a0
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

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BGSInventoryListEvent_Event_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSInventoryListEvent_Event_RegisterSink

// @f4 0x14042db50
namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_TESObjectREFR
{
    unsigned short key;
    unsigned short pad02;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_TESObjectREFR* next;
};

struct Table_BSTScatterTableBase_Rehash_TESObjectREFR
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_TESObjectREFR* entries;
};

void BSTScatterTableKernel_SetAt_TESObjectREFR_3(Table_BSTScatterTableBase_Rehash_TESObjectREFR* table, Entry_BSTScatterTableBase_Rehash_TESObjectREFR* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_TESObjectREFR* source);

void BSTScatterTableBase_Rehash_TESObjectREFR(Table_BSTScatterTableBase_Rehash_TESObjectREFR* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_TESObjectREFR* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_TESObjectREFR* entries = (Entry_BSTScatterTableBase_Rehash_TESObjectREFR*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_TESObjectREFR), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_TESObjectREFR* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectREFR_3(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR

// @f4 0x14042dc60
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR_2 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectREFR_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_TESObjectREFR_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectREFR_4(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR_2
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14042dd70
namespace ns_BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release_TESObjectREFR {
// BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release: drops one reference to a shared block; the last reference destroys its
// contents and returns the block to the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedBlock
{
    volatile long refCount;
};

void ExtraDataList_dtor(SharedBlock* a_block);

void BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release(SharedBlock* a_block)
{
    if (a_block && _InterlockedDecrement(&a_block->refCount) == 0) {
        ExtraDataList_dtor(a_block);
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, a_block, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release_TESObjectREFR

// @f4 0x14042ddc0
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_RefrAudioUtils_RefrLoopingSoundEntry {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release_RefrAudioUtils_RefrLoopingSoundEntry(RefCounted* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_RefrAudioUtils_RefrLoopingSoundEntry

// @f4 0x14042de30
namespace ns_BSTHashMapBase_Remove_TESObjectREFR_2 {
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

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_TESObjectREFR_2(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESObjectREFR_2

// @f4 0x14042de80
namespace ns_BSTScatterTableKernel_Remove_TESObjectREFR {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESObjectREFR(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESObjectREFR

// @f4 0x14042dea0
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

// @f4 0x14042def0
namespace ns_NiTMapBase_RemoveAll_TESObjectREFR {
// src: New Vegas Hash-map clear; third address reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall NiTMapBase_RemoveAll_TESObjectREFR();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll_TESObjectREFR()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_TESObjectREFR

// @f4 0x14042dfa0
namespace ns_ExtraDataList_RemoveAll {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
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

struct Registry
{
    uint8_t pad00[8];
    uint8_t table[0x18];        // 0x08
    BSReadWriteLock lock;       // 0x20

    void ExtraDataList_RemoveAll(uint8_t flag);
};

void Registry::ExtraDataList_RemoveAll(uint8_t flag)
{
    BSAutoWriteLock guard(&lock);
    BaseExtraList_RemoveAll(table, flag);
}
}   // namespace ns_ExtraDataList_RemoveAll

// @f4 0x14042dff0
namespace ns_ExtraDataList_RemoveAllDefault {
// The write lock.  src: traced callee
extern "C" void BSReadWriteLock_LockForWrite(void* lock);

// The locked update.  src: traced callee
extern "C" void BaseExtraList_RemoveAllDefault(void* p, bool a2);

// The read/write lock.  src: reasoned name
class BSReadWriteLock {
public:
    void UnlockWrite();
};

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
struct Self {
    uint8_t m_pad000[8];
    uint8_t m_field8[0x18];
    BSReadWriteLock m_lock;   // +0x20
};

// Updates the object under its write lock.  src: reasoned name
void ExtraDataList_RemoveAllDefault(Self* self, bool a2)
{
    LockGuard guard(&self->m_lock);
    BaseExtraList_RemoveAllDefault(self->m_field8, a2);
}
}   // namespace ns_ExtraDataList_RemoveAllDefault

// @f4 0x1429ccdd0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR

// @f4 0x1429cce00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR

// @f4 0x1429cce10
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESObjectREFR {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESObjectREFR

// @f4 0x1429cce60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR

// @f4 0x1429cce70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_2

// @f4 0x1429cce80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_3

// @f4 0x1429cce90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_4

// @f4 0x1429ccea0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_5

// @f4 0x1429cceb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_6

// @f4 0x1429ccec0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_7

// @f4 0x1429cced0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_8 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_8();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_8

// @f4 0x1429ccee0
namespace ns_init_TESObjectREFR_bPrimitivesOn {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESObjectREFR_bPrimitivesOn;   // INISetting "bPrimitivesOn"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESObjectREFR_bPrimitivesOn();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPrimitivesOn": registers it with the INISettingCollection.
// src: STRING "bPrimitivesOn" (the key of the setting at TESObjectREFR_bPrimitivesOn)
void InitINISetting_bPrimitivesOn()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESObjectREFR_bPrimitivesOn);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_TESObjectREFR_bPrimitivesOn);
}
}   // namespace ns_init_TESObjectREFR_bPrimitivesOn

// @f4 0x1429ccf40
namespace ns_init_CurrentPlaneCollector_cCurrentPlaneID {
class BSFixedString;

extern BSFixedString CurrentPlaneCollector_cCurrentPlaneID;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_CurrentPlaneCollector_cCurrentPlaneID();
extern int atexit_atonexit(void (*cleanup)());

void init_CurrentPlaneCollector_cCurrentPlaneID()
{
    BSFixedString_ctor_char(&CurrentPlaneCollector_cCurrentPlaneID, "CurrentPlane");
    atexit_atonexit(atexit_CurrentPlaneCollector_cCurrentPlaneID);
}
}   // namespace ns_init_CurrentPlaneCollector_cCurrentPlaneID

// @f4 0x1429ccf70
namespace ns_init_ActivationBlockedKeywordObject {
extern unsigned char ActivationBlockedKeywordObject_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActivationBlockedKeywordObject();

void init_ActivationBlockedKeywordObject()
{
    BGSDefaultObject_ctor(ActivationBlockedKeywordObject_2, "ActivationBlockedKeywordObject", 4, "Activation is blocked if the reference has this keyword.");
    atexit_atonexit(atexit_ActivationBlockedKeywordObject);
}
}   // namespace ns_init_ActivationBlockedKeywordObject

// @f4 0x1429ccfb0
namespace ns_init_BobbleheadKeyword_DO {
extern unsigned char BobbleheadKeyword_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_BobbleheadKeyword_DO();

void init_BobbleheadKeyword_DO()
{
    BGSDefaultObject_ctor(BobbleheadKeyword_DO_2, "BobbleheadKeyword_DO", 4, "Keyword designating a bobblehead");
    atexit_atonexit(atexit_BobbleheadKeyword_DO);
}
}   // namespace ns_init_BobbleheadKeyword_DO

// @f4 0x1429ccff0
namespace ns_init_DEG_15_TESObjectREFR {
extern float DEG_1_TESObjectREFR;
extern float real_41700000;
extern float DEG_15_TESObjectREFR;

void init_DEG_15_TESObjectREFR()
{
	DEG_15_TESObjectREFR = real_41700000 * DEG_1_TESObjectREFR;
}
}   // namespace ns_init_DEG_15_TESObjectREFR

// @f4 0x1429cd010
namespace ns_init_DEG_1_TESObjectREFR {
extern float DEG_TO_RAD_TESObjectREFR;
extern float DEG_1_TESObjectREFR;

void init_DEG_1_TESObjectREFR()
{
    DEG_1_TESObjectREFR = DEG_TO_RAD_TESObjectREFR;
}
}   // namespace ns_init_DEG_1_TESObjectREFR

// @f4 0x1429cd030
namespace ns_init_DEG_360_TESObjectREFR {
extern float DEG_1_TESObjectREFR;
extern float real_43b40000;
extern float DEG_360_TESObjectREFR;

void init_DEG_360_TESObjectREFR()
{
	DEG_360_TESObjectREFR = real_43b40000 * DEG_1_TESObjectREFR;
}
}   // namespace ns_init_DEG_360_TESObjectREFR

// @f4 0x1429cd050
namespace ns_init_DogmeatCanNotCarryKeyword {
extern unsigned char DogmeatCanNotCarryKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DogmeatCanNotCarryKeyword();

void init_DogmeatCanNotCarryKeyword()
{
    BGSDefaultObject_ctor(DogmeatCanNotCarryKeyword, "DogmeatCanNotCarryKeyword_DO", 4, "Don't let Dogmeat carry this object.");
    atexit_atonexit(atexit_DogmeatCanNotCarryKeyword);
}
}   // namespace ns_init_DogmeatCanNotCarryKeyword

// @f4 0x1429cd090
namespace ns_init_DogmeatCanNotRetrieveKeyword {
extern unsigned char DogmeatCanNotRetrieveKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DogmeatCanNotRetrieveKeyword();

void init_DogmeatCanNotRetrieveKeyword()
{
    BGSDefaultObject_ctor(DogmeatCanNotRetrieveKeyword, "DogmeatCanNotRetrieveKeyword_DO", 4, "Don't let Dogmeat retrieve this object.");
    atexit_atonexit(atexit_DogmeatCanNotRetrieveKeyword);
}
}   // namespace ns_init_DogmeatCanNotRetrieveKeyword

// @f4 0x1429cd0d0
namespace ns_init_DogmeatKeyword {
extern unsigned char DogmeatKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DogmeatKeyword();

void init_DogmeatKeyword()
{
    BGSDefaultObject_ctor(DogmeatKeyword, "DogmeatKeyword_DO", 4, "This actor is Dogmeat.");
    atexit_atonexit(atexit_DogmeatKeyword);
}
}   // namespace ns_init_DogmeatKeyword

// @f4 0x1429cd110
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR {
extern unsigned char EmptyIdentifierSC_TESObjectREFR[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESObjectREFR, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR

// @f4 0x1429cd120
namespace ns_init_FeaturedItem_DO {
extern unsigned char FeaturedItem_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FeaturedItem_DO();

void init_FeaturedItem_DO()
{
    BGSDefaultObject_ctor(FeaturedItem_DO_2, "FeaturedItem_DO", 4, "Keyword to indicate a reference is a featured item, triggering the inspect menu the first time the player activates it.");
    atexit_atonexit(atexit_FeaturedItem_DO);
}
}   // namespace ns_init_FeaturedItem_DO

// @f4 0x1429cd160
namespace ns_init_FlightAvoidAreaObjDO {
extern unsigned char FlightAvoidAreaObjDO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FlightAvoidAreaObjDO();

void init_FlightAvoidAreaObjDO()
{
    BGSDefaultObject_ctor(FlightAvoidAreaObjDO, "FlightAvoidAreaObj_DO", 0x1b, "Activator whose primitive should be used as a flight avoidance area.");
    atexit_atonexit(atexit_FlightAvoidAreaObjDO);
}
}   // namespace ns_init_FlightAvoidAreaObjDO

// @f4 0x1429cd1a0
namespace ns_init_IsAshPile_DO {
extern unsigned char IsAshPile_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IsAshPile_DO();

void init_IsAshPile_DO()
{
    BGSDefaultObject_ctor(IsAshPile_DO_2, "IsAshPile_DO", 4, "Keyword on base object to indicate a reference is an AshPile.");
    atexit_atonexit(atexit_IsAshPile_DO);
}
}   // namespace ns_init_IsAshPile_DO

// @f4 0x1429cd1e0
namespace ns_init_LODLinkDO {
extern unsigned char LODLinkDO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_LODLinkDO();

void init_LODLinkDO()
{
    BGSDefaultObject_ctor(LODLinkDO_2, "LODLinkDO", 4, "Multiref LOD Object");
    atexit_atonexit(atexit_LODLinkDO);
}
}   // namespace ns_init_LODLinkDO

// @f4 0x1429cd220
namespace ns_init_LegendaryNPCKeyword {
extern unsigned char LegendaryNPCKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_LegendaryNPCKeyword();

void init_LegendaryNPCKeyword()
{
    BGSDefaultObject_ctor(LegendaryNPCKeyword, "LegendaryNPCKeyword_DO", 4, "This NPC is Legendary.");
    atexit_atonexit(atexit_LegendaryNPCKeyword);
}
}   // namespace ns_init_LegendaryNPCKeyword

// @f4 0x1429cd260
namespace ns_init_MustPersistKeyword {
extern unsigned char MustPersistKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MustPersistKeyword();

void init_MustPersistKeyword()
{
    BGSDefaultObject_ctor(MustPersistKeyword, "MustPersistKeyword_DO", 4, "Refs to base objects with this keyword will be forced to persist.");
    atexit_atonexit(atexit_MustPersistKeyword);
}
}   // namespace ns_init_MustPersistKeyword

// @f4 0x1429cd2a0
namespace ns_init_NoLiveDismemberKeyword {
extern unsigned char NoLiveDismemberKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_NoLiveDismemberKeyword();

void init_NoLiveDismemberKeyword()
{
    BGSDefaultObject_ctor(NoLiveDismemberKeyword, "NoLiveDismemberKeyword_DO", 4, "This actor cannot be dismembered while alive regardless of race setting.");
    atexit_atonexit(atexit_NoLiveDismemberKeyword);
}
}   // namespace ns_init_NoLiveDismemberKeyword

// @f4 0x1429cd2e0
namespace ns_init_PersistAllLocation {
extern unsigned char PersistAllLocation[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PersistAllLocation();

void init_PersistAllLocation()
{
    BGSDefaultObject_ctor(PersistAllLocation, "PersistAllLocation_DO", 0x6b, "All actors tagged to persist in this location will be flagged as persistent and thus persist in all locations. Should be used only for actors that travle from one location to another.");
    atexit_atonexit(atexit_PersistAllLocation);
}
}   // namespace ns_init_PersistAllLocation

// @f4 0x1429cd320
namespace ns_init_RefActivateLock {
extern int RefActivateLock_uiLockCount;

void init_RefActivateLock()
{
    RefActivateLock_uiLockCount = 0;
}
}   // namespace ns_init_RefActivateLock

// @f4 0x1429cd330
namespace ns_init_RefrAudioUtils_RefrLoopLock {
extern int RefrAudioUtils_RefrLoopLock_uiLockCount;

void init_RefrAudioUtils_RefrLoopLock()
{
    RefrAudioUtils_RefrLoopLock_uiLockCount = 0;
}
}   // namespace ns_init_RefrAudioUtils_RefrLoopLock

// @f4 0x1429cd340
namespace ns_init_RefrAudioUtils_RefrLoopingSoundMap {
void atexit_RefrAudioUtils_RefrLoopingSoundMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_RefrAudioUtils_RefrLoopingSoundMap()
{
    atexit_atonexit(atexit_RefrAudioUtils_RefrLoopingSoundMap);
}
}   // namespace ns_init_RefrAudioUtils_RefrLoopingSoundMap

// @f4 0x1429cd350
namespace ns_init_VirtualLocation {
extern unsigned char VirtualLocation[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VirtualLocation();

void init_VirtualLocation()
{
    BGSDefaultObject_ctor(VirtualLocation, "VirtualLocation_DO", 0x6b, "Actors tagged to this location do not need to actually be inside it in the editor. Should be used for actors we need to be able to find for radiant story but which do not otherwise have a specific location.");
    atexit_atonexit(atexit_VirtualLocation);
}
}   // namespace ns_init_VirtualLocation

// @f4 0x1429cd390
namespace ns_init_WNPC_Caravan_KW {
extern unsigned char WNPC_Caravan_KW_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WNPC_Caravan_KW();

void init_WNPC_Caravan_KW()
{
    BGSDefaultObject_ctor(WNPC_Caravan_KW_2, "WNPC_Caravan_KW", 4, "This actor is may be told to lead a caravan during workshop mode.");
    atexit_atonexit(atexit_WNPC_Caravan_KW);
}
}   // namespace ns_init_WNPC_Caravan_KW

// @f4 0x1429cd3d0
namespace ns_init_WNPC_Command_KW {
extern unsigned char WNPC_Command_KW[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WNPC_Command_KW();

void init_WNPC_Command_KW()
{
    BGSDefaultObject_ctor(WNPC_Command_KW, "WNPC_Command_DO", 4, "This actor is may be commanded during workshop mode.");
    atexit_atonexit(atexit_WNPC_Command_KW);
}
}   // namespace ns_init_WNPC_Command_KW

// @f4 0x1429cd410
namespace ns_init_WNPC_Move_KW {
extern unsigned char WNPC_Move_KW_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WNPC_Move_KW();

void init_WNPC_Move_KW()
{
    BGSDefaultObject_ctor(WNPC_Move_KW_2, "WNPC_Move_KW", 4, "This actor is may be told to move between settlements during workshop mode.");
    atexit_atonexit(atexit_WNPC_Move_KW);
}
}   // namespace ns_init_WNPC_Move_KW

// @f4 0x1429cd450
namespace ns_init_WorkShopObject_DO {
extern unsigned char WorkShopObject_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkShopObject_DO();

void init_WorkShopObject_DO()
{
    BGSDefaultObject_ctor(WorkShopObject_DO_2, "WorkShopObject_DO", 4, "Keyword used to flag a ref that an actor can use in workshop command mode");
    atexit_atonexit(atexit_WorkShopObject_DO);
}
}   // namespace ns_init_WorkShopObject_DO

// @f4 0x1429cd490
namespace ns_init_WorkshopAssignCaravan_DO {
extern unsigned char WorkshopAssignCaravan_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAssignCaravan_DO();

void init_WorkshopAssignCaravan_DO()
{
    BGSDefaultObject_ctor(WorkshopAssignCaravan_DO_2, "WorkshopAssignCaravan_DO", 4, "Keyword passed to script to signify that we want to assign a caravan to a location.");
    atexit_atonexit(atexit_WorkshopAssignCaravan_DO);
}
}   // namespace ns_init_WorkshopAssignCaravan_DO

// @f4 0x1429cd4d0
namespace ns_init_WorkshopAssignHome_DO {
extern unsigned char WorkshopAssignHome_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAssignHome_DO();

void init_WorkshopAssignHome_DO()
{
    BGSDefaultObject_ctor(WorkshopAssignHome_DO_2, "WorkshopAssignHome_DO", 4, "Keyword passed to script to signify that we want to set a new home for a WNPC to a location.");
    atexit_atonexit(atexit_WorkshopAssignHome_DO);
}
}   // namespace ns_init_WorkshopAssignHome_DO

// @f4 0x1429cd510
namespace ns_init_WorkshopLocalLeaderPerk_DO {
extern unsigned char WorkshopLocalLeaderPerk_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopLocalLeaderPerk_DO();

void init_WorkshopLocalLeaderPerk_DO()
{
    BGSDefaultObject_ctor(WorkshopLocalLeaderPerk_DO_2, "WorkshopLocalLeaderPerk_DO", 0x5f, "Perk that enables/disables certain workshop functionalities.");
    atexit_atonexit(atexit_WorkshopLocalLeaderPerk_DO);
}
}   // namespace ns_init_WorkshopLocalLeaderPerk_DO

// @f4 0x1429cd550
namespace ns_init_bDogmeatDropNonCarryItem {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char bDogmeatDropNonCarryItem_2[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_bDogmeatDropNonCarryItem();
int atexit_atonexit(void (*callback)());

// src: string bDogmeatDropNonCarryItem; registers the game setting and its exit handler.
int RegisterBDogmeatDropNonCarryItem() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(bDogmeatDropNonCarryItem_2);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_bDogmeatDropNonCarryItem);
}
}   // namespace ns_init_bDogmeatDropNonCarryItem

// @f4 0x1429cd6d0
namespace ns_init_cWaterfallCollisionNodeName {
class BSFixedString;

extern BSFixedString cWaterfallCollisionNodeName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_cWaterfallCollisionNodeName();
extern int atexit_atonexit(void (*cleanup)());

void init_cWaterfallCollisionNodeName()
{
    BSFixedString_ctor_char(&cWaterfallCollisionNodeName, "WaterfallCollisionNode");
    atexit_atonexit(atexit_cWaterfallCollisionNodeName);
}
}   // namespace ns_init_cWaterfallCollisionNodeName

// @f4 0x1429cd700
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR {
extern float fHk2BSScaleSC_TESObjectREFR;
extern float fBS2HkScaleSC_TESObjectREFR;

float init_bhkConvert_fBS2HkScaleSC_TESObjectREFR()
{
    fBS2HkScaleSC_TESObjectREFR = 1.0f / fHk2BSScaleSC_TESObjectREFR;
    return 1.0f / fHk2BSScaleSC_TESObjectREFR;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR

// @f4 0x1429cd720
namespace ns_init_fDefaultWaterfallCurrentVelocity {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fDefaultWaterfallCurrentVelocity_2;
void DestroyINISetting_fDefaultWaterfallCurrentVelocity_HAVOK();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDefaultWaterfallCurrentVelocity:HAVOK"
void InitINISetting_fDefaultWaterfallCurrentVelocity_HAVOK()
{
    INISettingCollection::Register(&fDefaultWaterfallCurrentVelocity_2, 6.0f);
    atexit_atonexit(DestroyINISetting_fDefaultWaterfallCurrentVelocity_HAVOK);
}
}   // namespace ns_init_fDefaultWaterfallCurrentVelocity

// @f4 0x1429cd8e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR {
extern float DEG_15_TESObjectREFR;
extern float fMaxAngleToConsiderForwardC_TESObjectREFR;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR()
{
    fMaxAngleToConsiderForwardC_TESObjectREFR = DEG_15_TESObjectREFR;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR

// @f4 0x1429cd900
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR {
extern float DEG_15_TESObjectREFR;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR = DEG_15_TESObjectREFR;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR

// @f4 0x1429cded0
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectREFR {
extern float DEG_1_TESObjectREFR;
extern float fSmallAngleS_TESObjectREFR;

void init_Movement_Constants_fSmallAngleS_TESObjectREFR()
{
    fSmallAngleS_TESObjectREFR = DEG_1_TESObjectREFR;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectREFR

// @f4 0x1429cdef0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR {
extern float DEG_1_TESObjectREFR;
extern float fSmallAngleSpeedS_TESObjectREFR;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR()
{
    fSmallAngleSpeedS_TESObjectREFR = DEG_1_TESObjectREFR;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR

// @f4 0x1429cdf10
namespace ns_init_sReferenceFactory {
class TESObjectREFRFactory;
extern TESObjectREFRFactory sReferenceFactory_TESObjectREFR;

void IFormFactory_RegisterFormFactory(uint8_t formType, TESObjectREFRFactory* factory);
void atexit_sReferenceFactory();
int atexit_atonexit(void (*callback)());

// src: RTTI (factory type identified by its cleanup routine); reasoned registration name.
void RegisterReferenceFormFactory()
{
    const uint8_t referenceFormType = 0x40;
    IFormFactory_RegisterFormFactory(referenceFormType, &sReferenceFactory_TESObjectREFR);
    atexit_atonexit(atexit_sReferenceFactory);
}
}   // namespace ns_init_sReferenceFactory

// @f4 0x1429cdf40
namespace ns_init_uiDefaultReferenceSoundFadeTimeMS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uiDefaultReferenceSoundFadeTimeMS_2;   // INISetting "uiDefaultReferenceSoundFadeTimeMS:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uiDefaultReferenceSoundFadeTimeMS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uiDefaultReferenceSoundFadeTimeMS:Audio": registers it with the INISettingCollection.
// src: STRING "uiDefaultReferenceSoundFadeTimeMS:Audio" (the key of the setting at uiDefaultReferenceSoundFadeTimeMS_2)
void InitINISetting_uiDefaultReferenceSoundFadeTimeMS_Audio()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uiDefaultReferenceSoundFadeTimeMS_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_uiDefaultReferenceSoundFadeTimeMS);
}
}   // namespace ns_init_uiDefaultReferenceSoundFadeTimeMS

// @f4 0x1429cdfa0
namespace ns_init_uiParentedMarkerSoundFadeTimeMS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uiParentedMarkerSoundFadeTimeMS_2;   // INISetting "uiParentedMarkerSoundFadeTimeMS:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uiParentedMarkerSoundFadeTimeMS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uiParentedMarkerSoundFadeTimeMS:Audio": registers it with the INISettingCollection.
// src: STRING "uiParentedMarkerSoundFadeTimeMS:Audio" (the key of the setting at uiParentedMarkerSoundFadeTimeMS_2)
void InitINISetting_uiParentedMarkerSoundFadeTimeMS_Audio()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uiParentedMarkerSoundFadeTimeMS_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_uiParentedMarkerSoundFadeTimeMS);
}
}   // namespace ns_init_uiParentedMarkerSoundFadeTimeMS

// @f4 0x1429ce000
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR {
extern "C" float fBS2HkScaleSC_TESObjectREFR;
extern "C" float vBS2HkScaleSC_TESObjectREFR;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectREFR;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectREFR;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectREFR()
{
    float v = fBS2HkScaleSC_TESObjectREFR;
    vBS2HkScaleSC_TESObjectREFR = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectREFR = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectREFR = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR

// @f4 0x1429ce030
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR {
extern "C" float fHk2BSScaleSC_TESObjectREFR;
extern "C" float vHk2BSScaleSC_TESObjectREFR;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectREFR;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectREFR;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectREFR()
{
    float v = fHk2BSScaleSC_TESObjectREFR;
    vHk2BSScaleSC_TESObjectREFR = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectREFR = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectREFR = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR

// @f4 0x142b698d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR {
// A handle-table slot: the object it points at; slots are 16 bytes apart.
struct HandleEntry {
    void* object;
    uint64_t pad08;
};

// A reference-counted object with a virtual "delete this" at vtable slot 1.
struct RefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t refCount;
};

extern HandleEntry BSTSingletonSDMBase_pinstanceS_3[];

// Releases every object still held by the global handle table.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR()
{
    int i = 0x1FFFFF;
    HandleEntry* slot = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i)
    {
        --slot;
        RefObject* object = (RefObject*)slot->object;
        if (object && ((uint32_t)_InterlockedDecrement((long*)&object->refCount) & 0x3FF) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR

// @f4 0x142b69930
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR

// @f4 0x142b69940
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_2

// @f4 0x142b69950
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_3

// @f4 0x142b69960
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_4

// @f4 0x142b69970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_5

// @f4 0x142b69980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_6

// @f4 0x142b69990
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_7

// @f4 0x142b699a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_8

// @f4 0x142b699b0
namespace ns_atexit_TESObjectREFR_bPrimitivesOn {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPrimitivesOn".
extern SettingT<INISettingCollection> TESObjectREFR_bPrimitivesOn;

// Exit-time destructor of the INI setting "bPrimitivesOn".  src: STRING "bPrimitivesOn" (the setting's key)
void DestroyINISetting_bPrimitivesOn()
{
    TESObjectREFR_bPrimitivesOn.~SettingT();
}
}   // namespace ns_atexit_TESObjectREFR_bPrimitivesOn

// @f4 0x142b699f0
namespace ns_atexit_CurrentPlaneCollector_cCurrentPlaneID {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CurrentPlaneCollector_cCurrentPlaneID;
void BSFixedString_dtor(void *object);

void atexit_CurrentPlaneCollector_cCurrentPlaneID() { BSFixedString_dtor(&CurrentPlaneCollector_cCurrentPlaneID); }
}   // namespace ns_atexit_CurrentPlaneCollector_cCurrentPlaneID

// @f4 0x142b69a00
namespace ns_atexit_ActivationBlockedKeywordObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActivationBlockedKeywordObject_2;
void BGSDefaultObject_dtor(void *object);

void atexit_ActivationBlockedKeywordObject() { BGSDefaultObject_dtor(&ActivationBlockedKeywordObject_2); }
}   // namespace ns_atexit_ActivationBlockedKeywordObject

// @f4 0x142b69a10
namespace ns_atexit_anonymous_namespace_SAttach_QAttachMap_AttachMap {
extern "C" void* NiTMap_vftable_2;
extern "C" void* NiTMapBase_vftable_3;
extern "C" void* anonymous_namespace_SAttach_QAttachMap_AttachMap;
extern "C" void* AttachMap_m_ppkHashTable;
extern "C" void NiTMapBase_RemoveAll_TESObjectREFR(void* self);
extern "C" void NiFree_void(void* self);

extern "C" void atexit_anonymous_namespace_SAttach_QAttachMap_AttachMap()
{
    anonymous_namespace_SAttach_QAttachMap_AttachMap = &NiTMap_vftable_2;
    NiTMapBase_RemoveAll_TESObjectREFR(&anonymous_namespace_SAttach_QAttachMap_AttachMap);
    anonymous_namespace_SAttach_QAttachMap_AttachMap = &NiTMapBase_vftable_3;
    NiTMapBase_RemoveAll_TESObjectREFR(&anonymous_namespace_SAttach_QAttachMap_AttachMap);
    NiFree_void(AttachMap_m_ppkHashTable);
}
}   // namespace ns_atexit_anonymous_namespace_SAttach_QAttachMap_AttachMap

// @f4 0x142b69a60
namespace ns_atexit_BobbleheadKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BobbleheadKeyword_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_BobbleheadKeyword_DO() { BGSDefaultObject_dtor(&BobbleheadKeyword_DO_2); }
}   // namespace ns_atexit_BobbleheadKeyword_DO

// @f4 0x142b69a70
namespace ns_atexit_DogmeatCanNotCarryKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatCanNotCarryKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_DogmeatCanNotCarryKeyword() { BGSDefaultObject_dtor(&DogmeatCanNotCarryKeyword); }
}   // namespace ns_atexit_DogmeatCanNotCarryKeyword

// @f4 0x142b69a80
namespace ns_atexit_DogmeatCanNotRetrieveKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatCanNotRetrieveKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_DogmeatCanNotRetrieveKeyword() { BGSDefaultObject_dtor(&DogmeatCanNotRetrieveKeyword); }
}   // namespace ns_atexit_DogmeatCanNotRetrieveKeyword

// @f4 0x142b69a90
namespace ns_atexit_DogmeatKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_DogmeatKeyword() { BGSDefaultObject_dtor(&DogmeatKeyword); }
}   // namespace ns_atexit_DogmeatKeyword

// @f4 0x142b69aa0
namespace ns_atexit_FeaturedItem_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FeaturedItem_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_FeaturedItem_DO() { BGSDefaultObject_dtor(&FeaturedItem_DO_2); }
}   // namespace ns_atexit_FeaturedItem_DO

// @f4 0x142b69ab0
namespace ns_atexit_FlightAvoidAreaObjDO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlightAvoidAreaObjDO;
void BGSDefaultObject_dtor(void *object);

void atexit_FlightAvoidAreaObjDO() { BGSDefaultObject_dtor(&FlightAvoidAreaObjDO); }
}   // namespace ns_atexit_FlightAvoidAreaObjDO

// @f4 0x142b69ac0
namespace ns_atexit_TESObjectREFR_Load3D_GOBO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GOBO_TESObjectREFR;
void BSFixedString_dtor(void *object);

void atexit_TESObjectREFR_Load3D_GOBO() { BSFixedString_dtor(&GOBO_TESObjectREFR); }
}   // namespace ns_atexit_TESObjectREFR_Load3D_GOBO

// @f4 0x142b69ad0
namespace ns_atexit_IsAshPile_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IsAshPile_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_IsAshPile_DO() { BGSDefaultObject_dtor(&IsAshPile_DO_2); }
}   // namespace ns_atexit_IsAshPile_DO

// @f4 0x142b69ae0
namespace ns_atexit_LODLinkDO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LODLinkDO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_LODLinkDO() { BGSDefaultObject_dtor(&LODLinkDO_2); }
}   // namespace ns_atexit_LODLinkDO

// @f4 0x142b69af0
namespace ns_atexit_LegendaryNPCKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LegendaryNPCKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_LegendaryNPCKeyword() { BGSDefaultObject_dtor(&LegendaryNPCKeyword); }
}   // namespace ns_atexit_LegendaryNPCKeyword

// @f4 0x142b69b00
namespace ns_atexit_MustPersistKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MustPersistKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_MustPersistKeyword() { BGSDefaultObject_dtor(&MustPersistKeyword); }
}   // namespace ns_atexit_MustPersistKeyword

// @f4 0x142b69b10
namespace ns_atexit_NoLiveDismemberKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoLiveDismemberKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_NoLiveDismemberKeyword() { BGSDefaultObject_dtor(&NoLiveDismemberKeyword); }
}   // namespace ns_atexit_NoLiveDismemberKeyword

// @f4 0x142b69b20
namespace ns_atexit_PersistAllLocation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PersistAllLocation;
void BGSDefaultObject_dtor(void *object);

void atexit_PersistAllLocation() { BGSDefaultObject_dtor(&PersistAllLocation); }
}   // namespace ns_atexit_PersistAllLocation

// @f4 0x142b69b30
namespace ns_atexit_RefrAudioUtils_RefrLoopingSoundMap {
extern unsigned char RefrAudioUtils_RefrLoopingSoundMap_at_8[];
void BSTScatterTableBase_KillTable_TESObjectREFR(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_TESObjectREFR(void*);
void BSTScatterTableKernel_NoOpFunctor_TESObjectREFR();

void atexit_RefrAudioUtils_RefrLoopingSoundMap()
{
    BSTScatterTableBase_KillTable_TESObjectREFR(RefrAudioUtils_RefrLoopingSoundMap_at_8, BSTScatterTableKernel_NoOpFunctor_TESObjectREFR, 1);
    BSTScatterTableKernel_dtor_TESObjectREFR(RefrAudioUtils_RefrLoopingSoundMap_at_8);
}
}   // namespace ns_atexit_RefrAudioUtils_RefrLoopingSoundMap

// @f4 0x142b69b60
namespace ns_atexit_VirtualLocation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VirtualLocation;
void BGSDefaultObject_dtor(void *object);

void atexit_VirtualLocation() { BGSDefaultObject_dtor(&VirtualLocation); }
}   // namespace ns_atexit_VirtualLocation

// @f4 0x142b69b70
namespace ns_atexit_WNPC_Caravan_KW {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WNPC_Caravan_KW_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WNPC_Caravan_KW() { BGSDefaultObject_dtor(&WNPC_Caravan_KW_2); }
}   // namespace ns_atexit_WNPC_Caravan_KW

// @f4 0x142b69b80
namespace ns_atexit_WNPC_Command_KW {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WNPC_Command_KW;
void BGSDefaultObject_dtor(void *object);

void atexit_WNPC_Command_KW() { BGSDefaultObject_dtor(&WNPC_Command_KW); }
}   // namespace ns_atexit_WNPC_Command_KW

// @f4 0x142b69b90
namespace ns_atexit_WNPC_Move_KW {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WNPC_Move_KW_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WNPC_Move_KW() { BGSDefaultObject_dtor(&WNPC_Move_KW_2); }
}   // namespace ns_atexit_WNPC_Move_KW

// @f4 0x142b69ba0
namespace ns_atexit_WorkShopObject_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkShopObject_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkShopObject_DO() { BGSDefaultObject_dtor(&WorkShopObject_DO_2); }
}   // namespace ns_atexit_WorkShopObject_DO

// @f4 0x142b69bb0
namespace ns_atexit_WorkshopAssignCaravan_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAssignCaravan_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopAssignCaravan_DO() { BGSDefaultObject_dtor(&WorkshopAssignCaravan_DO_2); }
}   // namespace ns_atexit_WorkshopAssignCaravan_DO

// @f4 0x142b69bc0
namespace ns_atexit_WorkshopAssignHome_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAssignHome_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopAssignHome_DO() { BGSDefaultObject_dtor(&WorkshopAssignHome_DO_2); }
}   // namespace ns_atexit_WorkshopAssignHome_DO

// @f4 0x142b69bd0
namespace ns_atexit_WorkshopLocalLeaderPerk_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopLocalLeaderPerk_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopLocalLeaderPerk_DO() { BGSDefaultObject_dtor(&WorkshopLocalLeaderPerk_DO_2); }
}   // namespace ns_atexit_WorkshopLocalLeaderPerk_DO

// @f4 0x142b69be0
namespace ns_atexit_bDogmeatDropNonCarryItem {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "bDogmeatDropNonCarryItem" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bDogmeatDropNonCarryItem_2;

void SettingDestructor_bDogmeatDropNonCarryItem()
{
    bDogmeatDropNonCarryItem_2 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&bDogmeatDropNonCarryItem_2);

    Setting_dtor(&bDogmeatDropNonCarryItem_2);
}
}   // namespace ns_atexit_bDogmeatDropNonCarryItem

// @f4 0x142b69ce0
namespace ns_atexit_cWaterfallCollisionNodeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char cWaterfallCollisionNodeName;
void BSFixedString_dtor(void *object);

void atexit_cWaterfallCollisionNodeName() { BSFixedString_dtor(&cWaterfallCollisionNodeName); }
}   // namespace ns_atexit_cWaterfallCollisionNodeName

// @f4 0x142b69cf0
namespace ns_atexit_Activation_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_TESObjectREFR(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_TESObjectREFR;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_TESObjectREFR;
extern ElementArray evtSource_pSinksA_pBuffer_TESObjectREFR;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_TESObjectREFR(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_Activation_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_TESObjectREFR);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_TESObjectREFR);
    DestroyArray(&evtSource_pSinksA_pBuffer_TESObjectREFR);
}
}   // namespace ns_atexit_Activation_anonymous_namespace_QEventSource_evtSource

// @f4 0x142b69de0
namespace ns_atexit_fDefaultWaterfallCurrentVelocity {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDefaultWaterfallCurrentVelocity:HAVOK".
extern SettingT<INISettingCollection> fDefaultWaterfallCurrentVelocity_2;

// Exit-time destructor of the INI setting "fDefaultWaterfallCurrentVelocity:HAVOK".  src: STRING "fDefaultWaterfallCurrentVelocity:HAVOK" (the setting's key)
void DestroyINISetting_fDefaultWaterfallCurrentVelocity_HAVOK()
{
    fDefaultWaterfallCurrentVelocity_2.~SettingT();
}
}   // namespace ns_atexit_fDefaultWaterfallCurrentVelocity

// @f4 0x142b6a220
namespace ns_atexit_sReferenceFactory {
extern const unsigned char TESObjectREFRFactory_vftable[];
extern unsigned __int64 sReferenceFactory_TESObjectREFR;

void __cdecl IFormFactory_UnregisterFormFactory(unsigned __int8 flag);
void __fastcall IFormFactory_dtor(unsigned __int64* obj);

// Dynamic atexit destructor for sReferenceFactory // src: PDB 1.10.155
void __cdecl atexit_sReferenceFactory(void)
{
	sReferenceFactory_TESObjectREFR = (unsigned __int64)TESObjectREFRFactory_vftable;
	IFormFactory_UnregisterFormFactory(0x40);
	IFormFactory_dtor(&sReferenceFactory_TESObjectREFR);
}
}   // namespace ns_atexit_sReferenceFactory

// @f4 0x142b6a250
namespace ns_atexit_TESObjectREFR_GetBiped_spanim {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
struct Shared {
    long references;  // 00
};
extern Shared* spanim_TESObjectREFR;
void BipedAnim_dtor(Shared* object);

// Drops the reference held at 0x1459d7570; on the last one destroys the object (BipedAnim_dtor) and frees it on the engine heap.
void atexit_TESObjectREFR_GetBiped_spanim()
{
    Shared* object = spanim_TESObjectREFR;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        BipedAnim_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_atexit_TESObjectREFR_GetBiped_spanim

// @f4 0x142b6a2b0
namespace ns_atexit_TESObjectREFR_LoadControllerManager_tempNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tempNameSC_TESObjectREFR;
void BSFixedString_dtor(void *object);

void atexit_TESObjectREFR_LoadControllerManager_tempNameSC() { BSFixedString_dtor(&tempNameSC_TESObjectREFR); }
}   // namespace ns_atexit_TESObjectREFR_LoadControllerManager_tempNameSC

// @f4 0x142b6a2c0
namespace ns_atexit_uiDefaultReferenceSoundFadeTimeMS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uiDefaultReferenceSoundFadeTimeMS:Audio".
extern SettingT<INISettingCollection> uiDefaultReferenceSoundFadeTimeMS_2;

// Exit-time destructor of the INI setting "uiDefaultReferenceSoundFadeTimeMS:Audio".  src: STRING "uiDefaultReferenceSoundFadeTimeMS:Audio" (the setting's key)
void DestroyINISetting_uiDefaultReferenceSoundFadeTimeMS_Audio()
{
    uiDefaultReferenceSoundFadeTimeMS_2.~SettingT();
}
}   // namespace ns_atexit_uiDefaultReferenceSoundFadeTimeMS

// @f4 0x142b6a300
namespace ns_atexit_uiParentedMarkerSoundFadeTimeMS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uiParentedMarkerSoundFadeTimeMS:Audio".
extern SettingT<INISettingCollection> uiParentedMarkerSoundFadeTimeMS_2;

// Exit-time destructor of the INI setting "uiParentedMarkerSoundFadeTimeMS:Audio".  src: STRING "uiParentedMarkerSoundFadeTimeMS:Audio" (the setting's key)
void DestroyINISetting_uiParentedMarkerSoundFadeTimeMS_Audio()
{
    uiParentedMarkerSoundFadeTimeMS_2.~SettingT();
}
}   // namespace ns_atexit_uiParentedMarkerSoundFadeTimeMS
