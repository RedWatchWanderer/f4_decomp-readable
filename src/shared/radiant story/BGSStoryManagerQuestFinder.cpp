// Functions of shared/radiant story/BGSStoryManagerQuestFinder in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/ScatterEntry.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSStoryManagerQuestNode.h"
#include "types/PeriodicUpdateTimer.h"
#include "types/TESConditionItem.h"
#include "types/BGSStoryManagerTreeForm.h"
#include "types/BGSStoryManagerEventNode.h"
#include "types/ScrapHeap.h"
#include "types/BGSStoryManager.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "BSScrapArray.h"
#include "BSTArray.inl"
#include "BSTScatterTable.h"
#include "BSTSet.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x1407f23a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryManagerQuestFinder_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryManagerQuestFinder_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_3917b636_operator_call

// @f4 0x1407f23f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManagerQuestFinder_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryManagerQuestFinder_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_4b841932_operator_call

// @f4 0x1407f2440  shared/radiant story/BGSStoryManagerQuestFinder.cpp:36
namespace ns_BGSStoryManagerQuestFinder_VisitBranchNode {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    TESFileArray* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

class BGSStoryManagerBranchNode;
class TESQuest;
class BGSStoryManagerNodeBase;
class BGSStoryManagerTreeForm;

struct ConditionCheckParams {
    TESObjectREFR *pActionRef;
    TESObjectREFR *pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent *pScopeEvent;
    void *rest[10];
    ConditionCheckParams(TESObjectREFR *a, TESObjectREFR *b, const TESForm *c);
};

class TESCondition {
public:
    bool IsTrue(ConditionCheckParams &aParamData) const;
    TESConditionItem* pHead;
};

template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    T &operator[](unsigned i) { return ((T *)allocator.data)[i]; }
};

class BGSStoryManagerTreeVisitor {
public:
    enum VisitControl { Stop = 0, TimedOut = 1, Continue = 2 };
    virtual ~BGSStoryManagerTreeVisitor();
    virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode) = 0;
    virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode &aNode, bool abCanReset) = 0;
    virtual VisitControl VisitQuest(TESQuest &aQuest) = 0;
    virtual void Revert() = 0;
    PeriodicUpdateTimer *timer;
    int currentCursorDepth;
    BGSStoryManagerQuestNode *lastQuestParent;
    BSTArray<BGSStoryManagerTreeForm *> cursorAncestry;
    unsigned queryID;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
    virtual unsigned QChildCount() const;
    virtual BGSStoryManagerTreeForm *GetChild(unsigned aIndex) const;
    virtual TESCondition *QConditions() = 0;
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) = 0;
    unsigned lastVisitorID;
};

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    virtual unsigned GetQuestsStarted() const = 0;
    BGSStoryManagerBranchNode *parent;
    BGSStoryManagerNodeBase *prevSibling;
    unsigned maxQuests;
    unsigned flags;
    TESCondition conditions;
};

class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
public:
    BSTArray<BGSStoryManagerNodeBase *> Children;
};

class BGSStoryManager {
public:
    enum LOG_ENTRY_TYPE { kEntry3 = 3, kEntry4 = 4 };
    void AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent *apEvent, BGSStoryManagerTreeForm *apForm, BGSStoryManagerNodeBase *apParentForm, bool abConsumedEvent, float afTimePassed, float afTimeUntilReset);
};

namespace BSRandom {
int Int(int aMin, int aMax);
}

extern TESObjectREFR *pPlayer;
extern BGSStoryManager *BSTSingletonSDMBase_pinstanceS_BGSStoryManager;

class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode);
    unsigned uiEventID;
    const BGSStoryEvent *pEvent;
};

// src: PC_PDB_2019 0x1407f2440
BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerQuestFinder::VisitBranchNode(BGSStoryManagerBranchNode &aNode) {
    VisitControl eret = Continue;
    if (currentCursorDepth >= 0) {
        BGSStoryManagerTreeForm *cursor = cursorAncestry[currentCursorDepth--];
        eret = cursor->AcceptVisitor(*this);
    }
    if (eret == Continue) {
        ConditionCheckParams paramdata(pPlayer, pPlayer, 0);
        paramdata.pScopeEvent = pEvent;
        unsigned maxQuests;
        if (aNode.QConditions()->IsTrue(paramdata) &&
            ((maxQuests = aNode.maxQuests) == 0 || aNode.GetQuestsStarted() < maxQuests)) {
            BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(BGSStoryManager::kEntry3, pEvent, &aNode, aNode.parent, false, 0.0f, 0.0f);
            unsigned count = aNode.Children.count.size;
            if (aNode.flags & 1) {
                unsigned remaining = count;
                for (unsigned i = 0; i < count; ++i) {
                    BGSStoryManagerNodeBase *child = aNode.Children[i];
                    if (child->lastVisitorID == queryID || child->IsDeleted())
                        --remaining;
                }

                while (eret == Continue && remaining) {
                    int pick = BSRandom::Int(0, remaining);
                    for (unsigned i = 0; i < count; ++i) {
                        BGSStoryManagerNodeBase *child = aNode.Children[i];
                        if (child->lastVisitorID != queryID && !child->IsDeleted()) {
                            if (pick == 0) {
                                eret = child->AcceptVisitor(*this);
                                --remaining;
                                break;
                            }
                            --pick;
                        }
                    }
                }
            } else {
                unsigned i = 0;
                do {
                    if (i >= count)
                        break;
                    BGSStoryManagerNodeBase *child = aNode.Children[i];
                    if (child->lastVisitorID != queryID && !child->IsDeleted())
                        eret = child->AcceptVisitor(*this);
                    ++i;
                } while (eret == Continue);
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(BGSStoryManager::kEntry4, pEvent, &aNode, aNode.parent, false, 0.0f, 0.0f);
        }
    }
    if (eret != TimedOut)
        aNode.lastVisitorID = queryID;
    return eret;
}
}   // namespace ns_BGSStoryManagerQuestFinder_VisitBranchNode

// @f4 0x1407f3270  shared/radiant story/BGSStoryManagerQuestFinder.cpp:402
namespace ns_BGSStoryManagerQuestFinder_VisitQuest {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESQuest;
class BGSStoryManagerBranchNode;

namespace BGSMod {
namespace Template {
class Item;
}  // namespace Template
}  // namespace BGSMod

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSScrapArray<TESQuest*>.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown_QuestArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    TESQuest** Data() const { return static_cast<TESQuest**>(pBuffer); }

    void Add(TESQuest* const& item)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESQuest*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        TESQuest** slot = Data() + index;
        if (slot) {
            *slot = item;
        }
    }
};


// A BSTArray<BGSStoryManagerTreeForm*> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_TreeFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BGSStoryManagerTreeForm*>::Add<TESQuest*>.  src: f4decomp_symbols.json
    uint32_t BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Add_TESQuest(TESQuest* item);

    BGSStoryManagerTreeForm** Data() const { return static_cast<BGSStoryManagerTreeForm**>(data); }

    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

// The parameters of a condition check.  src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apScopeForm);

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// A list of conditions.  src: PC_PDB_2019 TESCondition
class TESCondition {
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    TESConditionItem* pHead;
};



// A node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerNodeBase
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    uint32_t iMaxQuests;
    uint32_t iFlags;
    TESCondition Conditions;
};

// A branch node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerBranchNode
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
};

// A quest node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerQuestNode
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
};

// A quest.  src: PC_PDB_2019 TESQuest
class TESQuest : public BGSStoryManagerTreeForm {
public:
    bool FillAliases(const BGSStoryEvent* apEvent, PeriodicUpdateTimer* apTimer, bool* apbTimedOut);

    uint64_t unk028;
    uint64_t strFullName_StringData_pData;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t pAliasesA_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t pAliasedLocMap_pTerminator;
    uint64_t unk0a8;
    uint64_t pAliasedLocMap_pTable;
    uint64_t hAliasedHandlesA_pBuffer;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t AliasAccessLock;
    uint64_t pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal;
    uint64_t cSWFFile_pData;
    uint64_t data;
    uint64_t unk0f8;
    uint64_t m_listStages_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t m_listObjectives_pBuffer;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t StageTable_pTableA;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t ObjectiveTable_pTableA;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t AliasesTable_pTableA;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t objConditions_pHead;
    TESCondition StoryManagerConditions;
};

// The story manager.  src: PC_PDB_2019 BGSStoryManager
class BGSStoryManager {
public:
    enum LOG_ENTRY_TYPE {
    };

    void AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent* apEvent, BGSStoryManagerTreeForm* apForm, BGSStoryManagerNodeBase* apNode, bool abFlag, float afValue1, float afValue2);
};

// A visitor of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerTreeVisitor
class BGSStoryManagerTreeVisitor {
public:
    enum VisitControl {
        Stop = 0,
        TimedOut = 1,
        Continue = 2
    };

    virtual ~BGSStoryManagerTreeVisitor();
    virtual VisitControl VisitQuest(TESQuest& aQuest) = 0;

    PeriodicUpdateTimer* pTimer;
    int iCurrentCursorDepth;
    BGSStoryManagerQuestNode* pLastQuestParent;
    Unknown_TreeFormArray CursorAncestry;
    uint32_t iQueryID;
};

// Finds the quests an event starts.  src: PC_PDB_2019 BGSStoryManagerQuestFinder
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    virtual VisitControl VisitQuest(TESQuest& aQuest);

    uint32_t uiEventID;
    const BGSStoryEvent* pEvent;
    Unknown_QuestArray* pFoundQuestA;
    bool bSharedEvent;
    bool bStillLooking;
};

extern TESObjectREFR* pPlayer;
extern BGSStoryManager* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
extern TESQuest* TESQuest_pCurrPartialQuest;

// Tests a quest against the event and fills its aliases; records the quest when it can start.  src: PC_PDB_2019 0x1407f3270
BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerQuestFinder::VisitQuest(TESQuest& aQuest)
{
    VisitControl result = Continue;
    ConditionCheckParams paramdata(pPlayer, pPlayer, nullptr);
    paramdata.pScopeEvent = pEvent;
    if (iCurrentCursorDepth < 0 && !aQuest.StoryManagerConditions.IsTrue(paramdata)) {
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(::BGSStoryManager::LOG_ENTRY_FAILEDCONDITIONSONQUEST), pEvent, &aQuest, pLastQuestParent, false, 0.0f, 0.0f);
    } else {
        bool btimedout = false;
        if (aQuest.FillAliases(pEvent, pTimer, &btimedout)) {
            pFoundQuestA->Add(&aQuest);
            BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(::BGSStoryManager::LOG_ENTRY_STARTEDQUEST), pEvent, &aQuest, pLastQuestParent, (pLastQuestParent->iFlags & 0x20000) == 0, 0.0f, 0.0f);
            result = Stop;
        } else if (btimedout) {
            BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(::BGSStoryManager::LOG_ENTRY_TIMEDOUTFILLINGALIASESONQUEST), pEvent, &aQuest, pLastQuestParent, false, 0.0f, 0.0f);
            Unknown_TreeFormArray& ancestry = CursorAncestry;
            ancestry.Clear();
            iCurrentCursorDepth = -1;
            if (&aQuest == TESQuest_pCurrPartialQuest) {
                iCurrentCursorDepth = 0;
                ancestry.BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Add_TESQuest(&aQuest);
            }
            for (BGSStoryManagerNodeBase* pitem = pLastQuestParent; pitem && pitem->cFormType != SMEN_ID; pitem = pitem->pParent) {
                ++iCurrentCursorDepth;
                Unknown_HeapFunctor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &ancestry;
                uint32_t index = ancestry.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), ancestry.capacity, sizeof(BGSStoryManagerTreeForm*));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != (uint32_t)-1) {
                    BGSStoryManagerTreeForm** slot = ancestry.Data() + index;
                    if (slot) {
                        *slot = pitem;
                    }
                }
            }
            result = TimedOut;
        } else {
            BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(::BGSStoryManager::LOG_ENTRY_FAILEDTOFILLALIASESONQUEST), pEvent, &aQuest, pLastQuestParent, false, 0.0f, 0.0f);
        }
    }
    aQuest.iLastVisitorID = iQueryID;
    return result;
}
}   // namespace ns_BGSStoryManagerQuestFinder_VisitQuest

// @f4 0x1407f34f0  shared/radiant story/BGSStoryManagerQuestFinder.cpp:490
namespace ns_BGSStoryManagerQuestFinder_Revert {
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry> struct BSTScatterTableHeapAllocator {};
struct BSTSetKeyValuePolicy {};
class BGSRegisteredStoryEvent;
class TESQuest;
template <class T> class BSScrapArray;

template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Minimum>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
};

template <class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);
};

template <class Key, class Value, class Storage> struct StoryTableKernel {
    typedef BSTScatterTableKernel<
        BSTScatterTableTraits<Key, Value, Storage, BSTScatterTableDefaultHashPolicy<Key>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, Storage>>, 8>>
        Type;
};

template <class Entry> struct StoryTable {
    unsigned char allocatorState[12];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const Entry* endOfChain;
    unsigned char allocatorPadding[8];
    Entry* entries;

    void ResetFreeEntries() {
        freeCount = capacity;
        nextFree = capacity;
    }
};

struct StartedQuestEntry {
    union {
        BGSStoryManagerQuestNode* node;
        const BGSRegisteredStoryEvent* noOpKey;
    };
    union {
        unsigned int startedCount;
        BGSStoryManagerEventNode* noOpValue;
    };
    StartedQuestEntry* next;

    void Discard() const {
        // The shared no-op only takes references; it does not read the entry payload.
        StoryTableKernel<const BGSRegisteredStoryEvent*, BGSStoryManagerEventNode*,
                         BSTScatterTableDefaultKVStorage>::Type::NoOpFunctor(noOpKey, noOpValue);
    }
};

struct FailedQuestEntry {
    TESQuest* quest;
    FailedQuestEntry* next;

    void Discard() const {
        StoryTableKernel<TESQuest*, TESQuest*, BSTSetKeyValuePolicy>::Type::NoOpFunctor(quest, quest);
    }
};

struct StoryTraversalStack : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSStoryManagerTreeVisitor {
public:
    virtual void Revert();

protected:
    void ResetVisitCount() { visitCount = 0; }

    BGSStoryManagerTreeForm* root;
    int traversalIndex;
    BGSStoryManagerTreeForm* currentNode;
    StoryTraversalStack traversalStack;
    unsigned int visitCount;
};

class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    virtual void Revert();

private:
    unsigned int uiEventID;
    const BGSStoryEvent* pEvent;
    BSScrapArray<TESQuest*>* pFoundQuestA;
    bool bSharedEvent;
    bool bStillLooking;
    StoryTable<StartedQuestEntry> NumQuestsStarted;
    StoryTable<FailedQuestEntry> KnownFailures;
};

// src: PC_PDB_2019 0x1407f34f0
void BGSStoryManagerQuestFinder::Revert() {
    traversalIndex = -1;
    uiEventID = 0;
    pEvent = nullptr;
    pFoundQuestA = nullptr;
    bSharedEvent = false;
    bStillLooking = false;
    root = nullptr;
    currentNode = nullptr;
    traversalStack.Clear();
    StartedQuestEntry* started = NumQuestsStarted.entries;
    if (started) {
        for (unsigned int remaining = NumQuestsStarted.capacity; remaining; ++started) {
            --remaining;
            if (started->next) {
                started->Discard();
                started->next = nullptr;
            }
        }
    } else {
        NumQuestsStarted.capacity = 0;
    }
    NumQuestsStarted.ResetFreeEntries();

    FailedQuestEntry* failed = KnownFailures.entries;
    if (failed) {
        for (unsigned int remaining = KnownFailures.capacity; remaining; ++failed) {
            --remaining;
            if (failed->next) {
                failed->Discard();
                failed->next = nullptr;
            }
        }
    } else {
        KnownFailures.capacity = 0;
    }
    KnownFailures.ResetFreeEntries();
    ResetVisitCount();
}
}   // namespace ns_BGSStoryManagerQuestFinder_Revert

// @f4 0x1407f35f0  shared/tesforms/character/BGSBaseAlias.h:166
struct BGSBaseAlias {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void UpdateFromExternalAlias() = 0;
};

// BGSStoryManagerQuestFinder_lambda_e37ddb7f_operator_call: notify the optional object, then report success.
int BGSStoryManagerQuestFinder_lambda_e37ddb7f_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias) apAlias->UpdateFromExternalAlias();
    return 1;
}

// @f4 0x1407f3620  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSStoryManagerQuestFinder_lambda_e37ddb7f_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1407f3660  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryManagerQuestFinder_lambda_d637b4e9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryManagerQuestFinder_lambda_d637b4e9_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_d637b4e9_operator_call

// @f4 0x1407f36e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryManagerQuestFinder_lambda_c6f99800_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryManagerQuestFinder_lambda_c6f99800_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_c6f99800_operator_call

// @f4 0x1407f3770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManagerQuestFinder_lambda_dd5dc2e4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSStoryManagerQuestFinder_lambda_dd5dc2e4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_dd5dc2e4_operator_call

// @f4 0x1407f3790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManagerQuestFinder_lambda_dd5dc2e4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSStoryManagerQuestFinder_lambda_dd5dc2e4_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_dd5dc2e4_helper_func_cdecl

// @f4 0x1407f37e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManagerQuestFinder_lambda_a67ec6ab_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryManagerQuestFinder_lambda_a67ec6ab_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_a67ec6ab_operator_call

// @f4 0x1407f3830  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryManagerQuestFinder_lambda_a67ec6ab_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1407f3890  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSStoryManagerTreeForm {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSStoryManagerTreeForm(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t iindex = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (iindex != uint32_t(-1))
        new (static_cast<void**>(array->data) + iindex) void*(aP0);
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSStoryManagerTreeForm

// @f4 0x1407f38f0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Add_TESQuest {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Add_TESQuest(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t iindex = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (iindex != uint32_t(-1))
        new (static_cast<void**>(array->data) + iindex) void*(aP0);
    return iindex;
}
}   // namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Add_TESQuest

// @f4 0x1407f3950  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSStoryManagerQuestNode_BGSStoryManagerQuestFinder: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSStoryManagerQuestNode_BGSStoryManagerQuestFinder(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x1407f3970  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSStoryManagerQuestNode_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSStoryManagerQuestNode_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSStoryManagerQuestNode_BSIntToType

// @f4 0x1407f3990  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESQuest_BGSStoryManagerQuestFinder: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESQuest_BGSStoryManagerQuestFinder(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x1407f39b0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESQuest_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESQuest_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_TESQuest_BSIntToType

// @f4 0x1407f3a30  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSStoryManagerTreeForm(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<TESQuest*,BGSStoryManagerTreeForm*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1407f3a80  bscore/bstarrayalg.h:220
namespace ns_Find_TESQuest_BSTArrayHeapAllocator_BGSStoryManagerTreeForm {
struct BSTArray_TESQuest_ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_TESQuest_BSTArrayHeapAllocator_BGSStoryManagerTreeForm(BSTArray_TESQuest_ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuest_BSTArrayHeapAllocator_BGSStoryManagerTreeForm

// @f4 0x1407f3ad0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableEntry*, unsigned int, BGSStoryManagerQuestNode* const&, unsigned int&) const;

// @f4 0x1407f3ba0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int
{
    uint64_t Key;
    uint32_t Value;
    BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* pTerminator;
};

extern BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* BSTScatterTableKernel_GetNewEntry_BGSStoryManagerQuestNode(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* entry, const uint64_t* key, const uint32_t* value, BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* next)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* start, const uint64_t* key)
{
    BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* phead = &apTable[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Construct(phead, aKey, aValue, table->pTerminator);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* pentry = BSTScatterTableKernel_GetNewEntry_BGSStoryManagerQuestNode(table, apTable);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_BGSStoryManagerQuestNode_ptr_unsigned_int* pcoll = &apTable[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Construct(pentry, aKey, aValue, phead->pNext);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Construct(phead, aKey, aValue, table->pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor

// @f4 0x1407f3d10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint64_t& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESQuest_BSTSetKeyValuePolicy(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESQuest_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Item, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x1407f3e40  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableBase::SetAtImpl(BGSStoryManagerQuestNode* const&, const unsigned int&, BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1407f3ed0  bscore/BSTScatterTable.h:1058
template bool BSTSet<TESQuest*>::TableBase::SetAtImpl(TESQuest* const&, TESQuest* const&, BSTSet<TESQuest*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1407f4000  bscore/BSTArray.inl:602
template unsigned int BSTArray<TESQuest*, BSScrapArrayAllocator>::Add(TESQuest*&&);

// @f4 0x1407f4070  bscore/BSTArray.inl:731
template unsigned int BSTArray<BGSStoryManagerTreeForm*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1407f40b0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BGSStoryManagerQuestNode*, unsigned int, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode*, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1407f4100  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<TESQuest*, TESQuest*, BSTSetKeyValuePolicy>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest*, TESQuest*, BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;

// @f4 0x1407f4200  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableEntry* BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableEntry*, unsigned int, BGSStoryManagerQuestNode* const&) const;

// @f4 0x1407f42b0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableBase::GetAtImpl(BGSStoryManagerQuestNode* const&, unsigned int&) const;

// @f4 0x1407f4350  bscore/BSTScatterTable.h:1133
template bool BSTSet<TESQuest*>::TableBase::GetAtImpl(TESQuest* const&, TESQuest*&) const;

// @f4 0x1407f43f0  bscore/bstset.h:68
template bool BSTSet<TESQuest*>::SetBase::GetIsElement(TESQuest* const&) const;

// @f4 0x1407f4480  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableEntry* BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableEntry*);

// @f4 0x1407f44e0  bscore/BSTScatterTable.h:236
template BSTSet<TESQuest*>::TableEntry* BSTSet<TESQuest*>::TableKernel::GetNewEntry(BSTSet<TESQuest*>::TableEntry*);

// @f4 0x1407f4530  shared/radiant story/BGSStoryManagerQuestNode.h:41
float BGSStoryManagerQuestNode_GetQuestHoursUntilReset();

float BGSStoryManagerQuestNode_GetQuestDaysUntilReset()
{
    return BGSStoryManagerQuestNode_GetQuestHoursUntilReset() * 0.041666668f;
}

// @f4 0x1407f4550  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode*>::Hash(BGSStoryManagerQuestNode* const&) const;

// @f4 0x1407f4570  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<TESQuest*>::Hash(TESQuest* const&) const;

// @f4 0x1407f4710  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableBase::Rehash();

// @f4 0x1407f4820  bscore/BSTScatterTable.h:916
template void BSTSet<TESQuest*>::TableBase::Rehash();

// @f4 0x1407f4940  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableEntry*);

// @f4 0x1407f4a90  bscore/BSTScatterTable.h:370
template bool BSTSet<TESQuest*>::TableKernel::SetAt(BSTSet<TESQuest*>::TableEntry*, unsigned int, BSTSet<TESQuest*>::TableEntry*);

// @f4 0x1407f4c30  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode(HashMap* map);
template bool BSTDefaultScatterTable<BGSStoryManagerQuestNode*, unsigned int>::TableBase::SetAtImpl(BGSStoryManagerQuestNode* const&, const unsigned int&);

// @f4 0x1407f4cc0  bscore/BSTScatterTable.h:1077
template bool BSTSet<TESQuest*>::TableBase::SetAtImpl(TESQuest* const&, TESQuest* const&);

// @f4 0x142a6b2d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSStoryManagerQuestFinder {
extern float DEG_1_BGSStoryManagerQuestFinder;
extern float DEG_15_BGSStoryManagerQuestFinder;

// Derives one global setting from another at startup.
void init_DEG_15_BGSStoryManagerQuestFinder()
{
    DEG_15_BGSStoryManagerQuestFinder = DEG_1_BGSStoryManagerQuestFinder * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSStoryManagerQuestFinder

// @f4 0x142a6b2f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSStoryManagerQuestFinder {
extern float DEG_TO_RAD_BGSStoryManagerQuestFinder;
extern float DEG_1_BGSStoryManagerQuestFinder;

void init_DEG_1_BGSStoryManagerQuestFinder()
{
    DEG_1_BGSStoryManagerQuestFinder = DEG_TO_RAD_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_DEG_1_BGSStoryManagerQuestFinder

// @f4 0x142a6b310  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSStoryManagerQuestFinder[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStoryManagerQuestFinder()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSStoryManagerQuestFinder, 0);
}

// @f4 0x142a6b320  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStoryManagerQuestFinder {
extern float fHk2BSScaleSC_BGSStoryManagerQuestFinder;
extern float fBS2HkScaleSC_BGSStoryManagerQuestFinder;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSStoryManagerQuestFinder()
{
    fBS2HkScaleSC_BGSStoryManagerQuestFinder = 1.0f / fHk2BSScaleSC_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStoryManagerQuestFinder

// @f4 0x142a6b340  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStoryManagerQuestFinder {
extern float DEG_15_BGSStoryManagerQuestFinder;
extern float fMaxAngleToConsiderForwardC_BGSStoryManagerQuestFinder;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStoryManagerQuestFinder()
{
    fMaxAngleToConsiderForwardC_BGSStoryManagerQuestFinder = DEG_15_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStoryManagerQuestFinder

// @f4 0x142a6b360  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSStoryManagerQuestFinder {
extern float DEG_1_BGSStoryManagerQuestFinder;
extern float fSmallAngleS_BGSStoryManagerQuestFinder;

void init_Movement_Constants_fSmallAngleS_BGSStoryManagerQuestFinder()
{
    fSmallAngleS_BGSStoryManagerQuestFinder = DEG_1_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSStoryManagerQuestFinder

// @f4 0x142a6b380  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSStoryManagerQuestFinder;
extern float fSmallAngleSpeedS_BGSStoryManagerQuestFinder;

void init_Movement_Constants_fSmallAngleSpeedS_BGSStoryManagerQuestFinder()
{
    fSmallAngleSpeedS_BGSStoryManagerQuestFinder = DEG_1_BGSStoryManagerQuestFinder;
}

// @f4 0x142a6b3a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStoryManagerQuestFinder {
extern float fBS2HkScaleSC_BGSStoryManagerQuestFinder;
extern float vBS2HkScaleSC_BGSStoryManagerQuestFinder;
extern float vBS2HkScaleSC_m128_f32_1_BGSStoryManagerQuestFinder;
extern float vBS2HkScaleSC_m128_f32_2_BGSStoryManagerQuestFinder;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSStoryManagerQuestFinder()
{
    vBS2HkScaleSC_BGSStoryManagerQuestFinder = fBS2HkScaleSC_BGSStoryManagerQuestFinder;
    vBS2HkScaleSC_m128_f32_1_BGSStoryManagerQuestFinder = fBS2HkScaleSC_BGSStoryManagerQuestFinder;
    vBS2HkScaleSC_m128_f32_2_BGSStoryManagerQuestFinder = fBS2HkScaleSC_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStoryManagerQuestFinder

// @f4 0x142a6b3d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStoryManagerQuestFinder {
extern float fHk2BSScaleSC_BGSStoryManagerQuestFinder;
extern float vHk2BSScaleSC_BGSStoryManagerQuestFinder;
extern float vHk2BSScaleSC_m128_f32_1_BGSStoryManagerQuestFinder;
extern float vHk2BSScaleSC_m128_f32_2_BGSStoryManagerQuestFinder;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSStoryManagerQuestFinder()
{
    vHk2BSScaleSC_BGSStoryManagerQuestFinder = fHk2BSScaleSC_BGSStoryManagerQuestFinder;
    vHk2BSScaleSC_m128_f32_1_BGSStoryManagerQuestFinder = fHk2BSScaleSC_BGSStoryManagerQuestFinder;
    vHk2BSScaleSC_m128_f32_2_BGSStoryManagerQuestFinder = fHk2BSScaleSC_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStoryManagerQuestFinder

// @f4 0x142bc20c0
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct HandleEntry
{
    HandleReference* reference;
    uint64_t generation;
};

const int32_t HandleCapacity = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[HandleCapacity];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryManagerQuestFinder()
{
    int32_t index = HandleCapacity - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + HandleCapacity;
    for (; index >= 0; --index)
    {
        HandleReference* reference = (--entry)->reference;
        if (reference)
            reference->Release();
    }
}
