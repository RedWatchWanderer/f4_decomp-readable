#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "TESForm.h"
#include "shared/BGSLocalizedString.h"
#include "types/TESFullName.h"
#include "types/BGSDialogueBranch.h"
#include "types/TESTopicInfo.h"
#include "types/DIALOGUE_DATA.h"
#include "MemoryManager.h"

inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete[](void* ptr)
{
    MemoryManager::Instance().Deallocate(ptr, false);
}

class TESFileArray;

class BSStringPool { public: class Entry; };
class BSFixedStringCS { BSStringPool::Entry* pData; };

class TESQuest;
class BGSKeyword;

class TESTopic : public TESForm, public TESFullName
{
    class InfoTree;
    DIALOGUE_DATA m_Data;
    unsigned m_uiPriorityAndJournalIndex;
    BGSDialogueBranch* pOwnerBranch;
    TESQuest* pOwnerQuest;
    BGSKeyword* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    InfoTree* pInfoTree;
    unsigned uiNumTopicInfos;
    unsigned uiTopicInfoAllocSize;

    void Compact(bool abForceReallocate);
};

// src: PC_PDB_2019 0x14061bf50
void TESTopic::Compact(bool abForceReallocate)
{
    const unsigned invalidIndex = ~0u;
    unsigned firstFree = invalidIndex;
    unsigned uiactiveInfoCount = 0;
    for (unsigned i = 0; i < uiNumTopicInfos && firstFree == invalidIndex; ++i)
    {
        if (!pTopicInfosA[i])
            firstFree = i;
        else
            ++uiactiveInfoCount;
    }
    if (firstFree != invalidIndex)
    {
        for (unsigned i = firstFree + 1; i < uiNumTopicInfos; ++i)
        {
            TESTopicInfo* info = pTopicInfosA[i];
            if (info)
            {
                pTopicInfosA[firstFree++] = info;
                ++uiactiveInfoCount;
            }
        }
        uiNumTopicInfos = uiactiveInfoCount;
        abForceReallocate |= uiactiveInfoCount <= uiTopicInfoAllocSize / 2;
    }
    if (abForceReallocate && uiactiveInfoCount < uiTopicInfoAllocSize)
    {
        uiTopicInfoAllocSize = uiactiveInfoCount;
        TESTopicInfo** pnewInfoA = 0;
        if (uiactiveInfoCount)
        {
            pnewInfoA = new TESTopicInfo*[uiactiveInfoCount];
            for (unsigned i = 0; i < uiactiveInfoCount; ++i)
                pnewInfoA[i] = pTopicInfosA[i];
        }
        delete[] pTopicInfosA;
        pTopicInfosA = pnewInfoA;
    }
}
