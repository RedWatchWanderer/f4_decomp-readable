// Functions of shared/tesforms/character/BGSQuestInstanceText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSFixedString.h"

// @f4 0x140574810
namespace ns_BGSQuestInstanceText_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~HeapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ArrayPair {
    uint64_t unk00;
    HeapArray first;
    HeapArray second;

    ~ArrayPair();
};

// src: reasoned name (destructor of an unidentified class that holds two heap arrays)
ArrayPair::~ArrayPair()
{
}
}   // namespace ns_BGSQuestInstanceText_dtor

// @f4 0x140574ee0
namespace ns_BGSQuestInstanceText_AddAlias {
extern __declspec(thread) int32_t etMemContextS_2;

struct AllocContextGuard
{
    int32_t m_iPrev;

    explicit AllocContextGuard(int32_t aiContext)
        : m_iPrev(etMemContextS_2)
    {
        etMemContextS_2 = aiContext;
    }

    ~AllocContextGuard()
    {
        etMemContextS_2 = m_iPrev;
    }
};

class BSFixedString
{
public:
    const char* m_pData;

    const char* QString() const;
};

class TESQuest;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
    uint16_t eFillType;

    bool IsOptional() const
    {
        return ((uiFlags >> 1) & 1) != 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
        {
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        }
    }
};

class BGSQuestInstanceText
{
public:
    struct StringData
    {
        uint32_t uiAliasID;
        uint32_t uiFullNameFormID;
    };

    struct GlobalValueData
    {
        uint64_t m_unk00;
    };

    uint32_t uiID;
    BSTArray<StringData, BSTArrayHeapAllocator> StringDataA;
    BSTArray<GlobalValueData, BSTArrayHeapAllocator> ValueDataA;
    uint16_t usJournalStage;
    uint8_t ucJournalStageItem;

    static uint32_t GetFullNameFormIDForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
    void AddAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
};

// src: PC_PDB_2019 0x140574ee0
void BGSQuestInstanceText::AddAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest)
{
    AllocContextGuard kAllocContext(0x6c);

    StringData data;
    data.uiAliasID = apAlias->uiAliasID;
    data.uiFullNameFormID = GetFullNameFormIDForAlias(apAlias, apQuest);
    if (data.uiFullNameFormID != 0)
    {
        StringDataA.Add(data);
    }
    else if (!apAlias->IsOptional())
    {
        apAlias->AliasName.QString();
    }
}
}   // namespace ns_BGSQuestInstanceText_AddAlias

// @f4 0x140575090
namespace ns_BGSQuestInstanceText_GetFullNameFormIDForAlias {
class TESFile;
class TESQuest;
class HandleManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class BGSLocation : public TESForm
{
};

// The engine's intrusive smart pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template
    // member out of line in every file that uses it, and the caller depends on its body being visible: cl can then see
    // that it keeps no pointer to arSmartPointer, so the caller holds the reference in a register across its calls.
    // The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// A quest alias; only what is read here.  src: PC_PDB_2019 (layout)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(TESQuest* apQuest);
    virtual const BSFixedString& QType() const;

    BSFixedString AliasName;      // 0x08
    TESQuest* pOwningQuest;       // 0x10
    unsigned int uiAliasID;       // 0x18
};

class TESQuest
{
public:
    ObjectRefHandle GetAliasedRef(unsigned int auiAliasID) const;
    BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
};

// The type names of a reference alias and of a reference collection alias.
extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;

// Whether the alias holds references (a reference alias or a reference collection alias).
inline bool IsRefAlias(const BGSBaseAlias* apAlias)
{
    return apAlias && (apAlias->QType().pData == BGSRefAlias_Type.pData || apAlias->QType().pData == BGSRefAlias_CollType.pData);
}

class BGSQuestInstanceText
{
public:
    static unsigned int GetFullNameFormIDForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
    static unsigned int GetFullNameFormIDForRef(const TESObjectREFR& arRef);
};

// src: PC_PDB_2019 0x140575090
// The form ID whose full name stands for an alias: the aliased reference's, or else the aliased location's.
unsigned int BGSQuestInstanceText::GetFullNameFormIDForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest)
{
    unsigned int uiFormID = 0;
    if (IsRefAlias(apAlias))
    {
        ObjectRefHandle hRef = apQuest->GetAliasedRef(apAlias->uiAliasID);
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        if (spRef)
            uiFormID = GetFullNameFormIDForRef(*spRef);
    }
    else
    {
        BGSLocation* pLocation = apQuest->GetAliasedLoc(apAlias->uiAliasID);
        if (pLocation)
            uiFormID = pLocation->iFormID;
    }
    return uiFormID;
}
}   // namespace ns_BGSQuestInstanceText_GetFullNameFormIDForAlias

// @f4 0x140576330
namespace ns_QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias {
class BGSBaseAlias;
class BGSQuestInstanceText;
class MemoryManager;
class TESQuest;
uint32_t QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias(uint8_t *self,uint8_t *a1);
class BGSQuestInstanceText {
public:
    void AddAlias(BGSBaseAlias const *, TESQuest const *);
};
class MemoryManager {
    friend uint32_t QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;
uint64_t BGSQuestInstanceText_ctor(uint8_t *, uint32_t);

inline bool bit_8(uint32_t f) { return (f >> 8) & 1; }

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
uint32_t QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias(uint8_t *self,uint8_t *a1)
{
    uint8_t *this_00;
    uint64_t v2;

    if ((a1 != (uint8_t *)0x0) && (bit_8(*(uint32_t *)(a1 + 0x1c)))) {
        MemoryContextScope ctx0(0x6c);
        if (*(int64_t *)(self + 0x10) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x40, 0, false)));
            v2 = 0;
            *(uint64_t *)(self + 0x10) = (this_00 != (uint8_t *)0x0 ? BGSQuestInstanceText_ctor(this_00,*(uint32_t *)(self + 8)) : v2);
        }
        ((BGSQuestInstanceText *)(*(uint8_t **)(self + 0x10)))->AddAlias((BGSBaseAlias const *)(a1), (TESQuest const *)(*(uint8_t **)self));
    }
    return 1;
}
}   // namespace ns_QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias

// @f4 0x140576400
namespace ns_QuestInstanceDataCollectFunc_operator_call_TESGlobal {
class BGSQuestInstanceText;
class MemoryManager;
class TESGlobal;
uint32_t QuestInstanceDataCollectFunc_operator_call_TESGlobal(uint8_t *self,uint8_t *a1);
class BGSQuestInstanceText {
public:
    void AddGlobal(TESGlobal const *);
};
class MemoryManager {
    friend uint32_t QuestInstanceDataCollectFunc_operator_call_TESGlobal(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;
uint64_t BGSQuestInstanceText_ctor(uint8_t *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
uint32_t QuestInstanceDataCollectFunc_operator_call_TESGlobal(uint8_t *self,uint8_t *a1)
{
    uint8_t *this_00;
    uint64_t v2;

    if (a1 != (uint8_t *)0x0) {
        MemoryContextScope ctx0(0x6c);
        if (*(int64_t *)(self + 0x10) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x40, 0, false)));
            v2 = 0;
            *(uint64_t *)(self + 0x10) = (this_00 != (uint8_t *)0x0 ? BGSQuestInstanceText_ctor(this_00,*(uint32_t *)(self + 8)) : v2);
        }
        ((BGSQuestInstanceText *)(*(uint8_t **)(self + 0x10)))->AddGlobal((TESGlobal const *)(a1));
    }
    return 1;
}
}   // namespace ns_QuestInstanceDataCollectFunc_operator_call_TESGlobal
