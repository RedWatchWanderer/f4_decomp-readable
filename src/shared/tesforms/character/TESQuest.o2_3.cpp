// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"

// @f4 0x1405eca90
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_UpdateCurrentTargetsUtil_TESQuestTarget_BSScrapArrayAllocator {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESQuestTarget;
class BGSQuestObjective;

// One objective as the player has it: the objective and the quest instance (16 bytes, layout from the 2019 PC symbols).
class BGSInstancedQuestObjective
{
public:
    BGSInstancedQuestObjective(BGSQuestObjective* apObjective, unsigned int auiInstanceID);
    bool operator==(const BGSInstancedQuestObjective& arRhs) const;

    BGSQuestObjective* pObjective;     // 0x0
    unsigned int       uiInstanceID;   // 0x8
};

// Only the members used here are modelled (offsets from the 2019 PC symbols; the flag's name is reasoned).
class TESQuest
{
public:
    bool QCompleted() const { return bCompleted; }

    char          unk000[0x50];
    unsigned int  uiCurrentInstanceID;   // 0x50
    char          unk054[0xA0];
    unsigned short bEnabled : 1;         // 0xF4 (QUEST_DATA flags; the names are reasoned)
    unsigned short bCompleted : 1;
    unsigned short usOtherFlags : 14;
};

namespace
{
// Adds the targets of one objective to the target array (the visitor VisitTargets calls).
template <class T, class A>
struct TargetsUpdater
{
    BSTArray<T, A>*    pTargetArray;   // 0x00
    TESQuest*          pQuest;         // 0x08
    BGSQuestObjective* pObjective;     // 0x10
    bool               bRepath;        // 0x18
};
}

class BGSQuestObjective
{
public:
    // BGSQuestObjective::VisitTargets<TargetsUpdater<TESQuestTarget*, BSScrapArrayAllocator> >
    void VisitTargets(TargetsUpdater<TESQuestTarget*, BSScrapArrayAllocator>& arUpdater);
};

// The array's inline const iterator (a pointer; null for an empty array), with the free begin and end a range-based
// for finds.
template <class T>
class ArrayConstIterator
{
public:
    explicit ArrayConstIterator(const T* apItem) : pItem(apItem) {}
    bool operator!=(const ArrayConstIterator& arRhs) const { return pItem != arRhs.pItem; }
    ArrayConstIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    const T& operator*() const { return *pItem; }

    const T* pItem;
};

template <class T, class A>
inline ArrayConstIterator<T> begin(const BSTArray<T, A>& arArray)
{
    return ArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.QBuffer()));
}

template <class T, class A>
inline ArrayConstIterator<T> end(const BSTArray<T, A>& arArray)
{
    return ArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.QBuffer()) + arArray.size);
}

// Index of the first item equal to the given one, or -1 (the array's inline search).
template <class T, class A>
inline unsigned int FindIndexOf(const BSTArray<T, A>& arArray, const T& arItem)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (static_cast<const T*>(arArray.QBuffer())[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

namespace
{
// Rebuilds the current targets of the objectives the player has in the quest, or clears them once it is completed.
// src: PC_PDB_2019 0x1405eca90
template <class T, class A>
void UpdateCurrentTargetsUtil(BSTArray<T, A>& arTargetArray, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>& arPlayerObjectives, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& arQuestObjectives, TESQuest* apQuest, bool abRepath)
{
    if (apQuest->QCompleted())
    {
        if (arTargetArray.QBuffer())
            arTargetArray.size = 0;
        return;
    }
    for (BGSQuestObjective* pObjective : arQuestObjectives)
    {
        BGSInstancedQuestObjective matchItem(pObjective, apQuest->uiCurrentInstanceID);
        if (FindIndexOf(arPlayerObjectives, matchItem) != 0xFFFFFFFF)
        {
            TargetsUpdater<T, A> updater = { &arTargetArray, apQuest, pObjective, abRepath };
            pObjective->VisitTargets(updater);
        }
    }
}

template void UpdateCurrentTargetsUtil<TESQuestTarget*, BSScrapArrayAllocator>(BSTArray<TESQuestTarget*, BSScrapArrayAllocator>&, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>&, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>&, TESQuest*, bool);
}
}   // namespace ns_UpdateCurrentTargetsUtil_TESQuestTarget_BSScrapArrayAllocator
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405ecbe0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_UpdateCurrentTargetsUtil_TESQuestTarget_BSTArrayHeapAllocator {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESQuestTarget;
class BGSQuestObjective;

// One objective as the player has it: the objective and the quest instance (16 bytes, layout from the 2019 PC symbols).
class BGSInstancedQuestObjective
{
public:
    BGSInstancedQuestObjective(BGSQuestObjective* apObjective, unsigned int auiInstanceID);
    bool operator==(const BGSInstancedQuestObjective& arRhs) const;

    BGSQuestObjective* pObjective;     // 0x0
    unsigned int       uiInstanceID;   // 0x8
};

// Only the members used here are modelled (offsets from the 2019 PC symbols; the flag's name is reasoned).
class TESQuest
{
public:
    bool QCompleted() const { return bCompleted; }

    char          unk000[0x50];
    unsigned int  uiCurrentInstanceID;   // 0x50
    char          unk054[0xA0];
    unsigned short bEnabled : 1;         // 0xF4 (QUEST_DATA flags; the names are reasoned)
    unsigned short bCompleted : 1;
    unsigned short usOtherFlags : 14;
};

namespace
{
// Adds the targets of one objective to the target array (the visitor VisitTargets calls).
template <class T, class A>
struct TargetsUpdater
{
    BSTArray<T, A>*    pTargetArray;   // 0x00
    TESQuest*          pQuest;         // 0x08
    BGSQuestObjective* pObjective;     // 0x10
    bool               bRepath;        // 0x18
};
}

class BGSQuestObjective
{
public:
    // BGSQuestObjective::VisitTargets<TargetsUpdater<TESQuestTarget*, BSTArrayHeapAllocator> >
    void VisitTargets(TargetsUpdater<TESQuestTarget*, BSTArrayHeapAllocator>& arUpdater);
};

// The array's inline const iterator (a pointer; null for an empty array), with the free begin and end a range-based
// for finds.
template <class T>
class ArrayConstIterator
{
public:
    explicit ArrayConstIterator(const T* apItem) : pItem(apItem) {}
    bool operator!=(const ArrayConstIterator& arRhs) const { return pItem != arRhs.pItem; }
    ArrayConstIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    const T& operator*() const { return *pItem; }

    const T* pItem;
};

template <class T, class A>
inline ArrayConstIterator<T> begin(const BSTArray<T, A>& arArray)
{
    return ArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.QBuffer()));
}

template <class T, class A>
inline ArrayConstIterator<T> end(const BSTArray<T, A>& arArray)
{
    return ArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.QBuffer()) + arArray.size);
}

// Index of the first item equal to the given one, or -1 (the array's inline search).
template <class T, class A>
inline unsigned int FindIndexOf(const BSTArray<T, A>& arArray, const T& arItem)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (static_cast<const T*>(arArray.QBuffer())[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

namespace
{
// Rebuilds the current targets of the objectives the player has in the quest, or clears them once it is completed.
// src: PC_PDB_2019 0x1405ecbe0
template <class T, class A>
void UpdateCurrentTargetsUtil(BSTArray<T, A>& arTargetArray, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>& arPlayerObjectives, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& arQuestObjectives, TESQuest* apQuest, bool abRepath)
{
    if (apQuest->QCompleted())
    {
        if (arTargetArray.QBuffer())
            arTargetArray.size = 0;
        return;
    }
    for (BGSQuestObjective* pObjective : arQuestObjectives)
    {
        BGSInstancedQuestObjective matchItem(pObjective, apQuest->uiCurrentInstanceID);
        if (FindIndexOf(arPlayerObjectives, matchItem) != 0xFFFFFFFF)
        {
            TargetsUpdater<T, A> updater = { &arTargetArray, apQuest, pObjective, abRepath };
            pObjective->VisitTargets(updater);
        }
    }
}

template void UpdateCurrentTargetsUtil<TESQuestTarget*, BSTArrayHeapAllocator>(BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>&, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>&, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>&, TESQuest*, bool);
}
}   // namespace ns_UpdateCurrentTargetsUtil_TESQuestTarget_BSTArrayHeapAllocator
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
