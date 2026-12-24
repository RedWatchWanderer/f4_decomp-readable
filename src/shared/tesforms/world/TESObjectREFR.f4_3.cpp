// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x1403edf30
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_UpdateCachedAttractFormFlag {
// Source: disassembly of 0x1403edf30 + shared headers BSTArray.h, BSScrapArray.h, BaseFormComponent.h,
// TESFileContainer.h, BSHandleRefObject.h, BSTEventSink.h, IAnimationGraphManagerHolder.h; layouts of TESForm,
// IKeywordFormBase and TESObjectREFR copied from TESForm.h, IKeywordFormBase.h and TESObjectREFR.h (flag-only, Q5 debt);
// IKeywordFormBase slot 2 named from the map's CollectAllKeywords overrides (TESObjectREFR's vftable slot 2 = 0x1403f6e40).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TBO_InstanceData;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase; flag-only copy of BSTArray_inst.h)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 BSTArray<...,BSScrapArrayAllocator>::BSTArray(unsigned int) (map); body from the disassembly
    BSTArray(uint32_t auiReserve) {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
    // src: PC_PDB_2019 BSTArray<...,BSScrapArrayAllocator>::~BSTArray (map); body from the disassembly
    ~BSTArray() {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }
    // src: reasoned (null when empty, as the disassembly's begin/end test shows)
    T* begin() { return size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()); }
    // src: reasoned (null when empty, as the disassembly's begin/end test shows)
    T* end() { return size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + size; }
};

// src: PC_PDB_2019 BSScrapArray<T>::BSScrapArray(unsigned int) (map)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// shared/formcomponents/tesform.h:263 (flag-only copy of TESForm.h, fields up to the last one used)
class TESForm : public BaseFormComponent {
public:
    void SetInGameFormFlags(unsigned short ausFlags, bool abSet);   // src: PC_PDB_2019 (map 0x1401547a0)

    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
};

// src: PC_PDB_2019 BGSKeyword (TESForm base)
class BGSKeyword : public TESForm {
};

// shared/formcomponents/ikeywordformbase.h:20 (flag-only copy of IKeywordFormBase.h)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8), as IKeywordFormBase.h
    // slot 2 (+0x10): src: PC_PDB_2019 ?CollectAllKeywords@TESObjectREFR@@UEBAXAEAV?$BSScrapArray@PEBVBGSKeyword@@@@PEBVTBO_InstanceData@@@Z (map)
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const;
};

// shared/tesforms/world/tesobjectrefr.h:367 (flag-only copy of TESObjectREFR.h, bases up to the last one used)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase {
public:
    void UpdateCachedAttractFormFlag();
};

// src: reasoned (keyword attract-flag test inlined into 0x1403edf30)
inline bool IsAttractKeyword(const BGSKeyword* apKeyword) {
    return apKeyword && ((unsigned char)(apKeyword->sInGameFormFlags >> 5) & 1);   // Q14: byte-truncated shift, as the disassembly reads it
}

// src: PC_PDB_2019 0x1403edf30
void TESObjectREFR::UpdateCachedAttractFormFlag() {
    bool bAttract = false;
    BSScrapArray<const BGSKeyword*> keywords(32);
    CollectAllKeywords(keywords, 0);
    for (const BGSKeyword* pKeyword : keywords) {
        bAttract |= IsAttractKeyword(pKeyword);   // Q14: |= accumulate chosen for the bytes (sets the game's loop shape)
        if (bAttract)
            break;
    }
    bool bCached = (sInGameFormFlags >> 5) & 1;   // Q14: separate local chosen for the bytes (the game's compare order)
    if (bCached != bAttract)
        SetInGameFormFlags(0x20, bAttract);
}
}   // namespace ns_TESObjectREFR_UpdateCachedAttractFormFlag
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403f72a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_CheckKeywordAttraction {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;
class TBO_InstanceData;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (IKeywordFormBase: CollectAllKeywords in vtable slot 2)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;          // slot 1
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apData) const = 0;   // slot 2
};

// src: PC_PDB_2019 (the form part of a reference up to its IKeywordFormBase base at 0x50: in-game form flags at 0x18)
class TESObjectREFRFormPart
{
public:
    virtual ~TESObjectREFRFormPart();

    // In-game form flag 5: the reference takes part in keyword attraction.
    bool QKeywordAttraction() const { return (sInGameFormFlags >> 5) & 1; }

    char cForm[0x10];
    unsigned short sInGameFormFlags;
    char cBases[0x50 - 0x1a];
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes)
class TESObjectREFR : public TESObjectREFRFormPart, public IKeywordFormBase
{
public:
    const BGSKeyword* CheckKeywordAttraction(const TESObjectREFR& arCheckRef) const;
};

// The lambda of CheckKeywordAttraction: finds a keyword of the reference that attracts the other reference.
struct KeywordAttractionLambda
{
    const TESObjectREFR* pThis;
    const TESObjectREFR& rCheckRef;
    const BGSKeyword*& rpAttractKeyword;
};

void BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_a4994c7e(const BSScrapArray<const BGSKeyword*>& arKeywords, const KeywordAttractionLambda& arLambda);   // BSTArray<const BGSKeyword*,BSScrapArrayAllocator>::ForEach<lambda>

// The keyword of this reference that attracts the other reference, or null.
// src: PC_PDB_2019 0x1403f72a0
const BGSKeyword* TESObjectREFR::CheckKeywordAttraction(const TESObjectREFR& arCheckRef) const
{
    const BGSKeyword* pattractKeyword = 0;
    if (QKeywordAttraction() && arCheckRef.QKeywordAttraction())
    {
        BSScrapArray<const BGSKeyword*> keywordA;
        CollectAllKeywords(keywordA, 0);
        const KeywordAttractionLambda kLambda = { this, arCheckRef, pattractKeyword };
        BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_a4994c7e(keywordA, kLambda);
    }
    return pattractKeyword;
}
}   // namespace ns_TESObjectREFR_CheckKeywordAttraction
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403fac60
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_RemoveAllOutfitItems {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore: the allocated size and whether the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }

    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    BSTSmallArray() {}
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class ExtraDataList;

// src: PC_PDB_2019 (TESBoundObject, a TESForm)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;   // 0x58
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;            // 0x78
};

// src: PC_PDB_2019 (ITEM_REMOVE_REASON)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
};

class TESObjectREFR;

// The lambda RemoveAllOutfitItems passes to the inventory's ForEach: collects the objects that came from the outfit
// (its body is the ForEach instance BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a).
struct lambda_3fa7211a206cbe8713fa76b8db17b899
{
    explicit lambda_3fa7211a206cbe8713fa76b8db17b899(BSScrapArray<TESBoundObject*>& arOutfitItems) : rOutfitItems(arOutfitItems) {}

    BSScrapArray<TESBoundObject*>& rOutfitItems;
};

void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(BSTArray<BGSInventoryItem>& arItems, const lambda_3fa7211a206cbe8713fa76b8db17b899& arFunctor);   // BSTArray<BGSInventoryItem>::ForEach<lambda>

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8; RemoveItem is virtual slot 109, +0x368)
class TESObjectREFR : public TESForm
{
public:
    // What to remove, and where it goes.  src: PC_PDB_2019 (TESObjectREFR::RemoveItemData)
    struct RemoveItemData
    {
        RemoveItemData(TESBoundObject* apObject, int aiNumber) : pObject(apObject), iNumber(aiNumber), eReason(IRR_NONE), pOtherContainer(0), pDropLoc(0), pRotate(0) {}

        BSTSmallArray<ExtraDataList*, 2> stackData;
        TESBoundObject* pObject;
        int iNumber;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3* pDropLoc;
        const NiPoint3* pRotate;
    };

    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);   // slot 109 (+0x368)

    void RemoveAllOutfitItems();

    // Visits the inventory's items under its read lock.
    template <class F>
    void ForEachInventoryItem(const F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(&pList->rwLock);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(pList->data, arFunctor);
        }
    }

    char cOBJ_REFR[0xd8];
    BGSInventoryList* pInventoryList;   // 0xf8
};

// Removes every item of the reference's inventory that came from its outfit.
// src: PC_PDB_2019 0x1403fac60
void TESObjectREFR::RemoveAllOutfitItems()
{
    BSScrapArray<TESBoundObject*> removeItemsA;
    ForEachInventoryItem(lambda_3fa7211a206cbe8713fa76b8db17b899(removeItemsA));
    for (BSScrapArray<TESBoundObject*>::iterator it = removeItemsA.begin(), itEnd = removeItemsA.end(); it != itEnd; ++it)
    {
        RemoveItemData kData(*it, 1);
        RemoveItem(kData);
    }
}
}   // namespace ns_TESObjectREFR_RemoveAllOutfitItems
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403fbb00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("VPAD")
#pragma push_macro("VPAD10")
namespace ns_TESObjectREFR_AddInventoryItem {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)

class Actor;
class ActorEquipManager;
class BGSEquipSlot;
class BGSInventoryList;
class BGSKeyword;
class BSFixedString;
class ExtraDataList;
class TESAmmo;
class TESContainer;
class TESObjectREFR;
class UI;

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned int etMemContextS_2;
struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~BSMemoryContextScope() { etMemContextS_2 = uiPrevious; }
    unsigned int uiPrevious;
};

class TESBoundObject : public TESForm {
public:
    // form flag bit 22, read at two sites here (name by its use: such objects get a unique ID and never stack)
    bool IsUniqueItem() const { return (iFormFlags >> 22) & 1; }
};

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* self); // BSReadWriteLock::LockForWrite (the kit class has no members)
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* self); // BSReadWriteLock::UnlockWrite
struct BSAutoWriteLock {
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }
    BSReadWriteLock* pLock;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull; // the null handle
extern ObjectRefHandle hPlayer_2; // the player's handle

class BaseExtraList {
public:
    bool RemoveExtra(unsigned char acType);
    void* pHead;
    void* pTail;
    void* pFlags;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long uiRefCount;
};

extern void ExtraDataList_dtor(ExtraDataList* self); // the body of ExtraDataList's destructor (not in the PDB mapping)
extern bool ExtraDataList_RemoveOwnership(ExtraDataList* self); // ExtraDataList::RemoveOwnership
// ExtraDataList::SetContainerReferenceHandle. The PDB passes the handle by value; the listing passes the address of a
// temporary, which the kit handle (no copy constructor) gives only through a reference.
extern void ExtraDataList_SetContainerReferenceHandle(ExtraDataList* self, const ObjectRefHandle& ahContRef);

class ExtraDataList {
public:
    ExtraDataList();
    ~ExtraDataList() { ExtraDataList_dtor(this); }
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    void GetUniqueID(unsigned short& ausOutUniqueID, unsigned int& auiOutBaseID) const;
    void SetUniqueID(unsigned short ausUniqueID, unsigned int auiBaseID);
    void CopyList(const ExtraDataList* apCopy);
    TESForm* GetOwner() const;
    ObjectRefHandle GetOriginalReferenceHandle() const;
    TBO_InstanceData* GetInstanceData() const;
    bool RemoveExtra(unsigned char acType)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        return ExtraData.RemoveExtra(acType);
    }
    mutable long uiRefCount; // mutable: a pointer to a const list still counts its references
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arRhs) : pPtr(arRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer() { Release(pPtr); }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
    // out of line in the game (0x1401251b0 for ExtraDataList)
    const BSTSmartPointer& operator=(T* apRhs);
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (arRhs.pPtr != pOld) {
            if (arRhs.pPtr)
                _InterlockedIncrement(&arRhs.pPtr->uiRefCount);
            pPtr = arRhs.pPtr;
            Release(pOld);
        }
        return *this;
    }
    // sets an empty pointer (no old object to release)
    void Assign(T* apRhs)
    {
        if (apRhs) {
            _InterlockedIncrement(&apRhs->uiRefCount);
            pPtr = apRhs;
        }
    }
    void Reset()
    {
        T* pOld = pPtr;
        pPtr = 0;
        Release(pOld);
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer and CreateHandle
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* apPtr);
inline NiPointer<TESObjectREFR> GetSmartPointer(const ObjectRefHandle& aHandle)
{
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, spResult);
    return spResult;
}

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0, uiCount = size; i < uiCount; ++i, ++pItem)
                pItem->~T();
            Deallocate();
            size = 0;
        }
    }
    // The iterator is a one-member class, as in the engine's containers (the listing keeps it in the first
    // callee-saved register, which cl gives a class-typed value before any integer).
    struct iterator {
        T* pItem;
    };
    T* begin()
    {
        T* pItem = static_cast<T*>(data);
        if (!size)
            pItem = 0;
        return pItem;
    }
    T* end()
    {
        T* pItem;
        if (!size)
            pItem = 0;
        else
            pItem = static_cast<T*>(data) + size;
        return pItem;
    }
    template <class Functor> void ForEach(Functor& arFunctor)
    {
        iterator kIter;
        kIter.pItem = begin();
        T* pEnd = end();
        for (; kIter.pItem != pEnd; ++kIter.pItem) {
            if (arFunctor(*kIter.pItem) != BSContainer::Continue)
                break;
        }
    }
};

class ContainerItemExtra {
public:
    ~ContainerItemExtra();
    TESForm* pOwner;
    void* pConditional;
    float fHealthMult;
};
struct KeywordChance {
    BGSKeyword* pKeyword;
    unsigned int uiChance;
};
struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<KeywordChance> KeywordChances;
};
struct CALCED_OBJECT {
    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

class TESLeveledList {
public:
    void CalculateCurrentFormListForRef(TESObjectREFR* apRef, BSScrapArray<CALCED_OBJECT>& arOutCont, bool abLegendary);
};
class TESLevItem : public TESBoundObject {
public:
    char pad_0020[0x48];
    TESLeveledList LeveledList; // 0x68
};
class TESObjectWEAP : public TESBoundObject {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char pad_0010[0x50];
        TESLevItem* pNPCAddAmmoList; // 0x60
        TESAmmo* pAmmo;              // 0x68
    };
    char pad_0020[0x178];
    InstanceData WeaponData; // 0x198
};
class TESObjectBOOK : public TESBoundObject {
public:
    bool Read(TESObjectREFR* apActionRef);
    char pad_0020[0x150];
    unsigned char cFlags; // 0x170
};
// The layout of a heap BSTArray (the kit splits it into an allocator and a count; only the count is read here)
struct ComponentArray {
    void* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize; // 0x10
};
class TESObjectMISC : public TESBoundObject {
public:
    char pad_0020[0x138];
    ComponentArray* pComponents; // 0x158
};

namespace BGSMod {
namespace Template {
    class Items {
    public:
        static bool CreateInstanceDataForObjectAndExtra(TESBoundObject& arObject, ExtraDataList& arExtra,
                                                        const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault);
    };
}
}

// IKeywordFormBase with its second slot typed: the kit header has slot 1 as an unresolved void(); the listing passes a
// keyword and an instance and tests a bool result.
class KeywordFormBaseSlots {
public:
    virtual ~KeywordFormBaseSlots();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};
class BGSKeywordForm : public BaseFormComponent, public KeywordFormBaseSlots {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

namespace InventoryInterface {
struct Handle;
}
extern InventoryInterface::Handle* InventoryInterface_Handle_ctor_BGSInventoryInterface(InventoryInterface::Handle* self, const ObjectRefHandle& ahOwner, TESBoundObject* apObj);
extern void InventoryInterface_Handle_dtor(InventoryInterface::Handle* self);
namespace InventoryInterface {
// Constructor and destructor are not in the PDB mapping; the owner handle is by value in the map's name and passed as the
// address of a copy in the listing (the kit handle has no copy constructor, so a reference parameter and a named copy).
struct Handle {
    Handle(const ObjectRefHandle& ahOwner, TESBoundObject* apObj) { InventoryInterface_Handle_ctor_BGSInventoryInterface(this, ahOwner, apObj); }
    ~Handle() { InventoryInterface_Handle_dtor(this); }
    unsigned int uiID;
};
struct CountChangedEvent {
    unsigned int uiInventoryOwnerID;
    unsigned int uiItemID;
    unsigned int uiNewCount;
    unsigned int uiOldCount;
};
}
extern void BSTEventSource_InventoryInterface_CountChangedEvent_Notify(void* self, const InventoryInterface::CountChangedEvent& arEvent); // BSTEventSource<CountChangedEvent>::Notify
class BGSInventoryInterface {
public:
    unsigned int FindFeaturedItemStack(const unsigned int& arHandleID);
    unsigned int FindStackPlayerHasNotTaken(const unsigned int& arHandleID, unsigned int& arStackCount);
    static bool IsValidHandle(const unsigned int& arHandleID);
    void* pSingletonBase;
    char CountChangedSource[0x58]; // 0x8, BSTEventSource<InventoryInterface::CountChangedEvent>
};
extern void BGSInventoryInterface_SetPlayerHasTakenStack(BGSInventoryInterface* self, const unsigned int& arHandleID, unsigned int aStackID); // SetPlayerHasTakenStack
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;

class BGSInventoryItem {
public:
    class Stack;
};
// BGSInventoryItem::Stack's constructor and destructor (not in the PDB mapping; argument types from the call site)
extern void BGSInventoryItem_Stack_ctor_ExtraDataList_u_int_u_short(BGSInventoryItem::Stack* self, ExtraDataList* apExtra, unsigned int auiCount, unsigned short ausFlags);
extern void BGSInventoryItem_Stack_dtor(BGSInventoryItem::Stack* self);
class BGSInventoryItem::Stack {
public:
    Stack(ExtraDataList* apExtra, unsigned int auiCount, unsigned short ausFlags) { BGSInventoryItem_Stack_ctor_ExtraDataList_u_int_u_short(this, apExtra, auiCount, ausFlags); }
    ~Stack() { BGSInventoryItem_Stack_dtor(this); }
    void* pVtbl;
    void* pRefCount;
    void* spNextStack;
    void* spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
    void* pPad; // the frame gives the object 0x30 bytes
};
class BGSInventoryList {
public:
    void AddItem(TESBoundObject* apObj, const BGSInventoryItem::Stack& arStack, unsigned int* apuiOldCount, unsigned int* apuiNewCount);
};

class BGSEquipIndex {
public:
    unsigned int uiIndex;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

// A private TESObjectREFR: the kit header declares BSTSmartPointer<ExtraDataList> as a plain pointer (by value it would
// travel in a register; the listing receives the address of the caller's copy and releases it at exit) and has no virtual
// list. Only the bases and fields this function touches are laid out.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    VPAD(74) VPAD(75) VPAD(76) VPAD(77) VPAD(78) VPAD(79)
    VPAD10(8) VPAD10(9) VPAD10(10) VPAD10(11) VPAD10(12) VPAD10(13) VPAD10(14) VPAD10(15)
    VPAD(160) VPAD(161) VPAD(162) VPAD(163) VPAD(164) VPAD(165) VPAD(166)
    virtual void CreateInventoryList(const TESContainer* apContainer); // slot 167 (+0x538)
    VPAD(168) VPAD(169) VPAD10(17) VPAD10(18) VPAD(190) VPAD(191)
    virtual bool IsDead(bool abNotEssential) const; // slot 192 (+0x600)

    void AddInventoryItem(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apInstanceFilter, const TESObjectREFR* apOverrideRef);
    unsigned short FindNextUniqueID() const;
    void SendContainerChangedEvent(const ExtraDataList* apExtra, TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer,
                                   TESBoundObject* apBaseObject, int aiCount) const;
    ObjectRefHandle GetHandle();
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;

    char pad_0030[0xb0];
    TESBoundObject* pObjectReference;            // 0xe0
    char pad_00e8[0x10];
    BGSInventoryList* pInventoryList;            // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;  // 0x100
    char pad_0108[0x8];
};
class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};
// Actor::GetCurrentAmmo, by address: the map's name for it spells the index type with the struct key and the one for
// GetCurrentWeapon with the class key, so only one of the two can be declared by name.
extern TESAmmo* Actor_GetCurrentAmmo(const Actor* self, BGSEquipIndex aEquipIndex);
extern BaseFormComponent* TESForm_GetFormComponent_TESForm_2(TESForm* self, unsigned int auiComponentType); // TESForm::GetFormComponent (private)

inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }
// The handle of a reference that still has handle references (inline at three sites here; GetHandle itself is a call).
inline ObjectRefHandle MakeHandle(TESObjectREFR* apRef)
{
    if ((apRef->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apRef);
}

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The game keeps the resolved reference in a callee-saved register up to its release without reloading the smart
// pointer slot, which cl does only with the resolver body visible. The body is EQUAL at its own address. Its PDB name is
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

class AddCalcedObjectToInventoryFunctor {
public:
    TESObjectREFR& rRef;
    TESForm* pLevItemSource;
    bool bSilent;
    BSContainer::ForEachResult operator()(const CALCED_OBJECT& arObject);
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
                     const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
};
class UI {
public:
    bool GetMenuOpen(const BSFixedString& aMenuName);
};
namespace InterfaceStrings {
const BSFixedString& QBarterMenu();
const BSFixedString& QContainerMenu();
}
namespace TESObjectREFR_Events {
void SendUniqueIDChange(unsigned short ausOldUniqueID, unsigned int auiOldBaseID, unsigned short ausNewUniqueID,
                        unsigned int auiNewBaseID, unsigned int auiObjectID);
void SendBookRead(const NiPointer<TESObjectREFR>& ahRef, unsigned short ausUniqueID, unsigned int auiBaseID);
}
namespace SendUIMessage {
void SendInventoryUpdateMessage(const ObjectRefHandle& ahInventoryRef, const TESBoundObject* apUpdateObj);
}
namespace BobbleheadCollected {
void NotifyOfBobbleheadCollected();
}
namespace JunkItemFound {
void NotifyOfJunkItemFound(unsigned int aAmount);
}
namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
void HandleAddInventoryItem(Actor& arWearer, TESBoundObject* apObj, BSTSmartPointer<const ExtraDataList> aspExtra);
}
class HUDInventoryChangeMessageEvent {
public:
    static void HandlePlayerItemAdded(TESBoundObject* apBoundObject, const ExtraDataList& arExtra, unsigned int aNumAdded);
};
// ExamineMenu::ShowInspectMenu; the owner handle is by value in the PDB (see ExtraDataList_SetContainerReferenceHandle above)
extern void ExamineMenu_ShowInspectMenu(const ObjectRefHandle& ahOwner, const InventoryInterface::Handle& ahItem, unsigned int aStackID,
                          bool aSingleItemOnly, bool aForFeaturedItem, bool aShowFeaturedItemMessage);

extern Actor* pPlayer_2;              // the player
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;      // the player again (a second global the listing compares this with)
extern bool gbInitializing_2;                // set while container events are suppressed
extern UI* BSTSingletonSDMBase_pinstanceS_26;
extern BGSKeyword* FeaturedItem_DO_pForm;         // the featured item keyword
extern BGSKeyword* BobbleheadKeyword_DO_pForm;         // the bobblehead keyword
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;

// Singleton accessors (names by use). At the sites that use them the listing loads the global before it evaluates the
// other arguments' calls, which cl does for an inline accessor's result and not for a direct read of the global.
inline Actor* GetPlayer() { return pPlayer_2; }
inline UI* GetUI() { return BSTSingletonSDMBase_pinstanceS_26; }
inline ActorEquipManager* GetEquipManager() { return BSTSingletonSDMBase_pinstanceS_71; }
inline BGSKeyword* GetFeaturedItemKeyword() { return FeaturedItem_DO_pForm; }

// src: PC_PDB_2019 0x1403fbb00
void TESObjectREFR::AddInventoryItem(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                                     TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apInstanceFilter,
                                     const TESObjectREFR* apOverrideRef)
{
    // The PDB local list has the frame-resident locals only (usoldID, uioldBaseID, inewcount, ioldcount, count,
    // newItemData, spextraRef, hitem, hnewItem, addammo, usuniqueID, uibaseID, sporiginalRef, weapon). Every other local
    // below lives in a register or is a temporary in the listing and is named here by its use.
    BSMemoryContextScope kMemoryContext(0x5f);
    if (auiCount) {
        if (!pInventoryList) {
            TESBoundObject* pBase = pObjectReference;
            if (pBase) {
                TESContainer* pContainer = reinterpret_cast<TESContainer*>(TESForm_GetFormComponent_TESForm_2(pBase, 0x544e4343));
                if (pContainer)
                    CreateInventoryList(pContainer);
            }
        }
        if (pInventoryList) {
            // uiRemaining and spNextExtra are not in the PDB local list; the listing keeps a running count beside the
            // per-pass count and a list pointer that one pass fills for the next.
            unsigned int uiRemaining = auiCount;
            AddChange(0x20);
            BSTSmartPointer<ExtraDataList> spNextExtra;
            do {
                unsigned int inewcount = 0;
                unsigned int ioldcount = 0;
                unsigned int count = uiRemaining;
                if (spNextExtra.pPtr) {
                    aspExtra = spNextExtra;
                    spNextExtra.Reset();
                } else if (!aspExtra.pPtr) {
                    aspExtra = new ExtraDataList;
                }
                bool bInstanced = false;
                bool bSplit = false;
                if (BGSMod::Template::Items::CreateInstanceDataForObjectAndExtra(*apObj, *aspExtra.pPtr, apInstanceFilter, false)) {
                    count = 1;
                    bInstanced = true;
                    if (uiRemaining > 1)
                        bSplit = true;
                }
                unsigned int uiFlags = apOverrideRef ? apOverrideRef->iFormFlags : apObj->iFormFlags;
                bool bUnique = (uiFlags >> 22) & 1;
                unsigned short usoldID = 0;
                unsigned int uioldBaseID = 0;
                aspExtra->GetUniqueID(usoldID, uioldBaseID);
                if (usoldID == 0 && apOverrideRef)
                    uioldBaseID = apOverrideRef->iFormID;
                bool bNewID = false;
                if (bUnique || usoldID != 0) {
                    bNewID = true;
                    if (apObj->IsUniqueItem() && uiRemaining > 1) {
                        count = 1;
                        bSplit = true;
                    }
                }
                if (bSplit) {
                    spNextExtra.Assign(new ExtraDataList);
                    spNextExtra->CopyList(aspExtra.pPtr);
                    spNextExtra->RemoveExtra(0x35);
                    spNextExtra->RemoveExtra(0xba);
                }
                if (bNewID) {
                    unsigned short usuniqueID = FindNextUniqueID();
                    unsigned int uibaseID = iFormID;
                    aspExtra->SetUniqueID(usuniqueID, uibaseID);
                    TESObjectREFR_Events::SendUniqueIDChange(usoldID, uioldBaseID, usuniqueID, uibaseID, apObj->iFormID);
                }
                if (aspExtra->GetOwner() == GetPlayer() && this == TESObjectREFR_pPlayerRefr)
                    ExtraDataList_RemoveOwnership(aspExtra.pPtr);
                NiPointer<TESObjectREFR> spextraRef = GetSmartPointer(aspExtra->GetOriginalReferenceHandle());
                if (spextraRef.m_pObject)
                    ExtraDataList_SetContainerReferenceHandle(spextraRef.m_pObject->spExtraList.pPtr, MakeHandle(this));
                BGSInventoryItem::Stack newItemData(aspExtra.pPtr, static_cast<unsigned short>(count), 0);
                pInventoryList->AddItem(apObj, newItemData, &ioldcount, &inewcount);
                if (!gbInitializing_2) {
                    SendContainerChangedEvent(aspExtra.pPtr, apOldContainer, this, apObj, auiCount);
                    InventoryInterface::Handle hitem(MakeHandle(this), apObj);
                    InventoryInterface::CountChangedEvent kEvent = {iFormID, hitem.uiID, inewcount, ioldcount};
                    BSTEventSource_InventoryInterface_CountChangedEvent_Notify(BSTSingletonSDMBase_pinstanceS_49->CountChangedSource, kEvent);
                    SendUIMessage::SendInventoryUpdateMessage(MakeHandle(this), apObj);
                }
                if (bInstanced) {
                    Actor* pActor = AsActor(this);
                    if ((!pActor || !IsDead(false)) && apObj->cFormType == 0x2b) {
                        TESObjectWEAP::InstanceData* pData = static_cast<TESObjectWEAP::InstanceData*>(aspExtra->GetInstanceData());
                        TESLevItem* pAmmoList = pData ? pData->pNPCAddAmmoList : static_cast<TESObjectWEAP*>(apObj)->WeaponData.pNPCAddAmmoList;
                        if (pAmmoList) {
                            BSScrapArray<CALCED_OBJECT> kObjects;
                            pAmmoList->LeveledList.CalculateCurrentFormListForRef(this, kObjects, false);
                            AddCalcedObjectToInventoryFunctor addammo = {*this, pAmmoList, true};
                            kObjects.ForEach(addammo);
                        }
                    }
                }
                uiRemaining -= count;
            } while (uiRemaining);
            if (this == TESObjectREFR_pPlayerRefr && apObj) {
                BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(apObj);
                bool bFeatured = pKeywordForm && pKeywordForm->HasKeyword(GetFeaturedItemKeyword(), aspExtra->GetInstanceData());
                bool bBook = apObj->cFormType == 0x1e;
                unsigned int uiStackID = 0xffffffffu;
                if (bFeatured) {
                    ObjectRefHandle hPlayer = hPlayer_2;
                    InventoryInterface::Handle hnewItem(hPlayer, apObj);
                    uiStackID = BSTSingletonSDMBase_pinstanceS_49->FindFeaturedItemStack(hnewItem.uiID);
                    bool bBarter = GetUI()->GetMenuOpen(InterfaceStrings::QBarterMenu());
                    if (!GetUI()->GetMenuOpen(InterfaceStrings::QContainerMenu()) && !bBarter) {
                        if (BGSInventoryInterface::IsValidHandle(hnewItem.uiID) && uiStackID < 0xffffffffu) {
                            ExamineMenu_ShowInspectMenu(pPlayer_2->GetHandle(), hnewItem, uiStackID, true, true, true);
                            if (pKeywordForm && pKeywordForm->HasKeyword(BobbleheadKeyword_DO_pForm, 0))
                                BobbleheadCollected::NotifyOfBobbleheadCollected();
                        }
                    } else if (bBarter) {
                        BGSInventoryInterface_SetPlayerHasTakenStack(BSTSingletonSDMBase_pinstanceS_49, hnewItem.uiID, uiStackID);
                    }
                    if (bBook && !(static_cast<TESObjectBOOK*>(apObj)->cFlags & 8)) {
                        unsigned short usuniqueID = 0;
                        unsigned int uibaseID = 0;
                        const TESObjectREFR* pRef = apOverrideRef;
                        if (aspExtra.pPtr) {
                            aspExtra->GetUniqueID(usuniqueID, uibaseID);
                            if (!pRef) {
                                NiPointer<TESObjectREFR> sporiginalRef = GetSmartPointer(aspExtra->GetOriginalReferenceHandle());
                                pRef = sporiginalRef.m_pObject;
                            }
                        }
                        if (pRef || usuniqueID != 0)
                            TESObjectREFR_Events::SendBookRead(NiPointer<TESObjectREFR>(const_cast<TESObjectREFR*>(pRef)), usuniqueID, uibaseID);
                        static_cast<TESObjectBOOK*>(apObj)->Read(pPlayer_2);
                    }
                }
                if (uiStackID == 0xffffffffu) {
                    if (apObj->cFormType == 0x23) {
                        ComponentArray* pComponents = static_cast<TESObjectMISC*>(apObj)->pComponents;
                        if (pComponents && pComponents->uiSize != 0) {
                            ObjectRefHandle hPlayer = hPlayer_2;
                            InventoryInterface::Handle hitem(hPlayer, apObj);
                            unsigned int uiCount = 0;
                            for (unsigned int uiID = BSTSingletonSDMBase_pinstanceS_49->FindStackPlayerHasNotTaken(hitem.uiID, uiCount); uiID < 0xffffffffu;
                                 uiID = BSTSingletonSDMBase_pinstanceS_49->FindStackPlayerHasNotTaken(hitem.uiID, uiCount)) {
                                JunkItemFound::NotifyOfJunkItemFound(uiCount);
                                BGSInventoryInterface_SetPlayerHasTakenStack(BSTSingletonSDMBase_pinstanceS_49, hitem.uiID, uiID);
                            }
                        }
                    }
                }
            }
            Actor* pThisActor = AsActor(this);
            if (pThisActor && PowerArmor::QActorInPowerArmor(*pThisActor))
                PowerArmor::HandleAddInventoryItem(*pThisActor, apObj, aspExtra);
            if (this == TESObjectREFR_pPlayerRefr) {
                HUDInventoryChangeMessageEvent::HandlePlayerItemAdded(apObj, *aspExtra.pPtr, auiCount);
                if (apObj->cFormType == 0x2c) {
                    BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
                    if (weapon.pObject) {
                        TESObjectWEAP::InstanceData* pWeaponData = static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr);
                        TESAmmo* pAmmo = pWeaponData ? pWeaponData->pAmmo : static_cast<TESObjectWEAP*>(weapon.pObject)->WeaponData.pAmmo;
                        if (pAmmo && static_cast<void*>(pAmmo) == static_cast<void*>(apObj)) {
                            if (Actor_GetCurrentAmmo(pPlayer_2, BGSEquipIndex_DEFAULT) != pAmmo) {
                                BGSObjectInstance kAmmoInstance(reinterpret_cast<TESForm*>(pAmmo), 0);
                                GetEquipManager()->EquipObject(GetPlayer(), kAmmoInstance, 0,
                                                           GetPlayer()->GetInventoryObjectCount(reinterpret_cast<TESBoundObject*>(pAmmo)), 0,
                                                           false, false, true, false, false);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_AddInventoryItem
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("VPAD")
#pragma pop_macro("VPAD10")

// @f4 0x140417000
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_f5aeb87c_operator_call {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class ExtraDataList {
public:
  ExtraDataList() throw();
  ~ExtraDataList() throw();
  void SetLevelItemExtra(unsigned) throw();
  void SetOverrideName(const char *) throw();
  long uiRefCount;
  char extraListData[0x24];
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *memory) throw() {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : pObject(0) {}
  BSTSmartPointer(const BSTSmartPointer &rhs) throw() : pObject(rhs.pObject) {
    if (pObject)
      _InterlockedIncrement(&pObject->uiRefCount);
  }
  ~BSTSmartPointer() throw() {
    if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
      delete pObject;
  }
  BSTSmartPointer &operator=(T *rhs) throw() {
    if (pObject != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->uiRefCount);
      if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
        delete pObject;
      pObject = rhs;
    }
    return *this;
  }
  T *pObject;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned count) throw() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    InitialReserve(allocator, count, sizeof(T));
  }
  T &operator[](unsigned i) { return static_cast<T *>(QBuffer())[i]; }
  ~BSScrapArray() throw() {
    if (data) {
      T *item = static_cast<T *>(data);
      for (unsigned i = 0, count = size; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
};
class ContainerItemExtra {
public:
  ~ContainerItemExtra() throw();
  bool IsDefault() const throw();
  void AddToExtraDataList(BSTSmartPointer<ExtraDataList>,
                          TESBoundObject *) const throw();
  TESForm *ownerForm;
  union {
    TESForm *ownerGlobal;
    int ownerRank;
  } conditional;
  float healthMult;
};
class BGSKeyword;
struct KeywordChance {
  BGSKeyword *keyword;
  unsigned chance;
};
struct INSTANCE_FILTER {
  unsigned levelOverride;
  unsigned char tierStartLevel, altLevelsPerTier;
  bool epic;
  BSScrapArray<KeywordChance> keywordChances;
};
struct CALCED_OBJECT {
  TESBoundObject *object;
  const char *overrideName;
  int count;
  ContainerItemExtra itemExtra;
  INSTANCE_FILTER instanceFilter;
};
enum LeveledListAllBelowForce { LEVELED_LIST_DEFAULT };
class TESLeveledList {
public:
  void CalculateCurrentFormList(unsigned short, unsigned short,
                                BSScrapArray<CALCED_OBJECT> &,
                                LeveledListAllBelowForce, bool,
                                INSTANCE_FILTER *, const char *) throw();
};
class TESLevItem : public TESBoundObject {
public:
  char objectData[0x68 - sizeof(TESBoundObject)];
  TESLeveledList leveledList;
};
class TESContainer {
public:
  int GetObjectCount(const TESObject *) const throw();
};
class BGSInventoryList {
public:
  unsigned GetCount(const TESBoundObject *) const throw();
};
extern TESContainer *TESForm_GetFormComponent_TESForm_2(TESForm *, unsigned) throw();
class TESObjectREFR : public TESForm {
public:
  char refData[0xe0 - sizeof(TESForm)];
  TESBoundObject *pObjectReference;
  char refData2[0x10];
  BGSInventoryList *pInventoryList;
  int GetInventoryObjectCount(TESBoundObject *object) const {
    int count = 0;
    if (object) {
      if (pInventoryList) {
        count = pInventoryList->GetCount(object);
      } else if (pObjectReference) {
        TESContainer *container = TESForm_GetFormComponent_TESForm_2(pObjectReference, 0x544e4343);
        if (container)
          count = container->GetObjectCount(object);
      }
    }
    return count;
  }
  void AddInventoryItem(TESBoundObject *, BSTSmartPointer<ExtraDataList>,
                        unsigned, TESObjectREFR *, const INSTANCE_FILTER *,
                        const TESObjectREFR *) throw();
};
struct lambda_f5aeb87ce47e6d80026f2fe45e791488 {
  unsigned short &usLevel;
  TESObjectREFR *pThis;
  void operator()(TESLevItem *apLev) const;
};
// src: PC_PDB_2019 0x140417000
void lambda_f5aeb87ce47e6d80026f2fe45e791488::operator()(
    TESLevItem *apLev) const {
  if (apLev) {
    BSScrapArray<CALCED_OBJECT> calcobjA(16);
    apLev->leveledList.CalculateCurrentFormList(
        usLevel, 1, calcobjA, LEVELED_LIST_DEFAULT, true, 0, 0);
    for (unsigned i = 0; i < calcobjA.size; ++i) {
      int have = pThis->GetInventoryObjectCount(calcobjA[i].object);
      if (have < calcobjA[i].count) {
        BSTSmartPointer<ExtraDataList> spExtra;
        spExtra = new ExtraDataList;
        spExtra.pObject->SetLevelItemExtra(apLev->iFormID);
        if (!calcobjA[i].itemExtra.IsDefault())
          calcobjA[i].itemExtra.AddToExtraDataList(spExtra,
                                                   calcobjA[i].object);
        const char *name = calcobjA[i].overrideName;
        if (name && *name)
          spExtra.pObject->SetOverrideName(name);
        pThis->AddInventoryItem(calcobjA[i].object, spExtra,
                                      calcobjA[i].count - have, 0,
                                      &calcobjA[i].instanceFilter, 0);
      }
    }
  }
}
}   // namespace ns_lambda_f5aeb87c_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14041d820
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_TESObjectREFR {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS_2;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t push_back(const U& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
};

// src: reasoned layout (BSTSmallArray<T,N>: capacity with the local-buffer bit 31, then the heap pointer or the local
// buffer, then the size)
template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T* QBuffer() { return (uiFlags & 0x80000000) ? reinterpret_cast<T*>(&pHeap) : pHeap; }
    T& operator[](uint32_t auiIndex) { return QBuffer()[auiIndex]; }

    uint32_t uiFlags;    // +0x00
    uint32_t uiPad04;
    T* pHeap;            // +0x08 (or the local buffer)
    uint32_t uiSize;     // +0x10
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }

    T* pPtr;
};

struct BSAnimationGraphEvent;
template <class Event>
class BSTEventSource
{
public:
    char cPad00[0x58];
};

// src: PC_PDB_2019 (BShkbAnimationGraph: its BSTEventSource<BSAnimationGraphEvent> base is at +0x68)
class BShkbAnimationGraphHead
{
public:
    char cPad00[0x68];
};
class BShkbAnimationGraph : public BShkbAnimationGraphHead, public BSTEventSource<BSAnimationGraphEvent>
{
};

namespace AnimationSystemUtils
{
// src: PC_PDB_2019 (GetEventSourcePointersFunctor<E>: the array to fill and whether anything was found)
template <class Event>
struct GetEventSourcePointersFunctor
{
    BSTArray<BSTEventSource<Event>*, BSScrapArrayAllocator>& rEventSourceA;   // +0x00
    bool bSuccessful;                                                        // +0x08

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>& aspGraph)
    {
        if (aspGraph.get()) {
            rEventSourceA.push_back(aspGraph.get());
            bSuccessful = true;
        }
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 (BSAnimationGraphManager, 0xe0 bytes)
class BSAnimationGraphManager
{
public:
    template <class T>
    void ForEachAnimationGraph(T& arFunctor);

    char cPad00[0x40];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;   // +0x40
    char cPad58[0xc8 - 0x58];
    BSSpinLock slUpdateLock;                                           // +0xc8
};

template <class T>
void BSAnimationGraphManager::ForEachAnimationGraph(T& arFunctor)
{
    MemoryContextScope kScope(0x73);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    for (uint32_t i = 0; i < spGraphA.uiSize; ++i)
        arFunctor(spGraphA[i]);
}

// src: PC_PDB_2019 0x14041d820
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> >(
    AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent>& arFunctor);
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_TESObjectREFR
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
