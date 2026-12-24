// Functions of shared/radiant story/BGSStoryManagerQuestNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <string.h>

// @f4 0x1407f4de0
namespace ns_BGSStoryManagerQuestNode_AddChild {
class Entry;

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Entry** GetData() const { return static_cast<Entry**>(data); }

    uint32_t Find(Entry* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (GetData()[i] == item)
                index = i;
        }
        return index;
    }

    void PushBack(Entry* item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(Entry*));
        if (index != 0xFFFFFFFF)
            new (GetData() + index) Entry*(item);
    }

    void BSTArray_TESQuest_BSTArrayHeapAllocator_Insert(uint32_t index, Entry* const& item);
};

struct EntryOwner
{
    uint8_t unk00[0x48];
    EntryArray entries;

    void BGSStoryManagerQuestNode_AddChild(Entry* entry, int position);
};

// Adds the entry once: appended when no position is given, otherwise inserted there.
void EntryOwner::BGSStoryManagerQuestNode_AddChild(Entry* entry, int position)
{
    if (entry)
    {
        if (entries.Find(entry) == 0xFFFFFFFF)
        {
            if (position == -1)
                entries.PushBack(entry);
            else
                entries.BSTArray_TESQuest_BSTArrayHeapAllocator_Insert(position, entry);
        }
    }
}
}   // namespace ns_BGSStoryManagerQuestNode_AddChild

// @f4 0x1407f7690
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_Add_BGSStoryManagerQuestNode {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_TESQuest_BSTArrayHeapAllocator_Add_BGSStoryManagerQuestNode(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_Add_BGSStoryManagerQuestNode

// @f4 0x1407f76f0
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_Add_BGSStoryManagerQuestNode_2 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESQuest_BSTArrayHeapAllocator_Add_BGSStoryManagerQuestNode_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_Add_BGSStoryManagerQuestNode_2

// @f4 0x1407f7750
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_AddUninitialized {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuest*));
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407f7df0
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_TESQuest_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_Insert

// @f4 0x1407f7e60
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TESQuest_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_TESQuest_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_InsertUninitialized
