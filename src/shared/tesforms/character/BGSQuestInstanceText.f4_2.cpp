// Functions of shared/tesforms/character/BGSQuestInstanceText in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "MemoryManager.h"

// @f4 0x140574be0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSQuestInstanceText_CreateInstanceData {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apEntry) : pEntry(apEntry) {}

    bool operator!=(const BSTArrayConstIterator& arRhs) const { return pEntry != arRhs.pEntry; }
    BSTArrayConstIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    const T& operator*() const { return *pEntry; }

    const T* pEntry;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& arVisitor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = arVisitor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class BGSBaseAlias
{
public:
    char pad00[0x1c];
    unsigned int uiFlags;    // 0x1C
};

class TESGlobal;

class TESQuest
{
public:
    bool HasJournalEntry() const;

    char pad00[0x70];
    BSTArray<BGSBaseAlias*> pAliasesA;    // 0x70
    char pad88[0x2a8 - 0x88];
    BSTArray<TESGlobal*>* pTextGlobalA;   // 0x2A8
};

class BGSQuestInstanceText
{
public:
    struct StringData;
    struct GlobalValueData;

    BGSQuestInstanceText(unsigned int auiID) : uiID(auiID), usJournalStage(0), ucJournalStageItem(0) {}

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    static BGSQuestInstanceText* CreateInstanceData(const TESQuest* apQuest, unsigned int auiInstanceID);
    void AddAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
    void AddGlobal(const TESGlobal* apGlobal);

    unsigned int uiID;
    BSTArray<StringData> StringDataA;
    BSTArray<GlobalValueData> ValueDataA;
    unsigned short usJournalStage;
    unsigned char ucJournalStageItem;
};

// Visits a quest's text aliases and text globals, building the instance text on the first one.  src: symbol map (name)
struct QuestInstanceDataCollectFunc
{
    // @f4-second-body 0x140576330
    BSContainer::ForEachResult operator()(const BGSBaseAlias* apAlias)
    {
        if (apAlias) {
            bool bStoresText = (apAlias->uiFlags >> 8) & 1;    // src: reasoned (flag 0x100: the alias fills quest text)
            if (bStoresText) {
                AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6c), false, 0, 0);
                if (!pInstanceData)
                    pInstanceData = new BGSQuestInstanceText(uiInstanceID);
                pInstanceData->AddAlias(apAlias, pQuest);
            }
        }
        return BSContainer::kContinue;
    }

    // @f4-second-body 0x140576400
    BSContainer::ForEachResult operator()(const TESGlobal* apGlobal)
    {
        if (apGlobal) {
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6c), false, 0, 0);
            if (!pInstanceData)
                pInstanceData = new BGSQuestInstanceText(uiInstanceID);
            pInstanceData->AddGlobal(apGlobal);
        }
        return BSContainer::kContinue;
    }

    const TESQuest* pQuest;                    // src: reasoned
    unsigned int uiInstanceID;                 // src: reasoned
    BGSQuestInstanceText* pInstanceData;       // src: reasoned
};

// src: PC_PDB_2019 0x140574be0
BGSQuestInstanceText* BGSQuestInstanceText::CreateInstanceData(const TESQuest* apQuest, unsigned int auiInstanceID)
{
    QuestInstanceDataCollectFunc kCollect = { apQuest, auiInstanceID, 0 };
    apQuest->pAliasesA.ForEach(kCollect);
    if (apQuest->pTextGlobalA)
        apQuest->pTextGlobalA->ForEach(kCollect);
    if (!kCollect.pInstanceData && apQuest->HasJournalEntry())
        kCollect.pInstanceData = new BGSQuestInstanceText(auiInstanceID);
    return kCollect.pInstanceData;
}
}   // namespace ns_BGSQuestInstanceText_CreateInstanceData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140576af0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InstanceDataParserFunc_GetRelationshipText {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string and its out-of-line members)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

class DynamicMemoryManagementPol;

// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>)
template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    unsigned short usLength;
    unsigned short usBufferLength;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    char cData00[0x1a];
    unsigned char ucFormType;   // 0x1a
};

class TESNPC;

// src: PC_PDB_2019 (Actor::GetNPC)
class Actor
{
public:
    TESNPC* GetNPC() const;
};

// src: PC_PDB_2019 (BGSBaseAlias: its ID at 0x18)
class BGSBaseAlias
{
public:
    char cData00[0x18];
    unsigned int uiAliasID;   // 0x18
};

// src: PC_PDB_2019 (TESQuest::GetAlias)
class TESQuest
{
public:
    BGSBaseAlias* GetAlias(const BSFixedString& arName) const;
};

// src: PC_PDB_2019 (BGSRelationship: the parent NPC at 0x20)
class BGSRelationship
{
public:
    static const BGSRelationship* GetRelationship(const TESNPC* apNPC1, const TESNPC* apNPC2);
    const char* GetParentAssociationLabel() const;
    const char* GetChildAssociationLabel() const;

    char cData00[0x20];
    TESNPC* pParent;   // 0x20
};

extern BSFixedString PlayerLabel_2;   // "Player"
extern Actor* pPlayer_2;          // the player

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T& operator*() const { return *pCurrent; }

        const T* pCurrent;
    };

    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
    }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BGSQuestInstanceText: which form fills each alias at 0x08; field names assumed)
struct BGSQuestInstanceText
{
    struct AliasForm
    {
        unsigned int uiAliasID;
        unsigned int uiFormID;
    };

    char cData00[8];
    BSTArray<AliasForm, BSTArrayHeapAllocator> AliasFormsA;   // 0x08
};

// Finds the entry of an alias.
struct FindAliasFormVisitor
{
    BSContainer::ForEachResult operator()(const BGSQuestInstanceText::AliasForm& arEntry)
    {
        if (arEntry.uiAliasID == uiAliasID)
        {
            pForm = TESForm::GetFormByNumericID(arEntry.uiFormID);
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    unsigned int uiAliasID;
    TESForm* pForm;
};

// src: PC_PDB_2019 (InstanceDataParserFunc: the quest, its instance data, the text being built)
struct InstanceDataParserFunc
{
    const char* GetRelationshipText(const char* apSubTag, const char* apLabel);

    // The NPC a name stands for: the player, or the NPC that fills the quest alias of that name.
    __forceinline void GetNPCForName(const BSFixedString& arName, TESNPC*& arpNPC) const
    {
        if (arName.pData == PlayerLabel_2.pData)
        {
            arpNPC = pPlayer_2->GetNPC();
        }
        else if (pTextData)
        {
            const BGSBaseAlias* pAlias = pQuest->GetAlias(arName);
            if (pAlias)
            {
                FindAliasFormVisitor kFinder = { pAlias->uiAliasID, 0 };
                pTextData->AliasFormsA.ForEach(kFinder);
                if (kFinder.pForm && kFinder.pForm->ucFormType == 0x2d)
                {
                    arpNPC = reinterpret_cast<TESNPC*>(kFinder.pForm);
                }
            }
        }
    }

    const TESQuest* pQuest;                                     // 0x00
    const BGSQuestInstanceText* pTextData;                      // 0x08
    BSStringT<char, -1, DynamicMemoryManagementPol> ValueString;   // 0x10
};

// The label of the relationship between the two NPCs a quest text names (the player or an alias), seen from the first.
// src: PC_PDB_2019 0x140576af0
const char* InstanceDataParserFunc::GetRelationshipText(const char* apSubTag, const char* apLabel)
{
    const char* pLabel = 0;
    TESNPC* pFirst = 0;
    const BSFixedString subtag(apSubTag);
    GetNPCForName(subtag, pFirst);
    TESNPC* pSecond = 0;
    const BSFixedString label(apLabel);
    GetNPCForName(label, pSecond);
    const BGSRelationship* pRelationship = BGSRelationship::GetRelationship(pFirst, pSecond);
    if (pRelationship)
    {
        pLabel = pRelationship->pParent == pFirst ? pRelationship->GetParentAssociationLabel() : pRelationship->GetChildAssociationLabel();
    }
    return pLabel;
}
}   // namespace ns_InstanceDataParserFunc_GetRelationshipText
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
