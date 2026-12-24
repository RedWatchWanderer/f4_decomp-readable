// Functions of shared/fileio/TESDataHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <string.h>
#include <windows.h>
#include "BSSimpleList.h"
#include <new>
#include <stdlib.h>

// @f4 0x14011a350
namespace ns_TESDataHandler_ClearBarterContainer {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H handle;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(const BSPointerHandle<T>& h);
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad[0x20];
    BSHandleRefObject handleRef;
    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern TESObjectREFR* TESDataHandler_spBarterContainer;

struct ContextGuard
{
    uint32_t prev;
    ContextGuard(uint32_t c) : prev(etMemContextS_2) { etMemContextS_2 = c; }
    ~ContextGuard() { etMemContextS_2 = prev; }
};

class TESDataHandler
{
public:
    void ClearBarterContainer();
};

// src: PC_PDB_2019 0x14011a350
void TESDataHandler::ClearBarterContainer()
{
    ContextGuard g(0x5f);
    if (TESDataHandler_spBarterContainer)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(TESDataHandler_spBarterContainer->GetHandle());
        TESObjectREFR* r = TESDataHandler_spBarterContainer;
        if (r)
        {
            TESDataHandler_spBarterContainer = 0;
            r->handleRef.DecRefCount();
        }
    }
}
}   // namespace ns_TESDataHandler_ClearBarterContainer

// @f4 0x14011a3e0
namespace ns_TESDataHandler_FillBarterContainer {
class TESContainer;
class TESFaction;
class TESObjectREFR;
struct INSTANCE_FILTER;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;         // the null handle value
extern TESObjectREFR* TESDataHandler_spBarterContainer;   // the reference whose container the barter items are gathered into

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult {
    STOP = 0,
    CONTINUE = 1
};
}

// src: reasoned names (form types)
enum {
    ARMO_ID = 29,
    BOOK_ID = 30,
    CONT_ID = 31,
    INGR_ID = 33,
    LIGH_ID = 34,
    MISC_ID = 35,
    WEAP_ID = 43,
    AMMO_ID = 44,
    KEYM_ID = 47,
    ALCH_ID = 48
};

template <uint32_t BITS, uint32_t SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class BSIntrusiveRefCounted {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    long DecRefCount() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(NULL) {}

    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (pPtr != NULL) {
            pPtr->IncRefCount();
        }
    }

    ~BSTSmartPointer() {
        T* pObject = pPtr;
        if (pObject && pObject->DecRefCount() == 0)
            delete pObject;
    }

    const BSTSmartPointer& operator=(T* apObject);

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T, class RefCountPolicy>
const BSTSmartPointer<T, RefCountPolicy>& BSTSmartPointer<T, RefCountPolicy>::operator=(T* apObject) {
    if (pPtr != apObject) {
        T* pOld = pPtr;
        if (pOld && pOld->DecRefCount() == 0)
            delete pOld;
        pPtr = apObject;
        if (pPtr != NULL) {
            pPtr->IncRefCount();
        }
    }
    return *this;
}

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    ExtraDataList();
    ~ExtraDataList();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void DuplicateExtraListForContainer(ExtraDataList* apSource);
    void SetOriginalReferenceExtra(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    short GetCount() const;
    void RemoveOwnership();

    unsigned char unk004[0x24];
};

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();
};

// src: PC_PDB_2019 (class name: BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<BarterFindFunctor>)
class BarterFindFunctor {
public:
    explicit BarterFindFunctor(TESObjectREFR* apRef)
        : pRef(apRef)
        , bFound(false)
        , hRef() {}

    TESObjectREFR* pRef;
    bool bFound;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
};

// The captures of the lambda TESObjectREFR::ForEachInventoryItem hands to TESContainer::ForEachContainerObject
// (the scratch item, then the caller's functor).
struct lambda_b1ab4beb7a5f150caef5d692df6a2650 {
    lambda_b1ab4beb7a5f150caef5d692df6a2650(BGSInventoryItem& aScratch, BarterFindFunctor& aFunctor)
        : rScratch(aScratch)
        , rFunctor(aFunctor) {}

    BGSInventoryItem& rScratch;
    BarterFindFunctor& rFunctor;
};

class TESContainer {
public:
    // TESContainer::ForEachContainerObject<lambda_b1ab4beb7a5f150caef5d692df6a2650> (named in the map; called by its
    // address name)
    BSContainer::ForEachResult ForEachContainerObject(const lambda_b1ab4beb7a5f150caef5d692df6a2650& arFunctor);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor) const;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { arLock.LockForRead(); }

    ~BSAutoReadLock() {
        if (pLock != NULL) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

class BGSInventoryList {
public:
    unsigned char unk00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;   // 0x58
    float fCachedWeight;                                       // 0x70
    unsigned int hOwner;                                       // 0x74
    BSReadWriteLock rwLock;                                    // 0x78
};

// Only the member this function reads is placed.
class TESFaction : public TESForm {
public:
    unsigned char unk020[0xb0];
    TESObjectREFR* pMerchantContainer;   // 0xd0
};

class TESBoundObject : public TESForm {};

class TESObjectREFR : public TESForm {
public:
    void AddInventoryItem(
        TESBoundObject* apObject,
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra,
        unsigned int auiCount,
        TESObjectREFR* apOldOwner,
        const INSTANCE_FILTER* apFilter,
        const TESObjectREFR* apTransferTarget);
    void CopyInventoryList(TESObjectREFR* apDest, bool abCopyFlags, bool abUnknown) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    TESFaction* GetOwnerAsFaction();     // TESObjectREFR::GetOwnerAsFaction
    TESContainer* HasContainer();   // TESObjectREFR::HasContainer

    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    unsigned char unk020[0xc0];
    TESBoundObject* pObjectReference;   // 0xe0 (data.objectReference)
    unsigned char unk0e8[0x10];
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned char unk108[0x8];
};

// Only the member this function reads is placed.
class Actor : public TESObjectREFR {
public:
    unsigned char unk110[0x220];
    TESFaction* pVendorFaction;   // 0x330
};

class TESDataHandler {
public:
    // src: reasoned name (the reference the barter items are gathered into)
    static TESObjectREFR* GetBarterContainer() { return TESDataHandler_spBarterContainer; }

    static bool FillBarterContainer(TESObjectREFR* apRef, __int64 aiFilterData);
};

// src: PC_PDB_2019 0x14011a3e0
bool TESDataHandler::FillBarterContainer(TESObjectREFR* apRef, __int64 aiFilterData) {
    if (aiFilterData != 0 && apRef != NULL) {
        if (!static_cast<bool>((apRef->iFormFlags >> 5) & 1u) &&
            !static_cast<bool>((apRef->iFormFlags >> 14) & 1u) &&
            !static_cast<bool>((apRef->iFormFlags >> 11) & 1u)) {
            TESFaction* pVendorFaction = reinterpret_cast<Actor*>(aiFilterData)->pVendorFaction;
            if (pVendorFaction != NULL &&
                apRef->GetOwnerAsFaction() == pVendorFaction &&
                apRef != pVendorFaction->pMerchantContainer) {
                BarterFindFunctor findRef(apRef);
                TESObjectREFR* pBarterCont = GetBarterContainer();
                BGSInventoryList* pInv = pBarterCont->pInventoryList;
                if (pInv != NULL) {
                    BSAutoReadLock lock(pInv->rwLock);
                    pInv->data.ForEach(findRef);
                } else {
                    TESContainer* pCont = pBarterCont->HasContainer();
                    if (pCont != NULL) {
                        pCont->ForEachContainerObject(lambda_b1ab4beb7a5f150caef5d692df6a2650(BGSInventoryItem::GetScratchItem(), findRef));
                    }
                }

                if (!findRef.bFound) {
                    switch (apRef->pObjectReference->cFormType) {
                    case ARMO_ID:
                    case BOOK_ID:
                    case INGR_ID:
                    case LIGH_ID:
                    case MISC_ID:
                    case WEAP_ID:
                    case AMMO_ID:
                    case KEYM_ID:
                    case ALCH_ID:
                    case 143: {
                        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spnewExtra;
                        spnewExtra = new ExtraDataList();
                        spnewExtra->DuplicateExtraListForContainer(apRef->spExtraList);
                        spnewExtra->SetOriginalReferenceExtra(apRef->GetHandle());
                        spnewExtra->RemoveOwnership();
                        // Q14: the base object and the barter container are read through the
                        // inline accessors (the game reads all three after the smart-pointer argument's copy has begun).
                        GetBarterContainer()->AddInventoryItem(apRef->GetObjectReference(), spnewExtra,
                                                               apRef->spExtraList->GetCount(), NULL, NULL, NULL);
                        break;
                    }
                    case CONT_ID:
                        apRef->CopyInventoryList(GetBarterContainer(), true, true);
                        break;
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace ns_TESDataHandler_FillBarterContainer

// @f4 0x14011a6f0
namespace ns_TESDataHandler_CloseRegisteredArchive {
// The spin-then-sleep wait of the engine's spin locks (as in the verified 0x1427af460).
struct SpinWait
{
    unsigned int uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes; Lock/Unlock as in the verified 0x1427af460)
struct BSNonReentrantSpinLock
{
    void Lock()
    {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    long uiLock;   // 0x00
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual void DoOpen();
    virtual void DoClose();

    long QFlags() const { return lFlags; }

    void Close()
    {
        long current;
        do
        {
            current = lFlags;
        } while (_InterlockedCompareExchange(&lFlags, current & ~0xE, current) != current);
        DoClose();
    }

    void IncRef()
    {
        long current = lFlags;
        long previous;
        do
        {
            previous = current;
            current = _InterlockedCompareExchange(&lFlags, previous + RefCountStep, previous);
        } while (current != previous);
    }

    void DecRef()
    {
        long current = lFlags;
        long previous;
        long updated;
        do
        {
            previous = current;
            updated = previous - RefCountStep;
            current = _InterlockedCompareExchange(&lFlags, updated, previous);
        } while (current != previous);
        if (!(updated & RefCountMask))
            delete this;
    }

private:
    static const unsigned long RefCountStep = 0x1000;
    static const unsigned long RefCountMask = 0xfffff000;
    unsigned int uiTotalSize;
    long lFlags;
};
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPointer(0) {}
    ~BSTSmartPointer()
    {
        if (pPointer)
            pPointer->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPointer;
        T* pOld = pPointer;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRef();
            pPointer = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pPointer; }

    T* pPointer;
};

struct BSTScatterTableDefaultKVStorage
{
};
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};
template <class E>
struct BSTScatterTableHeapAllocator
{
    unsigned __int64 uiPad;
    E* pEntries;
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class Storage, class Hash, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
    typedef Hash hasher;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::hasher
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor(value_type& arValue) : pValueStore(&arValue) {}
        bool operator()(const value_type& arValue)
        {
            *pValueStore = arValue;
            return true;
        }

        value_type* pValueStore;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor);

    static void DestructEntry(entry_type* apEntry);

    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue,
                                                        const key_type& arKey, F& arFunctor)
{
    entry_type* pPrevious;
    bool bRemoved = false;
    if (apTable)
    {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext)
        {
            pPrevious = 0;
            do
            {
                if (pEntry->Key.pData == arKey.pData && arFunctor(pEntry->Value))
                {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pTerminator)
                    {
                        if (pPrevious)
                            pPrevious->pNext = pTerminator;
                        DestructEntry(pEntry);
                    }
                    else
                    {
                        DestructEntry(pEntry);
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                }
                else
                {
                    pPrevious = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}

template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // src: reasoned name (removes the key's entry and hands its value out)
    bool RemoveAt(const typename Kernel::key_type& akKey, typename Kernel::value_type& arValue)
    {
        const unsigned int uiHash = (*this)(akKey);
        typename Kernel::AlwaysMatchExtractValueFunctor kExtract(arValue);
        return Kernel::ConditionalRemoveAt(Allocator.pEntries, uiHash, akKey, kExtract);
    }

    typename Traits::allocator_type Allocator;   // 0x18
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;
typedef BSTScatterTableEntry<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage> StreamEntry;
typedef BSTScatterTableTraits<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<StreamEntry>, 8>
    StreamTraits;

extern BSTScatterTable<StreamTraits> RegisteredPluginArchiveStreams_at_8;   // the registered archive streams
extern BSNonReentrantSpinLock RegisteredPluginArchiveLock_2;         // their lock

class TESDataHandler
{
public:
    void CloseRegisteredArchive(const BSFixedString& aFileName);
};

// src: PC_PDB_2019 0x14011a6f0
void TESDataHandler::CloseRegisteredArchive(const BSFixedString& aFileName)
{
    BSAutoLock<BSNonReentrantSpinLock> kLock(RegisteredPluginArchiveLock_2);
    StreamPointer stream;
    // The table's address is tested before the loop; without this test the
    // compiler packs the stack slots differently.
    if (&RegisteredPluginArchiveStreams_at_8)
    {
        while (RegisteredPluginArchiveStreams_at_8.RemoveAt(aFileName, stream) && (stream->QFlags() & 8) != 0)
        {
            stream->Close();
        }
    }
}
}   // namespace ns_TESDataHandler_CloseRegisteredArchive

// @f4 0x14011af30
namespace ns_TESDataHandler_CollectFiles {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A case-sensitive pooled string.  src: f4decomp_symbols.json (BSFixedStringCS)
class BSFixedStringCS {
public:
    BSFixedStringCS(const char* apString);
    BSFixedStringCS(BSFixedStringCS&& arString);
    ~BSFixedStringCS();

    const char* pString;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<BSFixedStringCS>.  src: PC_PDB_2019 0x14011af30 (parameter type)
class Unknown_Names : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        BSFixedStringCS* item = static_cast<BSFixedStringCS*>(pBuffer);
        if (item) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedStringCS();
                ++item;
            }
            Deallocate();
            size = 0;
        }
    }

    void Add(BSFixedStringCS&& arName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(BSFixedStringCS));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<BSFixedStringCS*>(pBuffer) + index) BSFixedStringCS(static_cast<BSFixedStringCS&&>(arName));
    }
};

uint32_t MaskDwordAt334By1(const uint32_t* apValue);

// A hash map of files.  src: PC_PDB_2019 (BSTHashMap<unsigned int,TESFile *,BSTDefaultScatterTable>, 48 bytes)
struct Unknown_FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    void* unk20;
    void* unk28;
};

// A record header.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown_Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// File times and size.  src: PC_PDB_2019 (BSSystemFile::Info, 32 bytes)
struct Unknown_FileInfo {
    uint64_t accessTime;
    uint64_t modifyTime;
    uint64_t createTime;
    uint64_t fileSize;
};

// A plugin header.  src: PC_PDB_2019 (FILE_HEADER, 12 bytes)
struct Unknown_FileHeader {
    float fVersion;
    uint32_t iFormCount;
    uint32_t iNextObjectID;
};

// A plugin file.  src: PC_PDB_2019 (TESFile)
class TESFile {
public:
    int32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown_FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown_Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
    uint32_t m_filesize;
    uint32_t m_fileoffset;
    uint32_t m_formoffset;
    uint32_t m_chunkoffset;
    Unknown_Form m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
    BSSimpleList<void*> m_grouplist;
    bool bHasGroups;
    Unknown_FileInfo m_FileInfo;
    Unknown_FileHeader fileHeaderInfo;
    uint32_t m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<void*> listMastersData;
    uint32_t iMasterCount;
};

// A BSTArray of pointers on the heap allocator.
struct Unknown_PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The event source the data handler starts with.  src: PC_PDB_2019 (BSTEventSource<BGSHotloadCompletedEvent>)
class Unknown_EventSource {
public:
    BSSpinLock lock;
    Unknown_PointerArray sinks;
    Unknown_PointerArray pendingRegisters;
    Unknown_PointerArray pendingUnregisters;
    int8_t notifying;
};

// The singleton base.  src: PC_PDB_2019 (BSTSingletonSDM<TESDataHandler,BSTSingletonSDMOpStaticBuffer>)
struct Unknown_Singleton {
};

// A primitive array.  src: PC_PDB_2019 (NiTPrimitiveArray, 24 bytes)
struct Unknown_PrimitiveArray {
    void* vtable;
    void* pBase;
    uint16_t usMaxSize;
    uint16_t usSize;
    uint16_t usESize;
    uint16_t usGrowBy;
};

// A pointer list.  src: PC_PDB_2019 (NiTList<TESForm *>, 24 bytes)
struct Unknown_List {
    void* pHead;
    void* pTail;
    uint32_t uiCount;
};

// The game's data: forms and plugin files.  src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler {
public:
    void CollectFiles(Unknown_Names& arFileA, bool abMasterOnly, bool abDependentOnly);

    Unknown_EventSource hotloadEvents;
    Unknown_Singleton singleton;
    void* pObjectList;
    Unknown_PointerArray pFormArrayA[159];
    void* pRegionList;
    Unknown_PrimitiveArray arrayInteriorCells;
    Unknown_PrimitiveArray arrayAddonNodes;
    Unknown_List listBadForms;
    uint32_t iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
};


// Fills the array with the names of the loaded files, optionally only masters and only files with dependents.
// src: PC_PDB_2019 0x14011af30
void TESDataHandler::CollectFiles(Unknown_Names& arFileA, bool abMasterOnly, bool abDependentOnly)
{
    arFileA.Clear();
    BSSimpleList<TESFile*>* node = &listFiles;
    while (node) {
        if (!node->m_pkNext && !node->m_item) {
            break;
        }
        TESFile* file = node->m_item;
        node = node->m_pkNext;
        if (abMasterOnly && !static_cast<uint8_t>(MaskDwordAt334By1(reinterpret_cast<const uint32_t*>(file)))) {
            continue;
        }
        if (abDependentOnly && file->iMasterCount == 0) {
            continue;
        }
        arFileA.Add(BSFixedStringCS(file->m_Filename));
    }
}
}   // namespace ns_TESDataHandler_CollectFiles

// @f4 0x14011e020
namespace ns_RunCOCInfoLookUp {
class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0x12];
    uint8_t formType; // +0x1A
};

class TESWorldSpace : public TESForm {};

class NiPath
{
public:
    static bool GetExecutableDirectory(char* apOut, size_t auiSize);
    static void RemoveDotDots(char* apPath);
};

template <class T, int N, class Alloc>
class BSStringT;

class FixedLengthMemoryManagementPol
{
public:
    char buf[0x104];
    uint32_t pad104;
};

template <>
class BSStringT<char, 260, FixedLengthMemoryManagementPol> : public FixedLengthMemoryManagementPol
{
public:
    const char* pData; // +0x108
    uint32_t unk110;   // +0x110
    BSStringT() : pData(0), unk110(0) {}
    int SPrintF(const char* apFmt, ...);
};

class NiFile
{
public:
    enum OpenMode
    {
        READ_ONLY = 0
    };
};

class BSFile
{
public:
    uint8_t pad0[0x1a8];
    BSFile(const char* apPath, NiFile::OpenMode aeMode, size_t auiSize, bool abText);
    virtual ~BSFile();
    virtual bool Open(bool ab1, bool ab2);
    virtual size_t GetLine(char* apBuf, size_t auiMax, wchar_t awcDelim);
    void Close();
};

extern "C" TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);
extern "C" const char string_2;

namespace
{
    // src: PC_PDB_2019 0x14011e020
    bool RunCOCInfoLookUp(const char* apCellID, int& aiOutX, int& aiOutY, TESWorldSpace*& apOutWorldSpace)
    {
        bool bFound = false;
        char path[260];
        path[0] = 0;
        memset(path + 1, 0, sizeof(path) - 1);
        NiPath::GetExecutableDirectory(path, sizeof(path));
        NiPath::RemoveDotDots(path);

        BSStringT<char, 260, FixedLengthMemoryManagementPol> datFile;
        datFile.SPrintF("%sCOCInfo.dat", path);

        BSFile file(datFile.pData ? datFile.pData : &string_2, NiFile::READ_ONLY, 0x2800, false);
        if (file.Open(false, false))
        {
            bFound = true;
            char pline[1024];
            while (!apOutWorldSpace && file.GetLine(pline, sizeof(pline), L'\n'))
            {
                char* t1 = strchr(pline, '\t');
                if (t1)
                {
                    *t1++ = 0;
                    char* t2 = strchr(t1, '\t');
                    if (t2)
                    {
                        *t2++ = 0;
                        char* t3 = strchr(t2, '\t');
                        if (t3)
                        {
                            *t3++ = 0;
                            if (_stricmp(pline, apCellID) == 0)
                            {
                                TESForm* form = TESForm_GetFormByEditorID_char(t1);
                                if (form && form->formType == 0x4a)
                                {
                                    apOutWorldSpace = static_cast<TESWorldSpace*>(form);
                                    aiOutX = atoi(t2);
                                    aiOutY = atoi(t3);
                                }
                            }
                        }
                    }
                }
            }
            file.Close();
        }
        return bFound;
    }
}

void* g_keepRunCOCInfoLookUp = (void*)&RunCOCInfoLookUp;
}   // namespace ns_RunCOCInfoLookUp

// @f4 0x14011e2b0
namespace ns_AddFileToDataHandlerRecurse {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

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

class NiFile
{
public:
    enum OpenMode
    {
        kOpenRead = 0,   // reasoned name: the mode value 0 this call passes
    };
};

// src: PC_PDB_2019 (class TESFile; only the fields this function uses, at their real offsets)
class TESFile
{
public:
    TESFile(const char* apPath, const char* apFilename, unsigned int auiFlags, NiFile::OpenMode aeMode, TESFile* apParent);

    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }

    bool CloseTES(bool abForce);
    void AddToDataHandler();

    unsigned long long uiUnknown0;   // m_lastError, meaning unknown
    TESFile* pThreadSafeParent;
    unsigned long long uiUnknown10;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown18;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown20;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown28;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown30;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown38;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown40;   // spPageCache, meaning unknown
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];   // real fixed-size path buffer
    char m_Path[260];       // real fixed-size path buffer
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    void* m_pCurrCell;
    unsigned int m_currRefOffset;
    unsigned int uiUnknown29C;   // m_currentform, meaning unknown
    unsigned long long uiUnknown2A0;   // m_currentform, meaning unknown
    unsigned long long uiUnknown2A8;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B0;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B4;   // m_currentchunkID, meaning unknown
    unsigned int m_actualChunkSize;
    unsigned int m_filesize;
    unsigned int m_fileoffset;
    unsigned int m_formoffset;
    unsigned int m_chunkoffset;
    unsigned int uiUnknown2CC;   // m_saveform, meaning unknown
    unsigned long long uiUnknown2D0;   // m_saveform, meaning unknown
    unsigned long long uiUnknown2D8;   // m_saveform, meaning unknown
    unsigned int uiUnknown2E0;   // m_saveform, meaning unknown
    unsigned int m_saveformoffset;
    unsigned int m_savechunkoffset;
    unsigned long long uiUnknown2F0;   // m_grouplist, meaning unknown
    unsigned long long uiUnknown2F8;   // m_grouplist, meaning unknown
    bool bHasGroups;
    unsigned long long uiUnknown308;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown310;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown318;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown320;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown328;   // fileHeaderInfo, meaning unknown
    unsigned int uiUnknown330;   // fileHeaderInfo, meaning unknown
    unsigned int m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;
    TESFile** m_pMasterPtrs;
    unsigned long long uiUnknown368;   // DeletedFormTime, meaning unknown
    unsigned char cCompileIndex;
    unsigned short sSmallFileCompileIndex;
    unsigned long long uiUnknown378;   // cCreatedBy, meaning unknown
    unsigned long long uiUnknown380;   // cCreatedBy, meaning unknown
    unsigned long long uiUnknown388;   // cSummary, meaning unknown
    unsigned long long uiUnknown390;   // cSummary, meaning unknown
    char* pDecompressedFormBuffer;
    unsigned int iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    unsigned int iReservedDecompressionBufferSize;
    void* pInteriorCellOffsetData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event> class BSTEventSink;
class BGSHotloadCompletedEvent;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

// Gamebryo array (24 bytes); member names are reasoned.
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();
    T* pItems;
    unsigned short usCapacity;
    unsigned short usCount;
    unsigned short usUsedCount;
    unsigned short usGrowBy;
};

// Gamebryo list (24 bytes); member names are reasoned.
template <class T>
class NiTList
{
public:
    void* pHead;
    void* pTail;
    unsigned int uiCount;
};

class TESObjectList;
class TESForm;
class TESRegionList;
class TESObjectCELL;
class BGSAddonNode;

// src: PC_PDB_2019 (class TESDataHandler; members up to the file list, at their real offsets)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    NiTList<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;   // TESDataHandler::pinstanceS

namespace
{
    // src: PC_PDB_2019 0x14011e2b0
    void AddFileToDataHandlerRecurse(const char* apFilename, const char* apDirectory)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(97), false, 0, 0);

        char ptemp[260];
        strcpy_s(ptemp, 260, apFilename);
        _strupr_s(ptemp, 260);

        TESFile* pFile = 0;
        for (BSSimpleList<TESFile*>* pNode = &BSTSingletonSDMBase_pinstanceS_17->listFiles; pNode && pNode->m_item; pNode = pNode->m_pkNext)
        {
            TESFile* pItem = pNode->m_item;
            if (!_stricmp(ptemp, pItem->m_Filename))
            {
                pFile = pItem;
                break;
            }
        }

        if (!pFile)
        {
            pFile = new TESFile(apDirectory, ptemp, 0x800, NiFile::kOpenRead, 0);
            pFile->CloseTES(false);
            pFile->AddToDataHandler();
        }

        for (BSSimpleList<char*>* pNode = &pFile->listMasters; pNode && (pNode->m_pkNext || pNode->m_item); pNode = pNode->m_pkNext)
            AddFileToDataHandlerRecurse(pNode->m_item, apDirectory);
    }
}
}   // namespace ns_AddFileToDataHandlerRecurse
