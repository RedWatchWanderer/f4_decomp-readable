// Functions of shared/extradata/BGSObjectInstanceExtra in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "types/BGSKeyword.h"

// @f4 0x14003e510  shared/extradata/BGSObjectInstanceExtra.cpp:771
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* apAllocator) throw();   // BSScrapArrayAllocator::Deallocate; Q14: nothrow

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { if (this->data) { BSScrapArrayAllocator_Deallocate(this); size = 0; } }
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    uint32_t GetIndex(const T& aItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (((T*)this->data)[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

enum KeywordType { KT_NONE = 0, KT_COMPONENT_TECH_LEVEL = 1, KT_ATTACH_POINT = 2 };
BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausIndex);   // BGSKeyword::GetTypedKeywordByIndex
TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);                       // TESForm::GetFormByNumericID

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace BSCRC32 { void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t auiSeed); }

namespace BGSMod { namespace Attachment {
class Mod : public TESForm
{
public:
    uint64_t unk20, strFullName, unk30, unk38, unk40, unk48, cModel, pTexturesA, pMaterialsA, pAddonsA, unk70, pSwapForm, unk80, pBuffer, unk90, unk98, AttachParents_pArray, unka8, FilterKeywords_pArray, unkb8;
    uint16_t pAttachPoint;   // c0
};
} }

class BGSAttachParentArray
{
public:
    bool GetParentGroup(BGSKeyword* apKeyword, BSScrapArray<BGSKeyword*>& arGroup) const throw();   // Q14: nothrow
};

template <class T, class A, class U>
bool RemoveFirstEqual(BSTArray<T, A>& arArray, const U& arItem) throw();   // Q14: nothrow

class BGSObjectInstanceExtra
{
public:
    uint32_t RemoveMod(const BGSMod::Attachment::Mod* apMod, uint8_t aucIndex);
    struct Data
    {
        uint32_t uiObjectID;   // 00
        uint8_t ucIndex;     // 04
    };
};

struct ParentEntry
{
    BGSKeyword* Key;                 // 00
    BGSAttachParentArray* Value;     // 08
    ParentEntry* pNext;               // 10
};

struct ParentMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;   // 0c
    uint32_t uiFree;       // 10
    uint32_t uiLastFree;       // 14
    ParentEntry* pTerminator;   // 18
    uint64_t pThreadScrapHeap;
    ParentEntry* pTable;    // 28

    bool GetValue(BGSKeyword* const& arKey, BGSAttachParentArray*& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, (uint64_t)arKey, 0);
        ParentEntry* pFound = 0;
        if (pTable)
        {
            ParentEntry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey) { pFound = pEntry; break; }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->Value;
        return bFound;
    }
};

namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

struct RemoveLambda
{
    BSTArray<const BGSKeyword*, BSScrapArrayAllocator>* parentA;   // 00
    BGSObjectInstanceExtra* __this;    // 08
    uint32_t* removed;               // 10
    bool* bcheckagain;                      // 18
    ParentMap* ownermap;              // 20

    BSContainer::ForEachResult BGSObjectInstanceExtra_lambda_77bb5691_operator_call(const BGSObjectInstanceExtra::Data& arData) const;
};

// src: PC_PDB_2019 0x14003e510
BSContainer::ForEachResult RemoveLambda::BGSObjectInstanceExtra_lambda_77bb5691_operator_call(const BGSObjectInstanceExtra::Data& arData) const
{
    TESForm* pForm = TESForm_GetFormByNumericID(arData.uiObjectID);
    if (pForm && pForm->cFormType == OMOD_ID && !(bool)((pForm->iFormFlags >> 7) & 1))
    {
        BGSMod::Attachment::Mod* pMod = (BGSMod::Attachment::Mod*)pForm;
        BGSKeyword* pKeyword = BGSKeyword_GetTypedKeywordByIndex(KT_ATTACH_POINT, pMod->pAttachPoint);
        if (pKeyword)
        {
            uint32_t uiIndex = parentA->GetIndex(pKeyword);
            if (uiIndex != 0xFFFFFFFF)
            {
                parentA->Remove(uiIndex, 1);
                BGSAttachParentArray* pParent;
                if (ownermap->GetValue(pKeyword, pParent) && pParent)
                {
                    BSScrapArray<BGSKeyword*> groupA;
                    if (pParent->GetParentGroup(pKeyword, groupA))
                    {
                        for (uint32_t i = 0; i < groupA.size; ++i)
                            RemoveFirstEqual(*parentA, groupA[i]);
                    }
                }
            }
            else
            {
                __this->RemoveMod(pMod, arData.ucIndex);
                ++*removed;
                *bcheckagain = true;
            }
        }
    }
    return *bcheckagain ? BSContainer::Stop : BSContainer::Continue;
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
