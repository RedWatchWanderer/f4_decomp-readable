// Functions of shared/radiant story/BGSStoryManagerQuestNode in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <string.h>
#include "BSTArray.inl"

// @f4 0x1407f4de0  shared/radiant story/BGSStoryManagerQuestNode.cpp:36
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

struct BGSStoryManagerQuestNode
{
    uint8_t unk00[0x48];
    EntryArray Children;

    void BGSStoryManagerQuestNode_AddChild(Entry* entry, int position);
};

// Adds the entry once: appended when no position is given, otherwise inserted there.
void BGSStoryManagerQuestNode::BGSStoryManagerQuestNode_AddChild(Entry* apChild, int aiAtIndex)
{
    if (apChild)
    {
        if (Children.Find(apChild) == 0xFFFFFFFF)
        {
            if (aiAtIndex == -1)
                Children.PushBack(apChild);
            else
                Children.BSTArray_TESQuest_BSTArrayHeapAllocator_Insert(aiAtIndex, apChild);
        }
    }
}
}   // namespace ns_BGSStoryManagerQuestNode_AddChild

// @f4 0x1407f7690  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
class TESQuest;
template unsigned int BSTArray<TESQuest*, BSTArrayHeapAllocator>::Add(TESQuest*&&);

// @f4 0x1407f76f0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
class TESQuest;
template unsigned int BSTArray<TESQuest*, BSTArrayHeapAllocator>::Add(TESQuest* const&);

// @f4 0x1407f7750  bscore/BSTArray.inl:731
class TESQuest;
template unsigned int BSTArray<TESQuest*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1407f7df0  bscore/BSTArray.inl:745
class TESQuest;
template bool BSTArray<TESQuest*, BSTArrayHeapAllocator>::Insert(unsigned int, TESQuest* const&);

// @f4 0x1407f7e60  bscore/BSTArray.inl:1024
class TESQuest;
template bool BSTArray<TESQuest*, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
