// Functions of game/interface/BuildABot in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x1409e8e80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BuildABot_BuildModTree {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiAVObject;
class BSExtraData;
class TESActorBase;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile int iWriterThread;
    volatile int iLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    void* pHead;
    void* pTail;
    void* pPresence;
};

class ExtraDataList
{
public:
    TESActorBase* GetLevCreaOriginalBase() const;

    void* pVTable;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009(); virtual void v010();
    virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020();
    virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025();
    virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030();
    virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039(); virtual void v040();
    virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045();
    virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049(); virtual void v050();
    virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060();
    virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065();
    virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069(); virtual void v070();
    virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079(); virtual void v080();
    virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085();
    virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089(); virtual void v090();
    virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099(); virtual void v100();
    virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105();
    virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110();
    virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120();
    virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125();
    virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130();
    virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual NiAVObject* Get3D() const;

    uint64_t uiPad08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usPad18;
    uint8_t cFormType;
    uint8_t ucPad1b;
    uint32_t uiPad1c;

    bool GetFlag7() const { return (iFormFlags >> 7) & 1; }
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm
        {
        };
    }
}

class BGSObjectInstanceExtra
{
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0xe0 - 0x30];
    TESForm* pObjectReference;
    char padE8[0x100 - 0xe8];
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR
{
public:
    void CastPermanentMagic(bool abForceAdd, bool abInitial);
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSPointerHandle
{
public:
    unsigned int uiHandle;
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline BSTArray() {}
    __forceinline ~BSTArray()
    {
        if (data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    __forceinline void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIdx;
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

typedef BSScrapArray<ModAndIdx> ModAndIdxArray;

struct ModIndexCollector
{
    bool* pbDummy;
    ModAndIdxArray** ppModAndIdxA;
};

struct ModIndexVisitor
{
    ModIndexCollector* pCollector;
};

class BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48_ : public BGSObjectInstanceExtra
{
public:
    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48(ModIndexVisitor& arVisitor);
};

extern BSPointerHandle<TESObjectREFR> BuildABot_hBuildRobot;
extern TESForm* RobotWorkBench_Codsworth_pForm;
extern TESActorBase* RobotWorkBench_Curie_pForm;
extern const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> BuildABot_CodsworthReplacementA;
extern const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> BuildABot_CurieReplacementA;

namespace BuildABot
{
    class ModTreeNode
    {
    public:
        static ModTreeNode* BuildModTree(ModAndIdxArray& arModAndIdxA);
        static bool AddNodesFor3DConnectPoints(ModTreeNode& arRoot, NiAVObject* apRoot3D);
    };

    extern ModTreeNode* BuildABot_pModRootNode;

    bool SwapMods(TESObjectREFR& arRobot, ModAndIdxArray& arModAndIdxA, const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>& arModSwapA);
    void SwapRace(TESObjectREFR& arRobot);
    void UpdateActorModEffects(Actor& arActor);
    void UpdateSelectionExcludedMods();

// src: PC_PDB_2019 0x1409e8e80
void BuildModTree()
{
    BSPointerHandle<TESObjectREFR> hrobot = BuildABot_hBuildRobot;
    NiPointer<TESObjectREFR> sprobot;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hrobot, sprobot);

    BGSObjectInstanceExtra* pinstanceExtra;
    {
        ExtraDataList* plist = sprobot->spExtraList;
        BSAutoReadLock locker(&plist->kExtraRWLock);
        pinstanceExtra = (BGSObjectInstanceExtra*)plist->kExtraData.GetExtraData(0x35);
    }

    if (!BuildABot_pModRootNode && pinstanceExtra)
    {
        ModAndIdxArray modAndIdxA;
        ModAndIdxArray* pmodAndIdxA = &modAndIdxA;
        bool bdummy = false;
        ModIndexCollector collector = { &bdummy, &pmodAndIdxA };
        ModIndexVisitor visitor = { &collector };
        ((BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48_*)pinstanceExtra)->BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48(visitor);

        bool bswapped = false;
        if (RobotWorkBench_Codsworth_pForm && RobotWorkBench_Codsworth_pForm == sprobot->pObjectReference)
            bswapped = SwapMods(*sprobot, modAndIdxA, BuildABot_CodsworthReplacementA);
        else
        {
            TESActorBase* pbase = RobotWorkBench_Curie_pForm;
            if (pbase && pbase == sprobot->spExtraList->GetLevCreaOriginalBase())
                bswapped = SwapMods(*sprobot, modAndIdxA, BuildABot_CurieReplacementA);
        }

        for (int i = (int)modAndIdxA.size - 1; i >= 0; --i)
        {
            const BGSMod::Attachment::Mod* pmod = modAndIdxA[i].first;
            if (pmod && pmod->GetFlag7())
            {
                pinstanceExtra->RemoveMod(pmod, modAndIdxA[i].second);
                modAndIdxA.RemoveAt(i);
            }
        }

        BuildABot_pModRootNode = ModTreeNode::BuildModTree(modAndIdxA);
        if (BuildABot_pModRootNode)
            ModTreeNode::AddNodesFor3DConnectPoints(*BuildABot_pModRootNode, sprobot->Get3D());
        UpdateSelectionExcludedMods();
        if (bswapped)
        {
            SwapRace(*sprobot);
            Actor* pactor = sprobot->cFormType == 0x41 ? (Actor*)(TESObjectREFR*)sprobot : 0;
            if (pactor)
            {
                UpdateActorModEffects(*pactor);
                pactor->CastPermanentMagic(true, true);
            }
        }
    }
}
}
}   // namespace ns_BuildABot_BuildModTree
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409ea780
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BuildABot_UpdateActorModEffects {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject : public TESForm {};
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
bool BaseExtraList_RemoveExtra_u_char(void*, uint8_t);
struct WriteGuard {
    void* held;
    WriteGuard(void* lock) : held(lock) { BSReadWriteLock_LockForWrite(held); }
    ~WriteGuard() { if (held) BSReadWriteLock_UnlockWrite(held); }
};
struct ExtraDataList {
    void remove(uint8_t kind) { WriteGuard guard(lock()); BaseExtraList_RemoveExtra_u_char(entries(), kind); }
    void* entries() { return (uint8_t*)this + 8; }
    void* lock() { return (uint8_t*)this + 0x20; }
};
struct Actor {
    TESBoundObject* object() { return *(TESBoundObject**)((uint8_t*)this + 0xe0); }
    ExtraDataList* extra() { return *(ExtraDataList**)((uint8_t*)this + 0x100); }
};
struct FormList : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};
struct InstanceData {
    FormList* items() { return *(FormList**)((uint8_t*)this + 0x10); }
};
template<class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T* appendSlot() {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (index != 0xffffffffu) {
            T* slot = static_cast<T*>(data) + index;
            return slot;
        }
        return 0;
    }
};
typedef BSScrapArray<TESBoundObject*> ItemArray;
struct Visitor {
    TESForm** item;
    ItemArray* array;
    bool* found;
};
extern uint8_t BuildABot_EquipWeapFirstKeywords_at_8[];
extern uint8_t BuildABot_InitializedAnimation;
extern uint8_t BuildABot_bQueueAnimInit;
extern void* BuildABot_AnimLoadFormBuffer_Buffer_pBuffer;
extern void* BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap;
extern uint32_t BuildABot_AnimLoadFormBuffer_Buffer_uiSize;
extern void* BuildABot_AnimLoadFormBuffer_iBufferSize;
bool BaseExtraList_RemoveExtra_u_char(void*, uint8_t);
InstanceData* ExtraDataList_CreateInstanceData(ExtraDataList*, TESBoundObject*, bool);
InstanceData* ExtraDataList_GetInstanceData(ExtraDataList*);
bool TESContainer_ContainerCanHoldForm(const TESForm*);
void TESObjectREFR_InitLeveledItems(Actor*);
void BuildABot_RemoveInstanceDataEffects(Actor&);
bool BuildABot_DoesEquipWeaponHaveOrderHint(const Actor&);
void BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_5340594c(ItemArray*, Actor**);
void BSTScatterTableBase_ForEachImpl_BuildABot_3(void*, Visitor**);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
void ScrapHeap_Deallocate(void*, void*);

void BuildABot_UpdateActorModEffects(Actor& arRobot) {
    bool hadOrderHint = BuildABot_DoesEquipWeaponHaveOrderHint(arRobot);
    BuildABot_RemoveInstanceDataEffects(arRobot);
    arRobot.extra()->remove(0xba);
    ExtraDataList_CreateInstanceData(arRobot.extra(), arRobot.object(), true);
    TESObjectREFR_InitLeveledItems(&arRobot);
    InstanceData* instance = ExtraDataList_GetInstanceData(arRobot.extra());
    if (!instance || !instance->items()) return;
    FormList* list = instance->items();
    ItemArray forcedInvItemA;
    for (TESForm* item : *list) {
        if (item && TESContainer_ContainerCanHoldForm(item)) {
            bool found = false;
            if (item->cFormType == 0x2b) {
                Visitor visit = { &item, &forcedInvItemA, &found };
                Visitor* visitor = &visit;
                BSTScatterTableBase_ForEachImpl_BuildABot_3(BuildABot_EquipWeapFirstKeywords_at_8, &visitor);
                if (found) continue;
            }
            TESBoundObject** slot = forcedInvItemA.appendSlot();
            if (slot) *slot = static_cast<TESBoundObject*>(item);
        }
    }
    {
        Actor* actor = &arRobot;
        BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_5340594c(&forcedInvItemA, &actor);
    }
    if (hadOrderHint != BuildABot_DoesEquipWeaponHaveOrderHint(arRobot)) {
        BuildABot_bQueueAnimInit = 1;
        ScrapHeap_Deallocate(BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap, BuildABot_AnimLoadFormBuffer_Buffer_pBuffer);
        BuildABot_AnimLoadFormBuffer_Buffer_pBuffer = 0;
        BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap = 0;
        BuildABot_AnimLoadFormBuffer_Buffer_uiSize = 0;
        BuildABot_AnimLoadFormBuffer_iBufferSize = 0;
        BuildABot_InitializedAnimation = 0;
    }
}
}   // namespace ns_BuildABot_UpdateActorModEffects
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409ecab0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_7de3b4a7_operator_call {
// src: PC_PDB_2019 0x1409ecab0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiAVObject;
class BGSObjectInstanceExtra;
namespace BGSMod { namespace Attachment { class Mod; } }

template <class T1, class T2> struct BSTTuple { T1 first; T2 second; };
typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIndex;

namespace BSCRC32
{
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aData, unsigned int auiSeed);
}

class TESObjectREFR : public TESForm
{
public:
    virtual void Unk_04a(); virtual void Unk_04b(); virtual void Unk_04c(); virtual void Unk_04d();
    virtual void Unk_04e(); virtual void Unk_04f(); virtual void Unk_050(); virtual void Unk_051();
    virtual void Unk_052(); virtual void Unk_053(); virtual void Unk_054(); virtual void Unk_055();
    virtual void Unk_056(); virtual void Unk_057(); virtual void Unk_058(); virtual void Unk_059();
    virtual void Unk_05a(); virtual void Unk_05b(); virtual void Unk_05c(); virtual void Unk_05d();
    virtual void Unk_05e(); virtual void Unk_05f(); virtual void Unk_060(); virtual void Unk_061();
    virtual void Unk_062(); virtual void Unk_063(); virtual void Unk_064(); virtual void Unk_065();
    virtual void Unk_066(); virtual void Unk_067(); virtual void Unk_068(); virtual void Unk_069();
    virtual void Unk_06a(); virtual void Unk_06b(); virtual void Unk_06c(); virtual void Unk_06d();
    virtual void Unk_06e(); virtual void Unk_06f(); virtual void Unk_070(); virtual void Unk_071();
    virtual void Unk_072(); virtual void Unk_073(); virtual void Unk_074(); virtual void Unk_075();
    virtual void Unk_076(); virtual void Unk_077(); virtual void Unk_078(); virtual void Unk_079();
    virtual void Unk_07a(); virtual void Unk_07b(); virtual void Unk_07c(); virtual void Unk_07d();
    virtual void Unk_07e(); virtual void Unk_07f(); virtual void Unk_080(); virtual void Unk_081();
    virtual void Unk_082(); virtual void Unk_083(); virtual void Unk_084(); virtual void Unk_085();
    virtual void Unk_086(); virtual void Unk_087(); virtual void Unk_088(); virtual void Unk_089();
    virtual void Unk_08a(); virtual void Unk_08b();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)  src: PC_PDB_2019 0x140405e50
};

template <class T> class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BGSObjectInstanceExtra
{
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char acIndex);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return GetData()[index]; }
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>&, bool);

template <class T, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& array, const Value& value)
{
    uint32_t index = UINT32_MAX;
    for (uint32_t i = 0; i < array.QSize() && index == UINT32_MAX; ++i) {
        if (array[i] == value)
            index = i;
    }
    return index;
}

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        this->InitialReserve(kFunctor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    class iterator
    {
    public:
        iterator(T* ap) : p(ap) {}
        iterator(const iterator& a) : p(a.p) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& a) const { return p != a.p; }
        T* p;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

class BGSKeyword;

namespace BuildABot
{
class ModTreeNode
{
public:
    void SetSelectedMod(const BGSMod::Attachment::Mod* mod)
    {
        uint32_t index = Find(AvailableModA, mod);
        if (index != UINT32_MAX && index != SelectedModIdx) {
            SelectedModIdx = index;
            ClearArray(ChildrenA, true);
            if (AvailableModA[SelectedModIdx])
                RebuildChildArray();
        }
    }
    void RebuildChildArray();

    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    ModTreeNode* pParent;
    const BGSKeyword* pKeyword;
    unsigned int SelectedModIdx;
};

ModTreeNode* FindModTreeNode(ModTreeNode& arRoot, const BGSMod::Attachment::Mod* apMod, unsigned char acIndex);
void CollectModsUnderNode(const ModTreeNode& arNode, BSScrapArray<ModAndIndex>& arMods);
void DetachMod3d(NiAVObject* apObject, BGSObjectInstanceExtra* apExtra, const ModAndIndex& arModAndIdx);
}

struct BSTSetEntry
{
    const BGSMod::Attachment::Mod* key;
    BSTSetEntry* pNext;
};

// BSTSet<const BGSMod::Attachment::Mod*>  src: reasoned
class ModSet
{
public:
    unsigned int Hash(const BGSMod::Attachment::Mod* const& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey, 0);
        return uiHash;
    }

    BSTSetEntry* GetAtImpl(BSTSetEntry* apTable, unsigned int auiHash, const BGSMod::Attachment::Mod* const& akKey) const
    {
        if (apTable) {
            BSTSetEntry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey)
                        return pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEOL);
            }
        }
        return 0;
    }

    bool Contains(const BGSMod::Attachment::Mod* const& akKey) const
    {
        return GetAtImpl(pTable, Hash(akKey), akKey) != 0;
    }

    unsigned __int64 uiUnknown00;    // meaning unknown
    unsigned int uiUnknown08;        // meaning unknown
    unsigned int uiSize;             // 0x0c
    unsigned int uiFree;             // 0x10
    unsigned int uiLastFree;         // 0x14
    BSTSetEntry* pEOL;               // 0x18
    unsigned __int64 uiAllocator;    // 0x20
    BSTSetEntry* pTable;             // 0x28
};

extern ModSet BuildABot_SelectionExcludedMods;
extern BuildABot::ModTreeNode* BuildABot_pModRootNode;

struct lambda_7de3b4a761200dacb87051375312a49a
{
    int operator()(const ModAndIndex& arModAndIdx) const;
    NiPointer<TESObjectREFR>& sprobot;
    BGSObjectInstanceExtra*& pobjectInstanceExtra;
};

int lambda_7de3b4a761200dacb87051375312a49a::operator()(const ModAndIndex& arModAndIdx) const
{
    if (BuildABot_SelectionExcludedMods.Contains(arModAndIdx.first)) {
        BuildABot::ModTreeNode* pnode = BuildABot::FindModTreeNode(*BuildABot_pModRootNode, arModAndIdx.first, arModAndIdx.second);
        if (pnode) {
            BSScrapArray<ModAndIndex> modAndIdxForRemovalA(0x14);
            BuildABot::CollectModsUnderNode(*pnode, modAndIdxForRemovalA);
            for (auto& rModAndIdx : modAndIdxForRemovalA) {
                BuildABot::DetachMod3d(sprobot->Get3D(), pobjectInstanceExtra, rModAndIdx);
                if (rModAndIdx.first)
                    pobjectInstanceExtra->RemoveMod(rModAndIdx.first, rModAndIdx.second);
            }
            pnode->SetSelectedMod(0);
        }
    }
    return 1;
}
}   // namespace ns_lambda_7de3b4a7_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409ed490
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BuildABot_AttemptRemovedModsAttach {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(uint32_t count) { InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), count, sizeof(T)); }
    ~BSTArray() { Clear(true); }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
    uint32_t QSize() const { return size; }
    uint32_t Find(const T& item) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
            if ((*this)[i] == item)
                index = i;
        }
        return index;
    }
    void Clear(bool freeBuffer)
    {
        if (this->data) {
            if (freeBuffer)
                this->Deallocate();
            size = 0;
        }
    }
    void Remove(uint32_t index)
    {
        if (size == 1) {
            Clear(false);
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& other) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    BSScrapArray(uint32_t count) : BSTArray<T, BSScrapArrayAllocator>(count) {}
};

class BGSKeyword {
public:
    enum KeywordType {
        KEYWORD_ATTACH_POINT = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, uint16_t index);
};

class BGSTypedKeywordValueArray {
public:
    uint32_t QSize() const { return size; }
    uint16_t operator[](uint32_t index) const { return values[index]; }

    uint16_t* values;
    uint32_t size;
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    BGSTypedKeywordValueArray attachParents;
};
}
}

class BGSObjectInstanceExtra {
public:
    void AddMod(const BGSMod::Attachment::Mod& mod, unsigned char attachIndex, unsigned char rank, bool update);
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& items, bool freeBuffer);

namespace BuildABot {
class ModTreeNode {
    ModTreeNode* AddChild(const BGSKeyword& keyword, unsigned char index, bool unk);

public:
    __forceinline void SelectMod(uint32_t index)
    {
        modIndex = index;
        ClearArray(children, true);
        const BGSMod::Attachment::Mod*& selected = mods[modIndex];
        if (selected) {
            if (parent && parent->attachIndex)
                attachIndex = parent->attachIndex;
            const BGSMod::Attachment::Mod* mod = selected;
            if (mod) {
                for (uint32_t i = 0; i < mod->attachParents.QSize(); ++i) {
                    BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KEYWORD_ATTACH_POINT, mod->attachParents[i]);
                    if (keyword)
                        AddChild(*keyword, attachIndex, true);
                }
            }
        }
    }
    uint64_t unk00;
    BSTArray<ModTreeNode*, BSTArrayHeapAllocator> children;
    BSTArray<const BGSMod::Attachment::Mod*, BSTArrayHeapAllocator> mods;
    ModTreeNode* parent;
    uint64_t unk40;
    uint32_t modIndex;
    unsigned char attachIndex;
};

void AttemptRemovedModsAttach(BGSObjectInstanceExtra* apObjectInstanceExtra);

// @f4-second-body 0x1409e9350
inline ModTreeNode* FindModTreeNode(ModTreeNode& node, const BGSMod::Attachment::Mod* mod, unsigned char attachIndex)
{
    ModTreeNode* found = 0;
    if (node.attachIndex == attachIndex && node.mods.Find(mod) != 0xffffffff)
        return &node;
    for (uint32_t i = 0; i < node.children.QSize() && !found; ++i) {
        if (node.children[i])
            found = FindModTreeNode(*node.children[i], mod, attachIndex);
    }
    return found;
}
}

typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIndex;

extern BuildABot::ModTreeNode* BuildABot_pCurrentModNode;
extern BSTArray<ModAndIndex, BSTArrayHeapAllocator> BuildABot_ModAndIdxRemovedFromCurrentNodeA;

// src: PC_PDB_2019 0x1409ed490
void BuildABot::AttemptRemovedModsAttach(BGSObjectInstanceExtra* apObjectInstanceExtra)
{
    if (BuildABot_pCurrentModNode) {
        BSScrapArray<ModAndIndex> tempModAndIdxForRemovalA(BuildABot_ModAndIdxRemovedFromCurrentNodeA.QSize());
        BuildABot_ModAndIdxRemovedFromCurrentNodeA.CopyTo(tempModAndIdxForRemovalA);

        bool attached;
        do {
            attached = false;
            for (uint32_t i = 0; i < tempModAndIdxForRemovalA.QSize() && !attached; ++i) {
                ModTreeNode* root = BuildABot_pCurrentModNode;
                const BGSMod::Attachment::Mod* mod = tempModAndIdxForRemovalA[i].first;
                ModTreeNode* node = FindModTreeNode(*root, mod, tempModAndIdxForRemovalA[i].second);
                if (node && root != node) {
                    attached = true;
                    uint32_t index = node->mods.Find(mod);
                    if (index != 0xffffffff && index != node->modIndex)
                        node->SelectMod(index);
                    if (apObjectInstanceExtra)
                        apObjectInstanceExtra->AddMod(*tempModAndIdxForRemovalA[i].first, tempModAndIdxForRemovalA[i].second, 1, true);
                    tempModAndIdxForRemovalA.Remove(i);
                }
            }
        } while (attached);
    }
}
}   // namespace ns_BuildABot_AttemptRemovedModsAttach
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
