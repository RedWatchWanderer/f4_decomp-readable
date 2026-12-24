// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include <Windows.h>

// @f4 0x1400d9040
namespace ns_BSTObjectArena_ClearFront_ExtraDataObjects {
extern "C" {
void BSFixedString_dtor(uint8_t* entry);
void BSTObjectArena_RemoveHeadPage_ExtraDataObjects(void* queue, uint8_t recycleBlock);
}

// src: reasoned name from removing the front entry and advancing the block cursor.
void PopFrontEntry(void* queue, uint8_t recycleBlock)
{
    uint8_t* const state = static_cast<uint8_t*>(queue);
    uint8_t*& front = *reinterpret_cast<uint8_t**>(state + 0x28);

    BSFixedString_dtor(front);

    uint8_t* block = *reinterpret_cast<uint8_t**>(state);
    front += 0x18;
    if (front >= block + 0x300)
        BSTObjectArena_RemoveHeadPage_ExtraDataObjects(queue, recycleBlock);

    --*reinterpret_cast<uint32_t*>(state + 0x30);
}
}   // namespace ns_BSTObjectArena_ClearFront_ExtraDataObjects

// @f4 0x1400d9100
namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects {
void BSFixedString_ctor_void(void* member);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems_ExtraDataObjects(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
        {
            BSFixedString_ctor_void(&entry->unk00);
            BSFixedString_ctor_void(&entry->unk08);
        }
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects

// @f4 0x1400d9150
namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_2 {
struct PointerTripleEntry {
  PointerTripleEntry() : first(0), second(0), third(0) {}
  void *first;
  void *second;
  void *third;
};

// src: reasoned construction of a range of empty three-pointer entries.
void ConstructPointerTripleRange(PointerTripleEntry *const *storage,
                                  uint32_t first, uint32_t count) {
  PointerTripleEntry *entry = *storage + first;
  if (count) {
    uint64_t remaining = count;
    do {
      new (entry) PointerTripleEntry();
      ++entry;
    } while (--remaining);
  }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_2

// @f4 0x1400d9190
namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_3 {
// BSTArray_ConstructDefaultItems_ExtraDataObjects_3: fills a run of slots of an array of object pointers with empty pointers, building each in place. The
// pointer and the array are private stand-ins in own words.

struct ObjectPointer
{
    ObjectPointer() : object(0) {}

    void* object;
};

struct PointerArray
{
    void BSTArray_ConstructDefaultItems_ExtraDataObjects_3(uint32_t start, uint32_t count);

    ObjectPointer* entries;
};

void PointerArray::BSTArray_ConstructDefaultItems_ExtraDataObjects_3(uint32_t start, uint32_t count)
{
    ObjectPointer* slot = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        new (&slot[i]) ObjectPointer();
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_3

// @f4 0x1400d91c0
namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_4 {
// src: reasoned name
void ClearArrayElements16(void* storage, uint32_t first, uint32_t count)
{
    if (*static_cast<uint32_t*>(storage) & 0x80000000u) {
        storage = static_cast<unsigned char*>(storage) + 8;
    } else {
        storage = *reinterpret_cast<void**>(
            static_cast<unsigned char*>(storage) + 8);
    }

    uint64_t* element = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uintptr_t>(storage) + static_cast<uintptr_t>(first) * 16);
    if (count != 0) {
        size_t remaining = count;
        do {
            if (element) {
                element[0] = 0;
                element[1] = 0;
            }
            element += 2;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_4

// @f4 0x1400d9200
namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_5 {
struct Entry
{
    void* primaryData;
    uint32_t primaryFlags;
    uint32_t primarySize;
    void* primaryAllocation;
    void* secondaryData;
    uint32_t secondaryFlags;
    uint32_t secondarySize;
    void* secondaryAllocation;
    void* tertiaryData;
    uint32_t tertiaryFlags;
    uint32_t tertiarySize;
    void* tertiaryAllocation;
    void* tertiaryInlineStorage;
    uint32_t state;
    uint32_t entryFlags;
    void* handleStorage;
    void* owner;
    uint16_t index;
    bool active;
};

struct EntryArray
{
    uint32_t storageFlags;
    uint32_t size;
    union
    {
        Entry* heapEntries;
        Entry inlineEntries[1];
    };
};

Entry* SubGraphData_ctor_void(Entry* entry);

void BSTArray_ConstructDefaultItems_ExtraDataObjects_5(EntryArray* array, uint32_t start, uint32_t count)
{
    Entry* entries = array->storageFlags & 0x80000000u ? array->inlineEntries : array->heapEntries;
    Entry* entry = entries + start;
    if (count == 0)
        return;

    for (size_t remaining = count; remaining != 0; --remaining, ++entry)
    {
        if (entry)
            SubGraphData_ctor_void(entry);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_5

// @f4 0x1400d9260
namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_6 {
struct SmallItem;

void SubgraphHandle_ctor_void(SmallItem* item) throw();

// Eight-byte element initialised by SubgraphHandle_ctor_void.
struct SmallItem
{
    SmallItem() { SubgraphHandle_ctor_void(this); }

    uint64_t value;
};

// Items kept inline while the top bit of the header is set, else on the heap.
struct SmallItemArray
{
    uint32_t header;
    uint32_t pad04;
    union
    {
        uint64_t inlineStorage[1];  // 0x08 (raw storage for inline items)
        SmallItem* heapItems;      // 0x08
    };

    SmallItem* data() { return (header & 0x80000000) ? reinterpret_cast<SmallItem*>(inlineStorage) : heapItems; }

    void BSTArray_ConstructDefaultItems_ExtraDataObjects_6(uint32_t index, uint32_t count);
};

// Default-constructs count items starting at index.
void SmallItemArray::BSTArray_ConstructDefaultItems_ExtraDataObjects_6(uint32_t index, uint32_t count)
{
    SmallItem* item = &data()[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        new (item) SmallItem;
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_6

// @f4 0x1400d92c0
namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_7 {
struct Element
{
    uint32_t flags;         // 0x00
    char pad04[0x14];
    BSTArrayBase base;      // 0x18
    char pad1c[4];
};

void BSTArrayBase_ctor(BSTArrayBase* base);

struct ElementArray
{
    Element* data;

    void BSTArray_ConstructDefaultItems_ExtraDataObjects_7(uint32_t index, uint32_t count);
};

void ElementArray::BSTArray_ConstructDefaultItems_ExtraDataObjects_7(uint32_t index, uint32_t count)
{
    Element* e = &data[index];
    for (uint32_t i = 0; i < count; ++i, ++e)
    {
        if (e)
        {
            e->flags = 0x80000000;
            BSTArrayBase_ctor(&e->base);
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraDataObjects_7

// @f4 0x1400d9310
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructDefaultItems {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
    void BSFixedString_ctor_void();

    uint8_t bytes[8];
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSFixedStringArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BSFixedString_ctor_void();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1400d9390
namespace ns_BSTScatterTableKernel_ConstructEntry_ExtraDataObjects {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_ExtraDataObjects(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_ExtraDataObjects

// @f4 0x1400d9400
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Deallocate

// @f4 0x1400d9410
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Deallocate

// @f4 0x1400d9420
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ExtraDataObjects {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_ExtraDataObjects(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ExtraDataObjects

// @f4 0x1400d9460
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ExtraDataObjects_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_ExtraDataObjects_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ExtraDataObjects_2

// @f4 0x1400d94b0
namespace ns_BGSLoadGameSubBuffer_DeleteBuffer {
struct Object
{
    void* link;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSLoadGameSubBuffer_DeleteBuffer(Object* object)
{
    void* link = object->link;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, link, NULL);
    object->link = NULL;
}
}   // namespace ns_BGSLoadGameSubBuffer_DeleteBuffer

// @f4 0x1400d9500
namespace ns_BGSSaveLoadBuffer_DeleteBuffer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSSaveLoadBuffer_DeleteBuffer(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace ns_BGSSaveLoadBuffer_DeleteBuffer

// @f4 0x1400d95b0
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_DestructItems {
void BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400d95c0
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400d95d0
namespace ns_BSTArray_DestructItems_ExtraDataObjects {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ExtraDataObjects()
{
}
}   // namespace ns_BSTArray_DestructItems_ExtraDataObjects

// @f4 0x1400d95e0
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_MarkerUsedData_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400d95f0
namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_DestructItems()
{
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_DestructItems

// @f4 0x1400d9600
namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_DestructItems

// @f4 0x1400d9650
namespace ns_BSTArray_DestructItems_ExtraDataObjects_2 {
// src: reasoned name. Destroys a run of 0x20-byte BSTSmallArray elements (small-buffer allocator: the top bit of the
// capacity word marks inline storage) held in an outer array: frees each heap block, clears the size and runs the
// BSTArrayBase destructor.

// src: RTTI (BSTSmallArrayHeapAllocator)
struct SmallArrayAllocator
{
    void BSTSmallArrayHeapAllocatorCore_Deallocate();                 // Deallocate

    void* GetData() { return (capacityAndFlags & 0x80000000) ? (void*)&inlineData : heapData; }

    uint32_t capacityAndFlags;           // 00
    union {
        void* heapData;                  // 08
        char inlineData[0x10];           // 08
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();   // ~BSTArrayBase

struct SmallArray : SmallArrayAllocator
{
    ~SmallArray()
    {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSTArrayBase base;                   // 18
};

struct SmallArrayArray
{
    void DestroyItems(uint32_t index, uint32_t count);

    SmallArray* data;
};

void SmallArrayArray::DestroyItems(uint32_t index, uint32_t count)
{
    SmallArray* item = data + index;
    for (uint32_t i = 0; i < count; ++i) {
        item->~SmallArray();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_ExtraDataObjects_2

// @f4 0x1400d97d0
namespace ns_MagicCaster_FinishCastImpl {
class MagicCaster;

// src: RTTI slot 8. FinishCastImpl is inferred from the corresponding casting hooks.
extern "C" void MagicCaster_FinishCastImpl(MagicCaster*)
{
}
}   // namespace ns_MagicCaster_FinishCastImpl

// @f4 0x1400d97e0
namespace ns_BSFadeNode_ForceFadeOut {
// An engine object whose flag word is stored at offset 0x108.  The two bits
// touched here are the only state this function changes.
struct FlagHolder {
    char pad[0x108];
    uint64_t flags;

    void setFlags();
};

// Flip the two flags: clear bit 15, set bit 38.
void FlagHolder::setFlags() {
    flags &= ~(1ULL << 15);
    flags |= (1ULL << 38);
}
}   // namespace ns_BSFadeNode_ForceFadeOut

// @f4 0x1400d9800
namespace ns_IAnimationGraphManagerHolder_GetAnimationGraphManager {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void IAnimationGraphManagerHolder_GetAnimationGraphManager(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetAnimationGraphManager

// @f4 0x1400d9810
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_GetAt {
// BSTArray_DismemberedLimb_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_DismemberedLimb_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_DismemberedLimb_BSTArrayHeapAllocator_GetAt(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_GetAt

// @f4 0x1400d9820
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_GetAt {
// BSTArray_TESPackage_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_TESPackage_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_TESPackage_BSTArrayHeapAllocator_GetAt(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_GetAt

// @f4 0x1400d9830
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_GetAt {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_GetAt(Entry18** apThis, unsigned int auiIndex)
{
	return &(*apThis)[auiIndex];
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_GetAt

// @f4 0x1400d9840
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt {
struct BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt_Entry
{
    uint8_t data[0xc];
};

// Reasoned: element i (12-byte entries at 0x00).
struct BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt_Array
{
    BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt_Entry* BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt(uint32_t index);
    BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt_Entry* data;
};

BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt_Entry* BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt_Array::BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt(uint32_t index)
{
    return &data[index];
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_GetAt

// @f4 0x1400d9850
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_GetAt {
// src: reasoned name (cursor to the value at an index).

struct ValueArray
{
    int32_t* m_pValues;  // 0x00
};

int32_t* BSTArray_AITimeStamp_BSTArrayHeapAllocator_GetAt(ValueArray* self, uint32_t index)
{
    return &self->m_pValues[index];
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_GetAt

// @f4 0x1400d9860
namespace ns_BSTHashMapBase_GetAt_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5(void*);

void BSTHashMapBase_GetAt_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5

// @f4 0x1400d9870
namespace ns_BSTHashMapBase_GetAt_BGSRefAlias_BSTArray_TESPackage_BSTArrayHeapAllocator {
// BSTHashMapBase_GetAt_BGSRefAlias_BSTArray_TESPackage_BSTArrayHeapAllocator: looks a pointer key up in a scatter table (hashed by the pointer shifted right by 3); when it is there,
// copies its value out. Returns whether it was found. The table (a BSTScatterTable with an 8-byte header before its
// fields, field names after CommonLibF4) is a private stand-in until include/ has the type.

struct TableKey;

class PointerScatterTable
{
public:
    struct Entry
    {
        TableKey* key;
        void* value;
        Entry* next;
    };

    bool BSTHashMapBase_GetAt_BGSRefAlias_BSTArray_TESPackage_BSTArrayHeapAllocator(TableKey* const& key, void*& value) const;

    static uint32_t HashKey(TableKey* key) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3); }

    unsigned char unknown000[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown020[8];
    Entry* entries;
};

bool PointerScatterTable::BSTHashMapBase_GetAt_BGSRefAlias_BSTArray_TESPackage_BSTArrayHeapAllocator(TableKey* const& key, void*& value) const
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[HashKey(key) & (capacity - 1)];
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
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSRefAlias_BSTArray_TESPackage_BSTArrayHeapAllocator

// @f4 0x1400d98d0
namespace ns_BSTHashMapBase_GetAt_BGSRefAlias_BGSKeywordForm {
// BSTHashMapBase_GetAt_BGSRefAlias_BGSKeywordForm: looks a pointer key up in a scatter table (hashed by the pointer shifted right by 3); when it is there,
// copies its value out. Returns whether it was found. The table (a BSTScatterTable with an 8-byte header before its
// fields, field names after CommonLibF4) is a private stand-in until include/ has the type.

struct TableKey;

class PointerScatterTable
{
public:
    struct Entry
    {
        TableKey* key;
        void* value;
        Entry* next;
    };

    bool BSTHashMapBase_GetAt_BGSRefAlias_BGSKeywordForm(TableKey* const& key, void*& value) const;

    static uint32_t HashKey(TableKey* key) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3); }

    unsigned char unknown000[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown020[8];
    Entry* entries;
};

bool PointerScatterTable::BSTHashMapBase_GetAt_BGSRefAlias_BGSKeywordForm(TableKey* const& key, void*& value) const
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[HashKey(key) & (capacity - 1)];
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
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSRefAlias_BGSKeywordForm

// @f4 0x1400d9930
namespace ns_BSTHashMapBase_GetAt_BGSRefAlias_BGSOverridePackCollection {
// BSTHashMapBase_GetAt_BGSRefAlias_BGSOverridePackCollection: looks a pointer key up in a scatter table (hashed by the pointer shifted right by 3); when it is there,
// copies its value out. Returns whether it was found. The table (a BSTScatterTable with an 8-byte header before its
// fields, field names after CommonLibF4) is a private stand-in until include/ has the type.

struct TableKey;

class PointerScatterTable
{
public:
    struct Entry
    {
        TableKey* key;
        void* value;
        Entry* next;
    };

    bool BSTHashMapBase_GetAt_BGSRefAlias_BGSOverridePackCollection(TableKey* const& key, void*& value) const;

    static uint32_t HashKey(TableKey* key) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3); }

    unsigned char unknown000[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown020[8];
    Entry* entries;
};

bool PointerScatterTable::BSTHashMapBase_GetAt_BGSRefAlias_BGSOverridePackCollection(TableKey* const& key, void*& value) const
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[HashKey(key) & (capacity - 1)];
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
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSRefAlias_BGSOverridePackCollection

// @f4 0x1400d9990
namespace ns_BSTHashMapBase_GetAt_ExtraDataObjects {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_ExtraDataObjects(void*);

void BSTHashMapBase_GetAt_ExtraDataObjects(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_ExtraDataObjects(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_ExtraDataObjects

// @f4 0x1400d99a0
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_7 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_ExtraDataObjects_6(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_7

// @f4 0x1400d9a00
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_8 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_ExtraDataObjects_7(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_8

// @f4 0x1400d9a60
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_9 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_ExtraDataObjects_8(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_9

// @f4 0x1400d9ac0
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_10 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_ExtraDataObjects_9(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_10

// @f4 0x1400d9b20
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_11 {
// A node of the bucket chain: the key, the value and the next node.
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

// The hash table that owns the bucket array.
struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* end;
    void* unk18;
    HashEntry* buckets;
};

HashEntry* BSTScatterTableKernel_GetAt_ExtraDataObjects_10(HashTable* table, HashEntry* buckets, uint32_t hash, const uint64_t* key)
{
    HashEntry* result = nullptr;
    if (buckets != nullptr) {
        size_t index = (size_t)(table->bucketCount - 1) & hash;
        HashEntry* item = &buckets[index];
        if (item != nullptr && item->next != nullptr) {
            uint64_t wanted = *key;
            do {
                if (item->key == wanted) {
                    result = item;
                    break;
                }
                item = item->next;
            } while (item != nullptr && item != table->end);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_11

// @f4 0x1400d9b80
namespace ns_BSTScatterTableBase_GetAtImpl_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5 {
struct InternedString;
struct CacheValue;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const InternedString* key, uint32_t seed);

struct CacheEntry
{
    const InternedString* key;
    CacheValue* value;
    CacheEntry* next;
};

struct StringCache
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;

    CacheEntry* Find(const InternedString* const& key, uint32_t hash) const
    {
        CacheEntry* result = 0;
        if (entries)
        {
            const size_t index = static_cast<size_t>(capacity - 1) & hash;
            CacheEntry* entry = entries + index;
            if (entry && entry->next)
            {
                const InternedString* requested = key;
                do
                {
                    if (entry->key == requested)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return result;
    }
};

bool BSTScatterTableBase_GetAtImpl_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5(const StringCache* cache, const InternedString* const& key, CacheValue*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    CacheEntry* entry = cache->Find(key, hash);
    bool found = entry != 0 ? true : false;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSMaterialType_BSTSmallArray_BSMagicShaderParticles_5

// @f4 0x1400d9d40
namespace ns_BSTScatterTableBase_GetAtImpl_ExtraDataObjects {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_ExtraDataObjects(void* dst, const void* src);

struct ScatterEntry {  // src: reasoned
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable {  // src: reasoned
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool BSTScatterTableBase_GetAtImpl_ExtraDataObjects(const uint64_t& key, void* outValue) const;  // src: reasoned
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_ExtraDataObjects(const uint64_t& key, void* outValue) const {
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);

    const ScatterEntry* found = nullptr;
    if (entries) {
        const ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool result = (found != nullptr);
    if (result) {
        BSTSmartPointer_operator_assign_ExtraDataObjects(outValue, &found->value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ExtraDataObjects

// @f4 0x1400d9de0
namespace ns_MagicCaster_GetCasterStatsObject {
// Returns zero.
int MagicCaster_GetCasterStatsObject()
{
    return 0;
}
}   // namespace ns_MagicCaster_GetCasterStatsObject

// @f4 0x1400d9df0
namespace ns_ExtraAttachedArrows3D_DataItem_GetClockTicksElapsed {
// src: reasoned — elapsed system ticks since the timer's stored starting tick.
uint64_t ElapsedSystemTicks(const void* timer)
{
    return GetTickCount64() - *reinterpret_cast<const uint64_t*>(
        static_cast<const uint8_t*>(timer) + 8);
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_GetClockTicksElapsed

// @f4 0x1400d9f10
namespace ns_BGSStoryTeller_GetIsQuestStarted {
// True when the pointer is in any of the object's three pointer arrays (+0x58 first, then +0x40, then +0x70).
// Real name unknown.

template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t GetItemIndex(T* item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (((T**)data)[i] == item)
                index = i;
        }
        return index;
    }
};

struct Item;

struct ThreeArrayOwner
{
    bool BGSStoryTeller_GetIsQuestStarted(Item* item);

    char unk00[0x40];
    PointerArray<Item> first;    // 40
    PointerArray<Item> second;   // 58
    PointerArray<Item> third;    // 70
};

bool ThreeArrayOwner::BGSStoryTeller_GetIsQuestStarted(Item* item)
{
    return second.GetItemIndex(item) != (uint32_t)-1 || first.GetItemIndex(item) != (uint32_t)-1 || third.GetItemIndex(item) != (uint32_t)-1;
}
}   // namespace ns_BGSStoryTeller_GetIsQuestStarted

// @f4 0x1400d9fc0
namespace ns_BSSimpleList_TESObjectREFR_GetItem {
void* BSSimpleList_TESObjectREFR_GetItem(void* value)
{
    return value;
}
}   // namespace ns_BSSimpleList_TESObjectREFR_GetItem

// @f4 0x1400d9fd0
namespace ns_ActorState_GetLifeState {
struct Flags
{
	char pad00[0x8];
	unsigned int uiFlags;
};

unsigned int ActorState_GetLifeState(const Flags* apThis)
{
	return (apThis->uiFlags >> 17) & 0xf;
}
}   // namespace ns_ActorState_GetLifeState

// @f4 0x1400d9fe0
namespace ns_MagicCaster_GetMagicNode {
// Returns zero.
int MagicCaster_GetMagicNode()
{
    return 0;
}
}   // namespace ns_MagicCaster_GetMagicNode

// @f4 0x1400d9ff0
namespace ns_BSTScatterTableKernel_GetNewEntry_ExtraDataObjects {
// BSTScatterTableEntry<BGSMaterialType*, BSTSmallArray<BSMagicShaderParticles*,5>*>: one slot of the hash table.
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry {
    void* key;
    void* value;
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* next;
};

// BSTScatterTableKernel for keys BGSMaterialType* and values BSTSmallArray<BSMagicShaderParticles*,5>*: the counts of a hash table.
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* BSTScatterTableKernel_GetNewEntry_ExtraDataObjects(BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5EntryKernel::BSTScatterTableKernel_GetNewEntry_ExtraDataObjects(BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* entries)
{
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ExtraDataObjects
