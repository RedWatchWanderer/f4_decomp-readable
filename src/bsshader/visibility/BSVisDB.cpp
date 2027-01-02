// Functions of bsshader/visibility/BSVisDB in the original source (src: PDB 1.10.155).
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "NewOverloads.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <type_traits>
#include <stddef.h>
#include "shared/BSTAtomicValue.h"
#include "shared/Container.h"
#include "shared/Ctrl.h"
#include "shared/Cursor.h"
#include "shared/EntryNode.h"
#include "shared/PointerBlockPool.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/SlotBlock.h"
#include "shared/TreeNode.h"
#include "shared/VolInt.h"
#include "BSFixedString.h"
#include "enums/BSResource.h"
#include "enums/BSResource_EntryDBBaseUtil_TryFailAction.h"
#include "types/BSSafeSleep.h"
#include "BSTSmartPointer.h"
#include "BSIntrusiveRefCounted.h"

namespace BSResource { struct ID; }

// @f4 0x1427b64f0  bsshader/visibility/BSVisDB.cpp:67
namespace BSPrecomputedVisibility
{
namespace BSVisDB
{
struct NameContext
{
    char pad0[0x108];
    void* pName; // +0x108
};
}
}

void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BSPrecomputedVisibility_BSVisDB_NameContext_ctor(char* apThis, const char* apNameText)
{
	reinterpret_cast<BSPrecomputedVisibility::BSVisDB::NameContext*>(apThis)->pName = BSResource_PrepareName(apThis, 0x104, apNameText, "vis\\");
	return apThis;
}

// @f4 0x1427b6540  bsshader/visibility/BSVisDB.cpp:29
namespace ns_BSPrecomputedVisibility_BSVisDB_DBTraits_Create {
// BSPrecomputedVisibility::BSVisDB::DBTraits::Create  // src: PDB 1.10.155

extern "C" __declspec(thread) int etMemContextS;

extern unsigned int BSIOStreamTraits_Read(void* traits, void* buffer, unsigned int size) throw(); // BSIOStreamTraits::Read
extern void BSIStream_ctor_BSTSmartPointer(void* instream, void* arspStream, bool a3) throw(); // BSIStream::BSIStream
extern void BSIStream_dtor(void* instream) throw(); // BSIStream::~BSIStream
extern void* BSPrecomputedVisibility_CellVisibilityData_ctor(void* self) throw(); // BSPrecomputedVisibility::CellVisibilityData::CellVisibilityData
extern void BSPrecomputedVisibility_CellVisibilityData_SetUmbraTome(void* self, void* tome) throw(); // BSPrecomputedVisibility::CellVisibilityData::SetUmbraTome
extern void BSTSmartPointer_operator_assign_BSVisDB(void* arpResult, void* cellVisData) throw(); // BSTSmartPointer::operator=

namespace BSResource {
    struct Stream {
        void* vtable;
        unsigned int uiTotalSize;
    };
}

struct BSIStream {
    void* vtable;
    BSResource::Stream* spStream;
    bool bValid;
};

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) {
        saved = etMemContextS;
        etMemContextS = aTag;
    }
};

void BSPrecomputedVisibility_BSVisDB_DBTraits_Create(
    BSResource::Stream** arspStream,
    const char* formal,
    const void* a3,
    void** arpResult)
{
    AllocationTagScope scope(39);

    if ((*arspStream)->uiTotalSize != 0) {
        BSIStream instream;
        BSIStream_ctor_BSTSmartPointer(&instream, arspStream, true);
        if (instream.bValid) {
            void* cellVisData = nullptr;
            unsigned int uisize = instream.spStream != nullptr ? instream.spStream->uiTotalSize : 0;

            void* tome = MemoryManager::Instance().Allocate(uisize, 0x10, true);

            if (BSIOStreamTraits_Read(&instream.spStream, tome, uisize) == uisize) {
                void* mem = operator new(0x10);
                cellVisData = mem != nullptr ? BSPrecomputedVisibility_CellVisibilityData_ctor(mem) : nullptr;
                BSTSmartPointer_operator_assign_BSVisDB(arpResult, cellVisData);
                BSPrecomputedVisibility_CellVisibilityData_SetUmbraTome(*arpResult, tome);
            } else {
                MemoryManager::Instance().Deallocate(tome, true);
            }
        }
        BSIStream_dtor(&instream);
    }

    etMemContextS = scope.saved;
}
}   // namespace ns_BSPrecomputedVisibility_BSVisDB_DBTraits_Create

// @f4 0x1427b66c0  bsshader/visibility/BSVisDB.cpp:53
namespace ns_BSPrecomputedVisibility_BSVisDB_DBTraits_Destroy {
extern "C" void BSPrecomputedVisibility_CellVisibilityData_dtor(void* self);

struct RefCounted {
    volatile long uiRefCount;
};

extern "C" void BSPrecomputedVisibility_BSVisDB_DBTraits_Destroy(RefCounted** arpVisData)
{
    RefCounted* obj = *arpVisData;
    if (obj == nullptr) {
        return;
    }
    *arpVisData = nullptr;
    if (_InterlockedDecrement(&obj->uiRefCount) != 0) {
        return;
    }
    BSPrecomputedVisibility_CellVisibilityData_dtor(obj);
    MemoryManager::Instance().Deallocate(obj, false);
}
}   // namespace ns_BSPrecomputedVisibility_BSVisDB_DBTraits_Destroy

// @f4 0x1427b6730  bsshader/visibility/BSVisDB.cpp:59
// True when there is no object, or its first field is 1.
bool BSPrecomputedVisibility_BSVisDB_DBTraits_IsReleasable(void* context, const uint32_t* const* arpToTest)
{
    const uint32_t* object = *arpToTest;
    if (!object || *object == 1) {
        return true;
    }
    return false;
}

// @f4 0x1427b67f0  bsshader/visibility/BSVisDB.cpp:87
namespace ns_BSPrecomputedVisibility_BSVisDB_KillSDM {
struct TaskQueue;

struct TaskOwner {
    TaskQueue* GetQueue() { return reinterpret_cast<TaskQueue*>(reinterpret_cast<uint8_t*>(this) + 0x2600); }
};

// Hands each drained task back to its owner.
struct DrainFunctor {
    TaskOwner* owner;
};

struct TaskQueue {
    void BSResource_EntryBucketQueue_Process_lambda_30730e65(DrainFunctor& functor);
};

class TaskManager {
public:
    virtual ~TaskManager();
    virtual void CancelLoads();

    TaskOwner* GetOwner() { return reinterpret_cast<TaskOwner*>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

extern TaskManager* BSTSingletonSDMBase_pinstanceS_BSVisDB;
extern uint32_t BSPrecomputedVisibility_BSVisDB_VisID_uiExt;

bool BSResource_UnregisterDBExtension(uint32_t key, void*& value);

// Shuts the task manager down: drains all 32 queues, unregisters it and destroys the singleton.
void BSPrecomputedVisibility_BSVisDB_KillSDM()
{
    BSTSingletonSDMBase_pinstanceS_BSVisDB->CancelLoads();
    DrainFunctor functor = { BSTSingletonSDMBase_pinstanceS_BSVisDB->GetOwner() };
    TaskQueue* queue = functor.owner->GetQueue();
    for (int i = 0; i < 32; ++i) {
        queue->BSResource_EntryBucketQueue_Process_lambda_30730e65(functor);
    }
    void* pDB;
    BSResource_UnregisterDBExtension(BSPrecomputedVisibility_BSVisDB_VisID_uiExt, pDB);
    if (BSTSingletonSDMBase_pinstanceS_BSVisDB) {
        BSTSingletonSDMBase_pinstanceS_BSVisDB->~TaskManager();
        BSTSingletonSDMBase_pinstanceS_BSVisDB = 0;
    }
}
}   // namespace ns_BSPrecomputedVisibility_BSVisDB_KillSDM

// @f4 0x1427b6880  bsshader/visibility/BSVisDB.cpp:100
namespace ns_BSPrecomputedVisibility_BSVisDB_Request_ID {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

extern void* BSResource_DAP_Allocate(unsigned int aSize);
extern void BSResource_DAP_Deallocate(void* apPtr);


struct BSSafeSleep
{
    unsigned int uiAttempts;

    BSSafeSleep()
        : uiAttempts(0)
    {
    }

    void wait()
    {
        if (uiAttempts < 10000)
        {
            ++uiAttempts;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer()
        : pPtr(0)
    {
    }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kBusy = 6
    };

    struct FileID;
}

extern void BSResource_FileID_ctor_uint(BSResource::FileID* self, unsigned int aFile, unsigned int aExt);

namespace BSResource
{
    struct FileID
    {
        FileID()
        {
        }

        FileID(unsigned int aFile, unsigned int aExt)
        {
            BSResource_FileID_ctor_uint(this, aFile, aExt);
        }

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID()
        {
        }

        ID(unsigned int aFile, unsigned int aExt, unsigned int aDir)
            : FileID(aFile, aExt),
              uiDir(aDir)
        {
        }

        unsigned int uiDir;
    };

    class Stream;
}

template <>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSResource::Stream* pPtr;
};

namespace BSResource
{

    namespace SDirectory2
    {
        class Cursor;

        struct HandlePolicy
        {
            static void ReleaseReader(Cursor* apPtr) throw();
        };

        struct ReaderHandlePolicy : public HandlePolicy
        {
        };

        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
        bool Exists(Cursor& arCursor, const ID& arID) throw();
        bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& arStream);
    }

    struct EntryBase;
    void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase* self, const ID& arID);

    struct EntryBase
    {
        explicit EntryBase(const ID& arID) throw()
        {
            BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID);
        }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        BSTSmartPointer<Stream> pStream;
    };

    template <class Storage, class Args>
    class Entry : public EntryBase
    {
    public:
        Entry(const ID& arID) throw()
            : EntryBase(arID),
              pNext(0),
              Data(),
              UserFlags(0)
        {
        }

        static void* operator new(size_t aSize) throw()
        {
            return MemoryManager::Instance().Allocate(aSize, 0, false);
        }

        Entry* pNext;
        Storage Data;
        unsigned int UserFlags;
    };

    struct DAP
    {
    };

    template <class T>
    class EntryDB;

    template <class D, class T>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class S, class A, class Policy, int Count>
    struct EntryCacheTraits
    {
        typedef Entry<S, A> EntryType;
    };

    template <class Traits>
    class REntryCache
    {
    public:
        typedef typename Traits::EntryType EntryType;

        EntryType* AcquireIfExist(const ID& arID);

        void AcquireReadCtrl(BSSafeSleep& arSleeper)
        {
            unsigned int uiPrior = Ctrl.value;
            for (;;)
            {
                uiPrior &= 0x7fffffffu;
                const unsigned int uiExpected = uiPrior;
                const unsigned int uiDesired = uiPrior + 1;
                const unsigned int uiObserved = Ctrl.compareExchange(uiExpected, uiDesired);
                if (uiObserved == uiExpected)
                    break;
                if (uiObserved & 0x80000000u)
                {
                    arSleeper.wait();
                    uiPrior = Ctrl.value;
                    continue;
                }
                uiPrior = uiObserved;
            }
        }

        bool TryAcquireWriteOrResetCtrl(BSSafeSleep& arSleeper)
        {
            bool bAcquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
            if (!bAcquired)
            {
                Ctrl.decrement();
                arSleeper.wait();
            }
            else
            {
                _mm_mfence();
            }
            return bAcquired;
        }

        static void insert(EntryType** appSlots, unsigned int aCount, EntryType* apEntry)
        {
            unsigned int uiMask = aCount - 1;
            unsigned int uiIndex = uiMask & apEntry->NameID.uiFile;
            unsigned int uiLeft = uiMask;
            do
            {
                if (!appSlots[uiIndex])
                {
                    appSlots[uiIndex] = apEntry;
                    uiLeft = 1;
                }
                else
                {
                    uiIndex = (uiIndex * 5 + 1) & uiMask;
                }
            } while (--uiLeft);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        EntryType** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
    };
}

template <>
class BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>
{
public:
    ~BSTSmartPointer() throw()
    {
        BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr);
    }

    BSResource::SDirectory2::Cursor* pPtr;
};

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;

    namespace BSVisDB
    {
        struct DBTraits
        {
            struct ArgsType
            {
            };
        };
    }
}

namespace BSResource
{
    template <>
    struct EntryDBTraits<
        BSPrecomputedVisibility::BSVisDB::DBTraits,
        EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >
    {
        typedef BSPrecomputedVisibility::BSVisDB::DBTraits DBTraitsType;
        typedef BSPrecomputedVisibility::BSVisDB::DBTraits::ArgsType ArgsType;
        typedef BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> DataType;
        struct CArgs;
    };
}

typedef BSResource::EntryCacheTraits<
    BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
    BSResource::EntryDBTraits<
        BSPrecomputedVisibility::BSVisDB::DBTraits,
        BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> VisCacheTraits;
typedef VisCacheTraits::EntryType VisEntry;
typedef BSResource::REntryCache<VisCacheTraits> VisCache;

struct VisAcquireFunc
{
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& spReader;

    explicit VisAcquireFunc(
        BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& arReader)
        : spReader(arReader)
    {
    }

    void operator()(VisEntry& arEntry) const
    {
        BSResource::SDirectory2::Retrieve(*spReader.pPtr, arEntry.pStream);
    }
};

extern VisEntry BSResource_REntryCache_deadbeef_BSPrecomputedVisibility;
extern VisEntry** BSResource_REntryCache_Search_BSPrecomputedVisibility(VisCache* self, const BSResource::ID& arID, VisEntry* apTombstone);
extern VisEntry* BSResource_REntryCache_Create_BSPrecomputedVisibility(VisCache* self, const BSResource::ID& arID);
extern void BSResource_REntryCache_RemoveTombstones_BSPrecomputedVisibility(VisCache* self);

// Same-TU REntryCache::Acquire<lambda> instantiation (0x1427b6f50): written as a file-scope free function with explicit
// self pointer because the game instantiates it on Request's local lambda closure (no stable decorated name), and the
// compiler needs its body in-unit to prove the closure at [rsp+0x70] does not escape so DBTraits::ArgsType shares [rsp+0x70].
// @f4-second-body 0x1427b6f50
VisEntry* BSResource_REntryCache_Acquire_lambda_fdd9da55(VisCache* self, const BSResource::ID& arID, const VisAcquireFunc& arFunctor) throw()
{
    VisEntry* pResult = 0;
    BSSafeSleep kSpins;
    do
    {
        self->AcquireReadCtrl(kSpins);
        VisEntry** ppSlot = BSResource_REntryCache_Search_BSPrecomputedVisibility(self, arID, &BSResource_REntryCache_deadbeef_BSPrecomputedVisibility);
        VisEntry* pOld = 0;
        unsigned int uiReused = 0;
        if (ppSlot)
        {
            pOld = *ppSlot;
            uiReused = pOld == &BSResource_REntryCache_deadbeef_BSPrecomputedVisibility;
        }
        if (!uiReused && pOld)
        {
            pOld->Ctrl.increment();
            pResult = pOld;
            _mm_mfence();
            self->Ctrl.decrement();
        }
        else if (ppSlot && self->Active + 1 < self->MaxActive)
        {
            if (!self->TryAcquireWriteOrResetCtrl(kSpins))
                continue;
            pResult = BSResource_REntryCache_Create_BSPrecomputedVisibility(self, arID);
            arFunctor(*pResult);
            if (self->TableSize > 32 && self->TombstoneCount > self->TableSize / 2)
            {
                BSResource_REntryCache_RemoveTombstones_BSPrecomputedVisibility(self);
                VisCache::insert(self->ppTable, self->TableSize, pResult);
            }
            else
            {
                *ppSlot = pResult;
                self->TombstoneCount -= uiReused;
            }
            ++self->Active;
            ++self->Misses;
            self->Ctrl.releaseWriter(0);
        }
        else
        {
            if (!self->TryAcquireWriteOrResetCtrl(kSpins))
                continue;
            const unsigned int uiOldSize = self->TableSize;
            const unsigned int uiCount = uiOldSize << 1;
            VisEntry** ppSlots = static_cast<VisEntry**>(
                BSResource_DAP_Allocate(uiCount * static_cast<unsigned int>(sizeof(VisEntry*))));
            memset(ppSlots, 0, static_cast<size_t>(uiCount) * sizeof(*ppSlots));
            for (unsigned int i = 0; i < self->TableSize; ++i)
            {
                VisEntry* const& pCur = self->ppTable[i];
                if (pCur && pCur != &BSResource_REntryCache_deadbeef_BSPrecomputedVisibility)
                    VisCache::insert(ppSlots, uiCount, pCur);
            }
            pResult = new VisEntry(arID);
            arFunctor(*pResult);
            VisCache::insert(ppSlots, uiCount, pResult);
            BSResource_DAP_Deallocate(self->ppTable);
            self->TableSize = uiCount;
            self->ppTable = ppSlots;
            self->TombstoneCount = 0;
            unsigned int uiLimit = uiCount * 2 / 3;
            self->MaxActive = uiLimit < 16 ? 16 : uiLimit;
            ++self->Active;
            ++self->Misses;
            self->Ctrl.releaseWriter(0);
        }
    } while (!pResult);
    return pResult;
}

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

namespace BSResource
{
    template <class E, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(E* apRhs);
        E* pEntry;
    };

    class EntryDBBaseUtil
    {
    public:
        enum RequestAction
        {
            RA_NONE = 0,
            RA_LOAD = 1
        };

        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& arResult, unsigned int aPriority) const;
    };

    template <class Traits>
    class EntryDBBase : public EntryDBBaseUtil
    {
    public:
        typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;
        typedef RHandleType<EntryType, EntryDB<typename Traits::DBTraitsType> > HandleType;

        ErrorCode QueueToStreamer(const char* apNameText,
                                  EntryType* apEntry,
                                  unsigned int aPriority,
                                  const typename Traits::ArgsType& arUserArgs);

        ErrorCode RequestEntry(const char* apNameText,
                               EntryType* apEntry,
                               const typename Traits::ArgsType& arArgs,
                               HandleType& arResult,
                               unsigned int aPriority)
        {
            RequestAction eAction = RA_NONE;
            ErrorCode eError = RequestEntryAction(apEntry, eAction, aPriority);
            arResult = apEntry;
            if (eAction == RA_LOAD)
                eError = QueueToStreamer(apNameText, apEntry, aPriority, arArgs);
            return eError;
        }

        unsigned char baseData[0x80];
        REntryCache<EntryCacheTraits<
            typename Traits::DataType,
            typename Traits::CArgs,
            DAP,
            64> > ECache;
    };

    template <>
    class EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>
    {
    public:
        typedef EntryDBTraits<
            BSPrecomputedVisibility::BSVisDB::DBTraits,
            EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > TraitsType;
        typedef Entry<TraitsType::DataType, TraitsType::CArgs> EntryType;

        unsigned char dbHeader[0x100];
        EntryDBBase<TraitsType> kBase;
    };
}

typedef BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> VisEntryDB;
typedef BSResource::RHandleType<VisEntry, VisEntryDB> VisHandle;

extern unsigned int BSPrecomputedVisibility_BSVisDB_VisID_uiExt;
extern VisEntryDB* BSTSingletonSDMBase_pinstanceS_BSVisDB;

namespace BSPrecomputedVisibility
{
    namespace BSVisDB
    {
        // src: PC_PDB_2019 0x1427b6880
        BSResource::ErrorCode Request(const BSResource::ID& arNameID,
                                      VisHandle& arResult,
                                      unsigned int aPriority)
        {
            BSResource::ID lvID(arNameID.uiFile, BSPrecomputedVisibility_BSVisDB_VisID_uiExt, arNameID.uiDir);
            BSResource::ErrorCode eResult = BSResource::kNotExist;
            VisEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSVisDB;
            VisEntry* pEntry = pDB->kBase.ECache.AcquireIfExist(lvID);
            if (!pEntry)
            {
                BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> spReader =
                    BSResource::SDirectory2::GetReader();
                if (BSResource::SDirectory2::Exists(*spReader.pPtr, lvID))
                    pEntry = BSResource_REntryCache_Acquire_lambda_fdd9da55(&pDB->kBase.ECache, lvID, VisAcquireFunc(spReader));
            }
            if (pEntry)
            {
                if (arResult.pEntry == pEntry)
                    arResult = 0;
                DBTraits::ArgsType kArgs;
                eResult = pDB->kBase.RequestEntry(0, pEntry, kArgs, arResult, aPriority);
                if (eResult == BSResource::kBusy)
                    BSResource_IEntryDB_QRequestQueuedCB_instance();
            }
            return eResult;
        }
    }
}
}   // namespace ns_BSPrecomputedVisibility_BSVisDB_Request_ID

// @f4 0x1427b69c0  bsshader/visibility/BSVisDB.cpp:110
namespace ns_BSPrecomputedVisibility_BSVisDB_Request_char {
struct Localm118;
struct Localm128;

struct Localm118
{
	char pad00[0x108];
	unsigned __int64 u108;
};

struct Localm128
{
	char pad00[0x10];
};

unsigned __int64 BSResource_PrepareName(void*, unsigned int, unsigned __int64, void*);
void BSResource_ID_ctor_char_BSResourceID(void*, unsigned __int64);
void BSPrecomputedVisibility_BSVisDB_Request_ID(void*, unsigned __int64, unsigned int);

void BSPrecomputedVisibility_BSVisDB_Request_char(unsigned __int64 apNameText, unsigned __int64 arResult, unsigned int aPriority)
{
	Localm128 srcID;
	Localm118 ctx;
	unsigned __int64 prepareName = BSResource_PrepareName(&ctx, 0x104, apNameText, "vis\\");
	ctx.u108 = prepareName;
	BSResource_ID_ctor_char_BSResourceID(&srcID, prepareName);
	BSPrecomputedVisibility_BSVisDB_Request_ID(&srcID, arResult, aPriority);
}
}   // namespace ns_BSPrecomputedVisibility_BSVisDB_Request_char

// @f4 0x1427b6a30  bsshader/visibility/BSVisDB.cpp:122
namespace ns_BSPrecomputedVisibility_BSVisDB_Demand_ID {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
void* DAP_Allocate(unsigned int);
void DAP_Deallocate(void*);
extern unsigned char BSResource_REntryCache_deadbeef_BSPrecomputedVisibility[];   // the mark of a removed entry

struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
enum ErrorCode
{
    E_NONE = 0,
    E_NOT_EXIST = 1
};

struct FileID
{
    uint32_t uiFile;
    uint32_t uiExt;

    FileID(uint32_t auiFile, uint32_t auiExt) throw();
};

struct ID : public FileID
{
    uint32_t uiDir;

    ID(uint32_t auiDir, uint32_t auiFile, uint32_t auiExt)
        : FileID(auiFile, auiExt), uiDir(auiDir)
    {
    }
};

struct DAP;
class Stream;

template <typename T>
class EntryDB;

template <typename Traits, typename DB>
struct EntryDBTraits
{
    typedef Traits DBTraitsType;
    struct CArgs;
};

void EntryBase_ctor(void* apEntry, const ID& arID) throw();   // EntryBase::EntryBase: the ID, the count and the stream

template <typename Data, typename Args>
class Entry
{
public:
    explicit Entry(const ID& arID) throw() : NameID(arID), pNext(0), pData(0), UserFlags(0) { EntryBase_ctor(this, arID); }

    ID NameID;                                   // 0x00
    BSTAtomicValue<volatile unsigned int> Ctrl;  // 0x0c
    void* pStream;                               // 0x10
    Entry* pNext;                                // 0x18
    void* pData;                                 // 0x20, a Data
    unsigned int UserFlags;                      // 0x28
};

// Gives the processor away between two tries; after 10,000 tries it sleeps for a millisecond.
struct BSSafeSleep
{
    BSSafeSleep() : uiAttempts(0) {}
    void Wait()
    {
        if (uiAttempts < 10000)
        {
            ++uiAttempts;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    unsigned int uiAttempts;
};

template <typename EntryType, typename DBType>
class RHandleType
{
public:
    EntryType* pEntry;

    RHandleType& operator=(EntryType* apEntry) throw();
};

namespace SDirectory2
{
class Cursor;
struct HandlePolicy
{
    static void ReleaseReader(Cursor* apCursor) throw();
};
struct ReaderHandlePolicy
{
    static void Release(Cursor* apCursor) throw() { HandlePolicy::ReleaseReader(apCursor); }
};
bool Exists(Cursor& arCursor, const ID& arID) throw();
} // namespace SDirectory2
} // namespace BSResource

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy::Release(pPtr); }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};

namespace BSResource
{
namespace SDirectory2
{
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream) throw();
} // namespace SDirectory2
} // namespace BSResource

namespace BSPrecomputedVisibility
{
class CellVisibilityData;

namespace BSVisDB
{
struct DBTraits
{
    typedef BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount> DataType;
    struct ArgsType
    {
        // Q14: empty user constructor prevents zero-initialization of the empty ArgsType temporary.
        ArgsType() {}
    };
};

typedef BSResource::Entry<
    BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
    BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>
    VisEntry;

typedef BSResource::RHandleType<VisEntry, BSResource::EntryDB<DBTraits> > VisHandle;

BSResource::ErrorCode Demand(const BSResource::ID& arNameID, VisHandle& arResult);
} // namespace BSVisDB
} // namespace BSPrecomputedVisibility

class lambda_fdd9da55a7f0aab0873dd2156f6b52fd
{
public:
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& spReader;

    lambda_fdd9da55a7f0aab0873dd2156f6b52fd(
        BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& arReader)
        : spReader(arReader)
    {
    }

    template <typename EntryType>
    void operator()(const EntryType& arEntry) const
    {
        BSResource::SDirectory2::Retrieve(
            *spReader,
            *reinterpret_cast<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>*>(
                const_cast<void**>(&arEntry.pStream)));
    }
};

namespace BSResource
{
template <typename Data, typename Args, typename AllocPolicy, unsigned int Size>
struct EntryCacheTraits;

template <typename CacheTraits>
class REntryCache;

template <typename Data, typename Args, typename AllocPolicy, unsigned int Size>
class REntryCache<EntryCacheTraits<Data, Args, AllocPolicy, Size> >
{
public:
    typedef Entry<Data, Args> EntryType;

    EntryType* AcquireIfExist(const ID& arID) throw();
    EntryType* Create(const ID& arID) throw();
    void RemoveTombstones() throw();

    // The entry with the ID, counted once more; if there is none it is made (the table grows first when it is full) and given
    // to the functor.
    // src: PC_PDB_2019 0x1427b6f50, defined in the header in front of its caller, as in the original
    template <typename Functor>
    EntryType* Acquire(const ID& arID, const Functor& arFunctor) throw()
    {
        EntryType* result = 0;
        BSSafeSleep spins;
        do {
            AcquireReadCtrl(spins);
            EntryType** slot = Search(arID, reinterpret_cast<EntryType*>(BSResource_REntryCache_deadbeef_BSPrecomputedVisibility));
            EntryType* old = 0;
            unsigned reused = 0;
            if (slot) {
                old = *slot;
                reused = old == reinterpret_cast<EntryType*>(BSResource_REntryCache_deadbeef_BSPrecomputedVisibility);
            }
            if (!reused && old) {
                old->Ctrl.increment();
                result = old;
                _mm_mfence();
                Ctrl.decrement();
            } else if (slot && Active + 1 < MaxActive) {
                if (!TryAcquireWriteOrResetCtrl(spins)) {
                    continue;
                }
                result = Create(arID);
                arFunctor(*result);
                if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                    RemoveTombstones();
                    insert(ppTable, TableSize, result);
                } else {
                    *slot = result;
                    TombstoneCount -= reused;
                }
                ++Active;
                ++Misses;
                Ctrl.releaseWriter(0);
            } else {
                if (!TryAcquireWriteOrResetCtrl(spins)) {
                    continue;
                }
                const unsigned oldSize = TableSize;
                const unsigned count = oldSize << 1;
                EntryType** slots = static_cast<EntryType**>(DAP_Allocate(count * unsigned(sizeof(EntryType*))));
                memset(slots, 0, size_t(count) * sizeof(*slots));
                for (unsigned ui = 0; ui < TableSize; ++ui) {
                    EntryType* const& old = ppTable[ui];
                    if (old && old != reinterpret_cast<EntryType*>(BSResource_REntryCache_deadbeef_BSPrecomputedVisibility))
                        insert(slots, count, old);
                }
                result = new EntryType(arID);
                arFunctor(*result);
                insert(slots, count, result);
                DAP_Deallocate(ppTable);
                TableSize = count;
                ppTable = slots;
                TombstoneCount = 0;
                unsigned limit = count * 2 / 3;
                MaxActive = limit < 16 ? 16 : limit;
                ++Active;
                ++Misses;
                Ctrl.releaseWriter(0);
            }
        } while (!result);
        return result;
    }

    BSTAtomicValue<volatile unsigned int> Ctrl;
    EntryType** ppTable;
    unsigned int TableSize;
    unsigned int TombstoneCount;
    unsigned int Active;
    unsigned int MaxActive;
    unsigned int Misses;

private:
    void AcquireReadCtrl(BSSafeSleep& arSleeper) {
        unsigned prior = Ctrl.value;
        for (;;) {
            prior &= 0x7fffffffu;
            const unsigned expected = prior;
            const unsigned desired = prior + 1;
            const unsigned observed = Ctrl.compareExchange(expected, desired);
            if (observed == expected)
                break;
            if (observed & 0x80000000u) {
                arSleeper.Wait();
                prior = Ctrl.value;
                continue;
            }
            prior = observed;
        }
    }
    bool TryAcquireWriteOrResetCtrl(BSSafeSleep& arSleeper) {
        bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
        if (!acquired) {
            Ctrl.decrement();
            arSleeper.Wait();
        } else
            _mm_mfence();
        return acquired;
    }
    static void insert(EntryType** slots, unsigned count, EntryType* entry) {
        unsigned mask = count - 1;
        unsigned index = mask & entry->NameID.uiFile;
        unsigned left = mask;
        do {
            if (!slots[index]) {
                slots[index] = entry;
                left = 1;
            } else
                index = (index * 5 + 1) & mask;
        } while (--left);
    }

    EntryType** Search(const ID& arID, const EntryType* const apSentinel) const throw();
};

template <typename DBTraitsType>
class EntryDBBase
{
public:
    typedef typename DBTraitsType::DBTraitsType Traits;
    typedef typename Traits::DataType DataType;
    typedef typename Traits::ArgsType ArgsType;
    typedef Entry<DataType, typename DBTraitsType::CArgs> EntryType;
    typedef RHandleType<EntryType, EntryDB<Traits> > HandleType;
    typedef REntryCache<EntryCacheTraits<DataType, typename DBTraitsType::CArgs, DAP, 64> > CacheType;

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
    CacheType cache;

protected:
    friend ErrorCode BSPrecomputedVisibility::BSVisDB::Demand(const ID& arNameID, BSPrecomputedVisibility::BSVisDB::VisHandle& arResult);

    ErrorCode DemandEntry(
        const char* apName,
        EntryType* apEntry,
        HandleType& arResult,
        const ArgsType& arArgs,
        bool abTryCreateOnFail) throw();
};

template <typename Traits>
class EntryDB
{
public:
    typedef EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > > BaseType;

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    BaseType base;
};
} // namespace BSResource

extern "C" {
extern uint32_t BSPrecomputedVisibility_BSVisDB_VisID_uiExt;
extern BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSVisDB;
}

// src: PC_PDB_2019 0x1427b6a30
BSResource::ErrorCode BSPrecomputedVisibility::BSVisDB::Demand(
    const BSResource::ID& arNameID,
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<
                BSPrecomputedVisibility::BSVisDB::DBTraits,
                BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >& arResult)
{
    // Q14: initializing eError before AcquireIfExist keeps E_NOT_EXIST live into the early return so the register
    // allocator selects rcx rather than rax for &spReader before Acquire.
    BSResource::ErrorCode eError = BSResource::E_NOT_EXIST;
    BSResource::ID lvID(arNameID.uiDir, arNameID.uiFile, BSPrecomputedVisibility_BSVisDB_VisID_uiExt);
    BSResource::EntryDB<DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSVisDB;
    VisEntry* pEntry = pDB->base.cache.AcquireIfExist(lvID);
    if (!pEntry)
    {
        BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> spReader(
            BSResource::SDirectory2::GetReader());
        if (BSResource::SDirectory2::Exists(*spReader, lvID))
        {
            pEntry = pDB->base.cache.Acquire(lvID, lambda_fdd9da55a7f0aab0873dd2156f6b52fd(spReader));
        }
    }
    if (pEntry)
    {
        if (arResult.pEntry == pEntry)
        {
            arResult = 0;
        }
        eError = pDB->base.DemandEntry(0, pEntry, arResult, DBTraits::ArgsType(), false);
    }
    return eError;
}
}   // namespace ns_BSPrecomputedVisibility_BSVisDB_Demand_ID

// @f4 0x1427b6b20  bsshader/visibility/BSVisDB.cpp:132
namespace ns_BSPrecomputedVisibility_BSVisDB_Demand_char {
struct Localm118;
struct Localm128;

struct Localm118
{
	char pad00[0x108];
	unsigned __int64 u108;
};

struct Localm128
{
	char pad00[0x10];
};

unsigned __int64 BSResource_PrepareName(void*, unsigned int, unsigned __int64, void*);
void BSResource_ID_ctor_char_BSResourceID(void*, unsigned __int64);
void BSPrecomputedVisibility_BSVisDB_Demand_ID(void*, unsigned __int64);

void BSPrecomputedVisibility_BSVisDB_Demand_char(unsigned __int64 apNameText, unsigned __int64 arResult)
{
	Localm128 srcID;
	Localm118 ctx;
	unsigned __int64 prepareName = BSResource_PrepareName(&ctx, 0x104, apNameText, "vis\\");
	ctx.u108 = prepareName;
	BSResource_ID_ctor_char_BSResourceID(&srcID, prepareName);
	BSPrecomputedVisibility_BSVisDB_Demand_ID(&srcID, arResult);
}
}   // namespace ns_BSPrecomputedVisibility_BSVisDB_Demand_char

// @f4 0x1427b6bc0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_BSPrecomputedVisibility_CellVisibilityData {
namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

struct Entry {
    ID id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t BSResource_REntryCache_deadbeef_BSPrecomputedVisibility;

extern BSResource::Entry* BSResource_REntryCache_Create_BSPrecomputedVisibility(void* self, const BSResource::ID& arID);
extern void BSResource_REntryCache_RemoveTombstones_BSPrecomputedVisibility(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_BSPrecomputedVisibility(void* self, const BSResource::ID& arID, void* sentinel);
extern void BSResource_EntryBase_ctor_BSResourceEntryDB(void* entry, const BSResource::ID& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache {
    volatile long lock;
    uint32_t pad04;
    Entry** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void AcquireReadCtrl(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt expected(cur);
        VolInt desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt exp2(cur);
            VolInt des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt desired((long)0x80000000);
        VolInt expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry** table, uint32_t cap, Entry* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry* Acquire(const ID& arID, void (&arFunctor)(const Entry&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1427b6bc0
Entry* REntryCache::Acquire(const ID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        AcquireReadCtrl(uiSpins.n);
        Entry** ppresult = BSResource_REntryCache_Search_BSPrecomputedVisibility(this, arID, &BSResource_REntryCache_deadbeef_BSPrecomputedVisibility);
        if (ppresult) {
            Entry* pFound = *ppresult;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_BSPrecomputedVisibility);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_BSPrecomputedVisibility(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_BSPrecomputedVisibility(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppresult = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry** newTable = (Entry**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t ui = 0; ui < uiCapacity; ++ui) {
                Entry* e = pTable[ui];
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BSPrecomputedVisibility) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            Entry* e = (Entry*)operator new(sizeof(Entry));
            if (e) {
                BSResource_EntryBase_ctor_BSResourceEntryDB(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_BSPrecomputedVisibility_CellVisibilityData

// @f4 0x1427b6f50  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_fdd9da55 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
};
namespace BSPrecomputedVisibility {
class CellVisibilityData;
namespace BSVisDB {
struct DBTraits;
}
} // namespace BSPrecomputedVisibility
namespace BSResource {
typedef EntryCacheTraits<
    BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData>,
    EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,
                  EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_fdd9da55a7f0aab0873dd2156f6b52fd {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry BSResource_REntryCache_deadbeef_BSPrecomputedVisibility;
ResourceEntry **BSResource_REntryCache_Search_BSPrecomputedVisibility(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_BSPrecomputedVisibility(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_BSPrecomputedVisibility(Cache *);

// src: PC_PDB_2019 0x1427b6f50
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_fdd9da55a7f0aab0873dd2156f6b52fd>(
    const ID &arID, const lambda_fdd9da55a7f0aab0873dd2156f6b52fd &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_BSPrecomputedVisibility(this, arID, &BSResource_REntryCache_deadbeef_BSPrecomputedVisibility);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_BSPrecomputedVisibility;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_BSPrecomputedVisibility(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_BSPrecomputedVisibility(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned ui = 0; ui < TableSize; ++ui) {
        ResourceEntry *const &old = ppTable[ui];
        if (old && old != &BSResource_REntryCache_deadbeef_BSPrecomputedVisibility)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_fdd9da55

// @f4 0x1427b7310  bscore/bstintrusiverbtree.h:45
// src: PDB 1.10.155 name BSTIntrusiveRBTree::Iterate; description (ours): finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight(const uintptr_t* apNode) {
    const uintptr_t* result = nullptr;
    if (apNode) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(apNode[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    apNode = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return apNode;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(apNode[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(apNode)) {
                result = parent;
            } else {
                apNode = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x1427b7380  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_30730e65 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry {
    uint8_t field_00[0x18];
    BSResource_Entry* pNext;
};

struct BSResource_EntryQueue {
    long Lock;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

struct BSResource_EntryBucketQueue {
    BSResource_EntryQueue Buckets[32];
    long uiStep;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_BSPrecomputedVisibility(void* target, BSResource_Entry* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_30730e65(BSResource_EntryBucketQueue* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->uiStep;
    } while (_InterlockedCompareExchange(&ring->uiStep, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    BSResource_EntryQueue* bucket = &ring->Buckets[index];
    BSResource_Entry* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&bucket->Lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        BSResource_Entry* first = bucket->pHead;
        bool found;
        if (first) {
            node = first;
            bucket->pHead = first->pNext;
            first->pNext = 0;
            found = true;
            if (!bucket->pHead)
                bucket->ppTail = &bucket->pHead;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->Lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_BSPrecomputedVisibility(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_30730e65

// @f4 0x1427b7470  bscore/bstintrusiverbtree.h:547
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSVisDB_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSVisDB(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSVisDB(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* ptemp = (*arpParent)->right;
    if (ptemp->IsRed()) {
        ptemp->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        ptemp = (*arpParent)->right;
    }
    TreeNode* outer = ptemp->right;
    TreeNode* ptempChild0 = ptemp->left;
    if ((!ptempChild0 || ptempChild0->IsBlack()) && (!outer || outer->IsBlack())) {
        ptemp->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            ptempChild0->SetBlack();
            ptemp->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSVisDB_2(arpTreeRoot, ptemp);
            ptemp = (*arpParent)->right;
        }
        ptemp->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (ptemp->right)
            ptemp->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSVisDB(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}

// @f4 0x1427b75b0  bscore/bstintrusiverbtree.h:547
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSVisDB(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSVisDB_2(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSVisDB_2(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* ptemp = (*arpParent)->left;
    if (ptemp->IsRed()) {
        ptemp->SetBlack();
        (*arpParent)->SetRed();
        RotateRight(arpTreeRoot, *arpParent);
        ptemp = (*arpParent)->left;
    }
    TreeNode* outer = ptemp->left;
    TreeNode* ptempChild0 = ptemp->right;
    if ((!ptempChild0 || ptempChild0->IsBlack()) && (!outer || outer->IsBlack())) {
        ptemp->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            ptempChild0->SetBlack();
            ptemp->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSVisDB(arpTreeRoot, ptemp);
            ptemp = (*arpParent)->left;
        }
        ptemp->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (ptemp->left)
            ptemp->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSVisDB_2(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}

// @f4 0x1427b76f0  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BSVisDB(RbTree* arpTreeRoot, RbNode** apNode, RbNode** apParent, RbNode* apGrandparent) {
    RbNode* puncle = apGrandparent->m_right;
    if (puncle != 0 && (unsigned char)(puncle->m_colorByte ^ 1) & 1) {
        (*apParent)->m_parentColor |= 1;
        puncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(apGrandparent->m_parentColor & ~(unsigned __int64)1);
        *apParent = grand;
        if (grand == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->m_parentColor &= ~(unsigned __int64)1;
        return (*apParent)->m_color;
    }

    RbNode* n = *apParent;
    if (*apNode == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            arpTreeRoot->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *apNode;
        RbNode* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    RbNode* top = *apParent;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = apGrandparent->m_parentColor;
    RbNode* l = apGrandparent->m_left;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = apGrandparent;
    apGrandparent->m_parentColor &= 1;
    apGrandparent->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)apGrandparent;
    }
    if (parent2 == 0)
        arpTreeRoot->m_root = l;
    else if (((RbNode*)parent2)->m_right == apGrandparent)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x1427b7840  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BSVisDB_2(RbTree* arpTreeRoot, RbNode** apNode, RbNode** apParent, RbNode* apGrandparent) {
    RbNode* puncle = apGrandparent->m_left;
    if (puncle != 0 && (unsigned char)(puncle->m_colorByte ^ 1) & 1) {
        (*apParent)->m_parentColor |= 1;
        puncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(apGrandparent->m_parentColor & ~(unsigned __int64)1);
        *apParent = grand;
        if (grand == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->m_parentColor &= ~(unsigned __int64)1;
        return (*apParent)->m_color;
    }

    RbNode* n = *apParent;
    if (*apNode == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            arpTreeRoot->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *apNode;
        RbNode* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    RbNode* top = *apParent;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = apGrandparent->m_parentColor;
    RbNode* l = apGrandparent->m_right;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = apGrandparent;
    apGrandparent->m_parentColor &= 1;
    apGrandparent->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)apGrandparent;
    }
    if (parent2 == 0)
        arpTreeRoot->m_root = l;
    else if (((RbNode*)parent2)->m_left == apGrandparent)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x1427b7990  bscore/bstintrusiverbtree.h:436
struct TaggedTreeNo {
    uintptr_t KeyHigh;
    uintptr_t KeyLow;
    TaggedTreeNo* pLeft;
    TaggedTreeNo* pRight;
    uintptr_t ppRoot;
    uintptr_t ParentAndBlack;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNo*& arpTreeRoot, TaggedTreeNo* apNode)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNo* pnewRotationRoot = apNode->pRight;
    TaggedTreeNo* parent = reinterpret_cast<TaggedTreeNo*>(apNode->ParentAndBlack & ~colorMask);
    TaggedTreeNo* middle = pnewRotationRoot->pLeft;

    pnewRotationRoot->pLeft = apNode;
    apNode->ParentAndBlack &= colorMask;
    apNode->ParentAndBlack |= reinterpret_cast<uintptr_t>(pnewRotationRoot);
    apNode->pRight = middle;
    if (middle) {
        middle->ParentAndBlack &= colorMask;
        middle->ParentAndBlack |= reinterpret_cast<uintptr_t>(apNode);
    }

    if (!parent) {
        arpTreeRoot = pnewRotationRoot;
    } else if (parent->pLeft == apNode) {
        parent->pLeft = pnewRotationRoot;
    } else {
        parent->pRight = pnewRotationRoot;
    }

    pnewRotationRoot->ParentAndBlack &= colorMask;
    pnewRotationRoot->ParentAndBlack |= reinterpret_cast<uintptr_t>(parent);
}

// @f4 0x1427b7a00  bscore/bstintrusiverbtree.h:436
namespace ns_RotateTreeRightWithParentTagAt28 {
struct StreamRequest   // the members used here
{
    char pad00[0x10];
    StreamRequest* pLeft;   // 0x10
    StreamRequest* pRight;   // 0x18
    char pad20[0x8];
    unsigned __int64 ParentAndBlack;   // 0x28
};

// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28(uintptr_t* arpTreeRoot, StreamRequest* apNode) {
    StreamRequest* pnewRotationRoot = apNode->pLeft;
    const uintptr_t oldParentAndColor = apNode->ParentAndBlack;
    StreamRequest* moved = pnewRotationRoot->pRight;
    pnewRotationRoot->pRight = apNode;
    apNode->ParentAndBlack = (apNode->ParentAndBlack & 1) | reinterpret_cast<uintptr_t>(pnewRotationRoot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    apNode->pLeft = moved;
    if (moved) {
        StreamRequest* child = moved;
        child->ParentAndBlack = (child->ParentAndBlack & 1) | reinterpret_cast<uintptr_t>(apNode);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    StreamRequest* replacement = pnewRotationRoot;
    StreamRequest* original = apNode;
    if (!parent) {
        *arpTreeRoot = reinterpret_cast<uintptr_t>(replacement);
    } else if (parent[3] == reinterpret_cast<uintptr_t>(original)) {
        parent[3] = reinterpret_cast<uintptr_t>(replacement);
    } else {
        parent[2] = reinterpret_cast<uintptr_t>(replacement);
    }
    pnewRotationRoot->ParentAndBlack = (pnewRotationRoot->ParentAndBlack & 1) | oldParent;
}
}   // namespace ns_RotateTreeRightWithParentTagAt28

// @f4 0x1427b7a70  bsresource/bsresourcestreamer.h:24
namespace ns_BSResource_StreamRequestGetStreamKey_BSPrecomputedVisibility {
// Hands out a value.  src: reasoned name
struct StreamBase {
    virtual void Unknown00();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void* DoGetKey() = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct BSResource_Entry {
    char unknown000[0x10];
    StreamBase* pStream;

    void* BSResource_StreamRequestGetStreamKey_BSPrecomputedVisibility();
};

// The part's value, or null when there is no part.
void* BSResource_Entry::BSResource_StreamRequestGetStreamKey_BSPrecomputedVisibility()
{
    return pStream ? pStream->DoGetKey() : 0;
}
}   // namespace ns_BSResource_StreamRequestGetStreamKey_BSPrecomputedVisibility

// @f4 0x1427b7a90  VC/type_traits:1790
void* std_move_BSTSmartPointer(void* _Arg) {
    return _Arg;
}

// @f4 0x1427b7aa0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSPrecomputedVisibility {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* pCurrAddPos;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSPrecomputedVisibility(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->pCurrAddPos = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSPrecomputedVisibility

// @f4 0x1427b7b50  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_BSPrecomputedVisibility {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*, const BSResource::ID&);

struct Object
{
    uint8_t pad0[0x18];
    void* pNext;
    void* Data;
    int32_t field3;
};

void* BSResource_Entry_ctor_BSPrecomputedVisibility(void* apArg1, const BSResource::ID& arNameID)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1, arNameID);
    Object* obj = static_cast<Object*>(apArg1);
    obj->pNext = nullptr;
    obj->Data = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_BSPrecomputedVisibility

// @f4 0x1427b7bb0  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BSPrecomputedVisibility(void* p);
extern "C" uint8_t BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_BSVisDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x2980];
    Base1() { BSResource_EntryDBBase_ctor_BSPrecomputedVisibility(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x2a80);
    BSTSingletonSDMBase_pinstanceS_BSVisDB = b ? (Derived*)((char*)b - 0x2a80) : 0;
    vtbl = BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_ctor

// @f4 0x1427b7c20  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BSPrecomputedVisibility {
extern "C" {
void* BSResource_DAP_Allocate(uint64_t size);
void* memset_2(void* dst, int val, uint64_t size);
void BSResource_Streamer_ctor_BSPrecomputedVisibility(void* streamer);
}

namespace BSResource {

struct VolInt {
    volatile uint32_t v;
    explicit VolInt(uint32_t x) : v(x) {}
};

struct Queue {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache {
    VolInt kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache() : kLock(VolInt(0).v) {
        void* tbl = BSResource_DAP_Allocate(0x200);
        ppTable = tbl;
        uiCapacity = 0x40;
        uiTombstones = 0;
        uiCount = 0;
        uiMinCap = 0x10;
        uiMaxLoad = 0;
        memset_2(tbl, 0, 0x200);
    }
};

struct Streamer {
    uint8_t raw[0x2500];
    Streamer() { BSResource_Streamer_ctor_BSPrecomputedVisibility(this); }
};

struct EntryDBBase {
    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    uint8_t bAllowDeadLoadSkipping;
    uint8_t pad0d[0x73];
    REntryCache kCache;
    uint8_t padA8[0x58];
    Streamer EStreamer;
    Queue ReleaseQueue_Buckets[32];
    uint32_t ReleaseQueue_uiStep;

    EntryDBBase();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x1427b7c20
EntryDBBase::EntryDBBase()
    : pRootLocation(0), ResourcePriorityBase(8), bAllowDeadLoadSkipping(0), ReleaseQueue_uiStep(0)
{
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ctor_BSPrecomputedVisibility

// @f4 0x1427b7d00
void BSTLocklessQueue_ObjQueueBase_ctor_BSPrecomputedVisibility(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSPrecomputedVisibility(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSPrecomputedVisibility(apThis);
	return apThis;
}

// @f4 0x1427b7d20  bscore/bstlocklessqueue.h:386
namespace VisibilityStreaming {

struct StreamRequest {
    unsigned __int64 KeyHigh, KeyLow;
    StreamRequest *pLeft, *pRight, **ppRoot;
    unsigned __int64 ParentAndBlack;
    StreamRequest** ppTableSlot;
    void* entry;
    StreamRequest() : KeyHigh(-1), KeyLow(-1), pLeft(0), pRight(0), ppRoot(0),
        ParentAndBlack(0), ppTableSlot(0), entry(0) {}
};

struct PointerQueue {
    StreamRequest* QueueA[128];
    __declspec(align(128)) volatile unsigned uiQueueStart;
    __declspec(align(128)) volatile unsigned uiQueueFetched;
    __declspec(align(128)) volatile unsigned uiQueueEnd;
    __declspec(align(128)) volatile unsigned uiQueueAlloced;

    PointerQueue() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSPrecomputedVisibility(PointerQueue*, StreamRequest*);

struct VisibilityRequestQueue {
    StreamRequest ObjectA[64];
    PointerQueue queued;
    PointerQueue Free;

    VisibilityRequestQueue();
};

// src: INFERRED fixed storage and paired producer-consumer queues
VisibilityRequestQueue::VisibilityRequestQueue() {
    for (unsigned i = 0; i < 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BSPrecomputedVisibility(&Free, &ObjectA[i]);
}

}

// @f4 0x1427b7f30  bscore/bstlocklessqueue.h:193
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_BSPrecomputedVisibility(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}

// @f4 0x1427b7f70  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_BSPrecomputedVisibility {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct BSTAtomicValue_unsigned_int {
    volatile uint32_t Value;
    BSTAtomicValue_unsigned_int(const CounterInit& init) : Value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct BSResource_REntryCache {
    BSTAtomicValue_unsigned_int Ctrl;
    void** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    BSResource_REntryCache();
};

BSResource_REntryCache::BSResource_REntryCache()
    : Ctrl(CounterInit(0))
{
    ppTable = (void**)BSResource_DAP_Allocate(0x200);
    TableSize = 0x40;
    TombstoneCount = 0;
    Active = 0;
    MaxActive = 0x10;
    Misses = 0;
    memset(ppTable, 0, 0x200);
}
}   // namespace ns_BSResource_REntryCache_ctor_BSPrecomputedVisibility

// @f4 0x1427b7fe0  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_BSPrecomputedVisibility {
// One eight-byte slot of the element arrays.  src: reasoned name
struct Element {
    void* pData; // +0x00
};

// An array entry: a key word and the element it owns.  src: reasoned name
struct Entry {
    uint64_t key;  // +0x00
    Element value; // +0x08
};

// A pair of handles, -1 while unset.  src: reasoned name
struct BSResource_StreamerTraits_StreamRequest {
    int64_t KeyHigh;  // +0x00
    int64_t KeyLow; // +0x08
};

// The object being initialised.  src: reasoned name
struct BSResource_Streamer {
    uint8_t pTableA[0x400]; // +0x0000
    uint8_t sub[0x400];    // +0x0400
    uint8_t gap0800[0x2000 - 0x800];
    Entry CArgsA[64];   // +0x2000
    uint32_t SchedProtect;  // +0x2400
    uint8_t pad2404[0x2440 - 0x2404];
    BSResource_StreamerTraits_StreamRequest handles; // +0x2440
    void* RescheduleSearchRequest_pLeft;        // +0x2450
    void* RescheduleSearchRequest_pRight;        // +0x2458
    void* RescheduleSearchRequest_ppRoot;        // +0x2460
    void* RescheduleSearchRequest_ParentAndBlack;        // +0x2468
    void* RescheduleSearchRequest_ppTableSlot;        // +0x2470
    void* RescheduleSearchRequest_pEntry;        // +0x2478
    uint32_t IDGen; // +0x2480
    uint8_t pad2484[4];
    void* pRoot;  // +0x2488
    void* pLowest;  // +0x2490
    void* pTombstone;  // +0x2498
    uint32_t TableActive; // +0x24a0
};

// Initialises the array member at +0x400.  src: reasoned name
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_BSPrecomputedVisibility(void* array);

// Initialises one element.  src: reasoned name
extern "C" void BSFixedString_ctor(void* element);

// The class descriptor recorded at +0x2498.  src: reasoned name
extern "C" uint8_t BSResource_Streamer_deadbeef_BSPrecomputedVisibility[];

// Builds the object: the two element arrays, the bookkeeping fields, the class
// descriptor and finally the zeroed buffer.  src: reasoned name
BSResource_Streamer* InitBigObject(BSResource_Streamer* self)
{
    BSTLocklessQueue_ObjQueueBase_ctor_BSPrecomputedVisibility(self->sub);

    Entry* entry = self->CArgsA;
    int32_t i = 63;
    do {
        BSFixedString_ctor(&entry->value);
        ++entry;
    } while (--i >= 0);

    self->SchedProtect = 0;
    self->RescheduleSearchRequest_pLeft = NULL;
    self->RescheduleSearchRequest_pRight = NULL;
    self->RescheduleSearchRequest_ppRoot = NULL;
    self->RescheduleSearchRequest_ParentAndBlack = NULL;
    self->RescheduleSearchRequest_ppTableSlot = NULL;
    self->RescheduleSearchRequest_pEntry = NULL;

    BSResource_StreamerTraits_StreamRequest* handles = &self->handles;
    handles->KeyHigh = -1;
    handles->KeyLow = -1;

    self->pTombstone = BSResource_Streamer_deadbeef_BSPrecomputedVisibility;

    self->IDGen = 0;
    self->pRoot = NULL;
    self->pLowest = NULL;
    self->TableActive = 0;

    self->handles.KeyHigh = 0;
    self->handles.KeyLow = 0;

    memset(self->pTableA, 0, sizeof(self->pTableA));

    return self;
}
}   // namespace ns_BSResource_Streamer_ctor_BSPrecomputedVisibility

// @f4 0x1427b80e0  bsresource/BSResourceEntryDB.h:436
void BSFixedString_ctor_2(void*);

void* BSResource_EntryDBTraits_CArgs_ctor_BSPrecomputedVisibility_BSVisDB_ArgsType(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor_2(ptr);
    return apArg1;
}

// @f4 0x1427b8100  bsresource/BSResourceEntryDB.h:440
void BSFixedString_ctor_2(void*, void*);

void* BSResource_EntryDBTraits_CArgs_ctor_BSPrecomputedVisibility_BSVisDB_BSVisDB(void* apArg1, void* arRhs)
{
    BSFixedString_ctor_2(reinterpret_cast<uint8_t*>(apArg1) + 8, reinterpret_cast<uint8_t*>(arRhs) + 8);
    return apArg1;
}

// @f4 0x1427b8120  bsresource/BSResourceEntryDB.h:432
void BSFixedString_ctor(void*);

void* BSResource_EntryDBTraits_CArgs_ctor_BSPrecomputedVisibility_BSVisDB_BSVisDB_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor(ptr);
    return apArg1;
}

// @f4 0x1427b81b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSPrecomputedVisibility {
struct BSTObjectArena_Page {
    void* cBuffer[128];
    BSTObjectArena_Page* pNext; // +0x400
};

struct BSTObjectArena;
void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* queue, BSTObjectArena_Page* block);
void BSTObjectArenaScrapAllocBase_dtor(BSTObjectArena* queue);

struct BSTObjectArena {
    void ReleaseBlock(BSTObjectArena_Page* block)
    {
        BSTObjectArena_Page* next = block->pNext;
        if (block == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        pHead = next;
    }

    void ReleaseHead()
    {
        BSTObjectArena_Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        pHead = next;
    }

    void* pScrapHeap;        // +0x00
    BSTObjectArena_Page* pHead;       // +0x08
    BSTObjectArena_Page** ppTail;  // +0x10
    BSTObjectArena_Page* pCurr;       // +0x18
    BSTObjectArena_Page* pAvail; // +0x20
    void* pCurrAddPos;        // +0x28
    char* pCurrHeadPos;           // +0x30
    uint32_t Size;         // +0x38
};

void BSTObjectArena_dtor_BSPrecomputedVisibility(BSTObjectArena* queue)
{
    while (queue->Size) {
        BSTObjectArena_Page* block = queue->pHead;
        queue->pCurrHeadPos += 8;
        if (queue->pCurrHeadPos >= (char*)&block->pNext)
            queue->ReleaseBlock(block);
        --queue->Size;
    }
    while (queue->pHead)
        queue->ReleaseHead();
    queue->pCurr = 0;
    queue->pCurrAddPos = 0;
    queue->pCurrHeadPos = 0;
    queue->ppTail = &queue->pHead;
    while (queue->pAvail) {
        BSTObjectArena_Page* next = queue->pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->pAvail);
        queue->pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_BSPrecomputedVisibility

// @f4 0x1427b8310  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_dtor {
struct Object;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* ECache_ppTable;
    uint8_t pad90[0x2478];
    unsigned char m2508;
    uint8_t pad2509[0xf7];
    unsigned char m2600;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 BSTSingletonSDMBase_pinstanceS_BSVisDB;
extern unsigned char BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_vftable[];
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);
void BSResource_EntryBucketQueue_Process_lambda_30730e65(void*, void*);
void BSResource_REntryCache_Clear_BSPrecomputedVisibility(void*);
void BSResource_EntryDBBase_EmptyLoadQueue_BSPrecomputedVisibility(void*);

void BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_dtor(Object* apArg1)
{
    apArg1->m0 = BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_vftable;
    Object3* sub2 = (Object3*)&apArg1->m100;
    BSResource_EntryDBBase_EmptyLoadQueue_BSPrecomputedVisibility(sub2);
    __int64 cur;
    {
        void* tmp = sub2;
        cur = 0x20;
        do
        {
            BSResource_EntryBucketQueue_Process_lambda_30730e65(&sub2->m2600, &tmp);
            --cur;
        } while ((cur) != 0);
    }
    BSTSingletonSDMBase_pinstanceS_BSVisDB = cur;
    int cur3 = 0x3f;
    Object4* cur2 = (Object4*)&sub2->m2508;
    do
    {
        --cur2;
        BSFixedString_dtor(cur2);
        --cur3;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear_BSPrecomputedVisibility(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->ECache_ppTable);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_dtor

// @f4 0x1427b83d0  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BSPrecomputedVisibility {
struct Entry {
    char data[0x10];
};
struct BSResource_EntryDBBase {
    char pad00[0x80];
    char member[8];                 // 80
    void* ECache_ppTable;                    // 88
    char pad90[0x2078];
    Entry entries[64];    // 2108
};
void BSFixedString_dtor(void* member);
void BSResource_REntryCache_Clear_BSPrecomputedVisibility(void* member);
void BSResource_DAP_Deallocate(void* child);

// Releases the 64 entries at +0x2108 (last first), then the member at +0x80 and the child at +0x88.
void BSResource_EntryDBBase_dtor_BSPrecomputedVisibility(BSResource_EntryDBBase* object)
{
    int count = 63;
    Entry* entry = object->entries + 64;
    do {
        --entry;
        BSFixedString_dtor(entry);
    } while (--count >= 0);
    BSResource_REntryCache_Clear_BSPrecomputedVisibility(object->member);
    BSResource_DAP_Deallocate(object->ECache_ppTable);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BSPrecomputedVisibility

// @f4 0x1427b8460  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_BSPrecomputedVisibility {
class BSResource_REntryCache {
public:
    uint8_t pad0[0x8];
    void* ppTable;
};

void BSResource_REntryCache_Clear_BSPrecomputedVisibility(BSResource_REntryCache* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_BSPrecomputedVisibility(BSResource_REntryCache* object)
{
    BSResource_REntryCache_Clear_BSPrecomputedVisibility(object);
    BSResource_DAP_Deallocate(object->ppTable);
}
}   // namespace ns_BSResource_REntryCache_dtor_BSPrecomputedVisibility

// @f4 0x1427b8480  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_BSPrecomputedVisibility {
struct Entry {
    char data[0x10];
};
struct Object {
    char pad00[0x2008];
    Entry entries[64];  // 2008
};
void BSFixedString_dtor(void* member);

// Releases the 64 entries at +0x2008, last first.
void BSResource_Streamer_dtor_BSPrecomputedVisibility(Object* object)
{
    int count = 63;
    Entry* entry = object->entries + 64;
    do {
        --entry;
        BSFixedString_dtor(entry);
    } while (--count >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_BSPrecomputedVisibility

// @f4 0x1427b84d0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSVisDB {
struct BSPrecomputedVisibility_CellVisibilityData : public BSIntrusiveRefCounted
{};

struct ResourcePointer
{
    BSPrecomputedVisibility_CellVisibilityData* resource;

    ResourcePointer& BSTSmartPointer_operator_assign_BSVisDB(BSPrecomputedVisibility_CellVisibilityData* replacement);
};

void BSPrecomputedVisibility_CellVisibilityData_dtor(BSPrecomputedVisibility_CellVisibilityData* resource);

ResourcePointer& ResourcePointer::BSTSmartPointer_operator_assign_BSVisDB(BSPrecomputedVisibility_CellVisibilityData* apRhs)
{
    BSPrecomputedVisibility_CellVisibilityData* previous = resource;
    if (apRhs != previous)
    {
        resource = BSTSmartPointerIntrusiveRefCount<BSPrecomputedVisibility_CellVisibilityData>::Acquire(apRhs);

        if (previous && !_InterlockedDecrement(&previous->uiRefCount))
        {
            BSPrecomputedVisibility_CellVisibilityData_dtor(previous);
            MemoryManager::Instance().Deallocate(previous, false);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSVisDB

// @f4 0x1427b8540  bsresource/BSResourceEntryDB.h:444
void BSFixedString_operator_assign(void*, void*);

void* BSResource_EntryDBTraits_CArgs_operator_assign_BSPrecomputedVisibility(void* apArg1, void* arRhs)
{
    BSFixedString_operator_assign(reinterpret_cast<uint8_t*>(apArg1) + 8, reinterpret_cast<uint8_t*>(arRhs) + 8);
    return apArg1;
}

// @f4 0x1427b86c0
namespace ns_BSResource_EntryDB_scalar_deleting_dtor_BSPrecomputedVisibility {
// The engine heap manager (an incomplete type: only its address is taken).
struct HeapManager;

struct PooledObject
{
    uint64_t unk00;

    void BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_dtor();
    PooledObject* BSResource_EntryDB_scalar_deleting_dtor_BSPrecomputedVisibility(uint32_t flags);
};

// Deleting destructor: runs the destructor, then frees the block to the engine heap when flags has 0x1 set.
PooledObject* PooledObject::BSResource_EntryDB_scalar_deleting_dtor_BSPrecomputedVisibility(uint32_t flags)
{
    BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_dtor();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_BSResource_EntryDB_scalar_deleting_dtor_BSPrecomputedVisibility

// @f4 0x1427b8720
void BSFixedString_dtor(void*, int);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSPrecomputedVisibility(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator delete(apArg1);
    }
    return apArg1;
}

// @f4 0x1427b8790  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_BSPrecomputedVisibility {
struct Node
{
    uint8_t unknown000[0x38];
    void* target;
};

struct Entry
{
    uint8_t unknown000[0x10];
};

struct Storage
{
    uint8_t unknown000[0x2008];
    Entry entries[1];
};

struct Heap
{
    uint8_t unknown000[8];
    void* NameText;
};

extern "C" void* BSFixedString_operator_assign(void* destination, void* source, Heap* heap);

void* BSResource_Streamer_AcquireEntry_BSPrecomputedVisibility(uint8_t* begin, uint8_t* apReq, Heap* arArgs)
{
    void* presult = ((Node*)apReq)->target;
    BSFixedString_operator_assign(&arArgs->NameText, &((Storage*)begin)->entries[(uint32_t)((apReq - begin - 0x400) >> 6)], arArgs);
    ((Node*)apReq)->target = nullptr;
    return presult;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BSPrecomputedVisibility

// @f4 0x1427b87e0  bsresource/bsresourceentrycache.h:562
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BSPrecomputedVisibility(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void AcquireReadCtrl() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arg) {
    AcquireReadCtrl();
    BSResource_REntryCache_AcquireIfExistImpl_BSPrecomputedVisibility(this, arg);
    _InterlockedDecrement(&lock.v);
}

// @f4 0x1427b8890  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSPrecomputedVisibility {
struct ID
{
    uint32_t uiFile;    // 00
    uint32_t uiExt;    // 04
    uint32_t uiDir; // 08

    uint64_t Wide() const { return ((uint64_t)uiExt << 32) | uiFile; }
    bool operator==(const ID& a_rhs) const { return (Wide() == a_rhs.Wide()) & (uiDir == a_rhs.uiDir); }
};

struct Entry
{
    ID NameID;                // 00
    volatile long Ctrl; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_BSPrecomputedVisibility;

Entry** BSResource_REntryCache_Search_BSPrecomputedVisibility(void* a_map, const ID* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BSPrecomputedVisibility(void* a_map, const ID* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BSPrecomputedVisibility(a_map, arID, &BSResource_REntryCache_deadbeef_BSPrecomputedVisibility);
    if (slot) {
        Entry* pentry = *slot;
        if (pentry && pentry != &BSResource_REntryCache_deadbeef_BSPrecomputedVisibility && pentry->NameID == *arID) {
            _InterlockedIncrement(&pentry->Ctrl);
            _mm_mfence();
            result = pentry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSPrecomputedVisibility

// @f4 0x1427b8910  bsresource/bsresourceentrycache.h:92
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void BSResource_REntryCache_AcquireReadCtrl_BSPrecomputedVisibility(volatile long* lock, BSSafeSleep* arSleeper)
{
    unsigned int oldCount = *lock;
    oldCount &= 0x7fffffff;
    for (;;)
    {
        long comparand = oldCount;
        long exchange = oldCount + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == oldCount)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = arSleeper->uiCounter;
            if (n < 10000)
            {
                arSleeper->uiCounter = n + 1;
                Sleep(0);
                oldCount = *lock;
            }
            else
            {
                Sleep(1);
                oldCount = *lock;
            }
        }
        else
        {
            oldCount = prev;
        }
        oldCount &= 0x7fffffff;
    }
}

// @f4 0x1427b89a0  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSPrecomputedVisibility {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCounter;

	void Wait()
	{
		if (uiCounter < 10000)
		{
			++uiCounter;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_BSPrecomputedVisibility(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSPrecomputedVisibility

// @f4 0x1427b8a20  bscore/BSTObjectArena.h:176
void** BSTObjectArena_Reserve_BSPrecomputedVisibility(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BSPrecomputedVisibility(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_BSPrecomputedVisibility(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}

// @f4 0x1427b8a50  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSPrecomputedVisibility {
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[0x80];
    volatile long uiQueueStart;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long uiQueueFetched;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long uiQueueEnd;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long uiQueueAlloced;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSPrecomputedVisibility(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Add_BSPrecomputedVisibility(void* apElement) {
    unsigned int i;
    for (i = uiQueueAlloced; ; i = uiQueueAlloced) {
        if (((uiQueueFetched ^ (i + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&uiQueueAlloced, i + 1, i) == i) {
            break;
        }
    }
    QueueA[i & 0x7f] = apElement;
    unsigned int j = uiQueueEnd;
    if (QueueA[j & 0x7f]) {
        do {
            if (uiQueueEnd == uiQueueAlloced) {
                break;
            }
            if (_InterlockedCompareExchange(&uiQueueEnd, j + 1, j) != j) {
                break;
            }
            j = uiQueueEnd;
        } while (QueueA[j & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSPrecomputedVisibility

// @f4 0x1427b8b60  bscore/BSTObjectArena.h:554
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->pCurrAddPos;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->pCurrHeadPos : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_BSPrecomputedVisibility(Container* container, Cursor* result)
{
    *result = container->pCurrHeadPos == container->pCurrAddPos ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1427b8bd0  bsresource/BSResourceEntryDB.h:615
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSPrecomputedVisibility {
// The record whose member at +0x20 is handed on.
struct Recordb8bd0
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextb8bd0
{
	void* m_value;  // 00

	~Contextb8bd0() {}
};

void BSPrecomputedVisibility_BSVisDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BSPrecomputedVisibility(Contextb8bd0 a_context, void* arspCurr, void* apNameText, void* arUserArgs, Recordb8bd0* apEntry)
{
	BSPrecomputedVisibility_BSVisDB_DBTraits_Create(arspCurr, apNameText, arUserArgs, &apEntry->m_member);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSPrecomputedVisibility

// @f4 0x1427b8c10  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_BSPrecomputedVisibility {
extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSPrecomputedVisibility(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSPrecomputedVisibility(this, apEntry);
    }
};

struct BSResource_EntryBucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[1216];
    BSResource_EntryBucketQueue ReleaseQueue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1427b8c10
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == BSResource::EntryDBBaseUtil_TryFailAction::TFA_RELEASE) {
        ReleaseQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BSPrecomputedVisibility

// @f4 0x1427b8c60  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BSPrecomputedVisibility(void*);

void BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BSPrecomputedVisibility(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_CancelLoads

// @f4 0x1427b8c70  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSPrecomputedVisibility {
// One block of the arena: 128 slots, then the link to the next block.
struct BSTObjectArena_Page
{
    void* cBuffer[128];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    BSTObjectArena_Page* pHead;        // 08: oldest block
    BSTObjectArena_Page** ppTail;   // 10
    BSTObjectArena_Page* pCurr;     // 18: block being filled
    BSTObjectArena_Page* pAvail;   // 20
    void** pCurrAddPos;        // 28
    void** pCurrHeadPos;         // 30
    uint32_t Size;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* arena, BSTObjectArena_Page* page);

inline void ReleaseHead(BSTObjectArena* arena, BSTObjectArena_Page* page, BSTObjectArena_Page* next, bool release)
{
    if (page == arena->pCurr) {
        arena->pCurrAddPos = 0;
        arena->pCurrHeadPos = 0;
        arena->ppTail = &arena->pHead;
        arena->pCurr = 0;
    } else {
        arena->pCurrHeadPos = next->cBuffer;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->pNext = arena->pAvail;
        arena->pAvail = arena->pHead;
    }
    arena->pHead = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_BSPrecomputedVisibility(BSTObjectArena* arena, bool abFreeMemory)
{
    while (arena->Size) {
        BSTObjectArena_Page* page = arena->pHead;
        ++arena->pCurrHeadPos;
        if (arena->pCurrHeadPos >= page->cBuffer + 128) {
            BSTObjectArena_Page* next = page->pNext;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->Size;
    }
    while (arena->pHead) {
        BSTObjectArena_Page* next = arena->pHead->pNext;
        ReleaseHead(arena, arena->pHead, next, abFreeMemory);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    if (abFreeMemory) {
    while (arena->pAvail) {
        BSTObjectArena_Page* pnext = arena->pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->pAvail);
        arena->pAvail = pnext;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSPrecomputedVisibility

// @f4 0x1427b8dc0  bscore/bstlocklessqueue.h:202
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_BSPrecomputedVisibility(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}

// @f4 0x1427b8e00  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_BSPrecomputedVisibility {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCounter;

	void Wait()
	{
		if (uiCounter < 10000)
		{
			++uiCounter;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct BSTAtomicValue_unsigned_int
{
	volatile long Value;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&Value, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&Value, aiValue);
	}
};

struct BSResource_REntryCache
{
	BSTAtomicValue_unsigned_int kCtrl;
	void** ppTable;
	unsigned int TableSize;
	unsigned int TombstoneCount;
	unsigned int Active;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_BSPrecomputedVisibility(BSResource_REntryCache* apThis)
{
	BSSafeSleep sleeper;
	sleeper.uiCounter = 0;
	apThis->AcquireWriteCtrl(sleeper);
	for (unsigned int ui = 0; ui < apThis->TableSize; ++ui)
		apThis->ppTable[ui] = 0;
	apThis->TombstoneCount = 0;
	apThis->Active = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_BSPrecomputedVisibility

// @f4 0x1427b8ec0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSPrecomputedVisibility {
// BSTObjectArena_ClearFront_BSPrecomputedVisibility: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct BSTObjectArena
{
    void BSTObjectArena_ClearFront_BSPrecomputedVisibility(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* pHead;
    SlotBlock** ppTail;
    SlotBlock* pCurr;
    SlotBlock* pAvail;
    void** pCurrAddPos;
    void** pCurrHeadPos;
    uint32_t Size;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* pool, SlotBlock* block);

void BSTObjectArena::BSTObjectArena_ClearFront_BSPrecomputedVisibility(bool abFreeMemory)
{
    ++pCurrHeadPos;
    if (pCurrHeadPos >= pHead->slots + 128)
    {
        SlotBlock* next = pHead->next;
        if (pHead == pCurr)
        {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        }
        else
        {
            pHead->next = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSPrecomputedVisibility

// @f4 0x1427b90e0  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_BSPrecomputedVisibility {
struct Triple
{
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct ID
{
    std::aligned_storage<0x18, 8>::type state;
};

struct Entry;
struct EntryStorage
{
    void* pNext;
    Entry* Data;
    uint32_t UserFlags;
};

struct ExtendedRecord
{
    ID header;
    EntryStorage entries;
};

ID* BSResource_EntryBase_ctor_BSResourceEntryDB(ID* header, const Triple& coordinates);

ExtendedRecord* BSResource_REntryCache_Create_BSPrecomputedVisibility(const void*, const Triple& arID)
{
    ExtendedRecord* record = static_cast<ExtendedRecord*>(
        operator new(sizeof(ExtendedRecord)));
    if (record)
    {
        BSResource_EntryBase_ctor_BSResourceEntryDB(&record->header, arID);
        record->entries.pNext = 0;
        record->entries.Data = 0;
        record->entries.UserFlags = 0;
        return record;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_BSPrecomputedVisibility

// @f4 0x1427b9160  bsresource/BSResourceEntryDB.h:1604
void BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_char(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_Demand(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned __int64 aArgs)
{
	BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_char(auiArg0 + 0x100, 0, arNameID, arResult, abCreateIfNotExist, aArgs);
}

// @f4 0x1427b9190  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_char {
struct BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_char_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire_BSPrecomputedVisibility_CellVisibilityData(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist_BSPrecomputedVisibility(void* table, void* key);
void* BSResource_REntryCache_Acquire_lambda_fdd9da55(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor_BSPrecomputedVisibility();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_operator_assign_BSPrecomputedVisibility(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry_BSPrecomputedVisibility(BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_char_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_char(BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_char_Owner* owner, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    void* entry;
    if (abCreateIfNotExist)
    {
        entry = BSResource_REntryCache_Acquire_BSPrecomputedVisibility_CellVisibilityData(&owner->table, arNameID, (void*)&BSResource_REntryCache_NoOpFunctor_BSPrecomputedVisibility);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist_BSPrecomputedVisibility(&owner->table, arNameID);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, arNameID))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_lambda_fdd9da55(&owner->table, arNameID, &args);
        }
        BSResource_SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return BSResource::EC_NOT_EXIST;
found:
    if (*arResult == entry)
        BSResource_RHandleType_operator_assign_BSPrecomputedVisibility(arResult, 0);
    return BSResource_EntryDBBase_DemandEntry_BSPrecomputedVisibility(owner, apNameText, entry, arResult, arUserArgs, abCreateIfNotExist);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_char

// @f4 0x1427b92a0  bsresource/BSResourceEntryDB.h:1078
void BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_char(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_ID(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned __int64 arUserArgs)
{
	BSResource_EntryDBBase_Demand_BSPrecomputedVisibility_BSVisDB_char(auiArg0, 0, arNameID, arResult, abCreateIfNotExist, arUserArgs);
}

// @f4 0x1427b92d0  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_BSPrecomputedVisibility {
// Reference-counted object (count word at +0xc, release through slot 0).
struct Stream {
    virtual ~Stream();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void DoGetKey();
    virtual void DoGetInfo();
    virtual void DoClone();
    virtual void DoRead();
    virtual void DoReadAt();
    virtual void DoWrite();
    virtual void DoSeek();
    virtual void DoSetEndOfStream();
    virtual void DoPrefetchAt();
    virtual void DoStartTaggedPrioritizedRead();
    virtual void DoWaitTags();
    virtual void DoPrefetchAll();
    virtual bool DoGetName(BSFixedString* name);

    uint32_t uiTotalSize;
    uint32_t uiFlags;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, Stream** found, int* state, uint8_t flag);
int BSResource_RHandleType_operator_assign_BSPrecomputedVisibility(void* owner, Context* second);
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BSPrecomputedVisibility_BSVisDB_DBTraits_Create(Stream** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry_BSPrecomputedVisibility(void* first, const char* apNameText, Context* apEntry, void* arResult, void* arUserArgs, uint8_t abSearchIfNoStream)
{
    Stream* pcurr = nullptr;
    int eaction = 0;
    int eresult = BSResource_EntryDBBaseUtil_DemandEntryAction(first, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_BSPrecomputedVisibility(arResult, apEntry);
    if (eaction == 1) {
        BSFixedString streamName;
        BSFixedString_ctor(&streamName);
        if (apNameText == nullptr || *apNameText == 0) {
            if (pcurr->DoGetName(&streamName)) {
                apNameText = BSFixedString_QString(&streamName);
            }
        }
        BSPrecomputedVisibility_BSVisDB_DBTraits_Create(&pcurr, apNameText, arUserArgs, &apEntry->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
        BSFixedString_dtor(&streamName);
    }
    Stream* owned = pcurr;
    if (owned) {
        uint32_t current = owned->uiFlags;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = _InterlockedCompareExchange(&owned->uiFlags, desired, seen);
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return eresult;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_BSPrecomputedVisibility

// @f4 0x1427b93f0  bsresource/BSResourceEntryDB.h:1371
void BSResource_EntryDBBase_PopIfSameOrBetter_BSPrecomputedVisibility(void *adjusted, void *value, bool flag);

void BSResource_EntryDB_DoLoadIfSameOrBetter_BSPrecomputedVisibility(void *object, void *aPriority) {
  BSResource_EntryDBBase_PopIfSameOrBetter_BSPrecomputedVisibility(static_cast<char *>(object) + 0x100, aPriority, true);
}

// @f4 0x1427b9400  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_DoMergeLoadsFromTo_BSPrecomputedVisibility {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_BSPrecomputedVisibility(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo_BSPrecomputedVisibility(Object* apArg1)
{
    BSResource_Streamer_Reschedule_BSPrecomputedVisibility(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_DoMergeLoadsFromTo_BSPrecomputedVisibility

// @f4 0x1427b9500  bsresource/BSResourceEntryDB.h:1691
void BSResource_EntryBucketQueue_Process_lambda_30730e65(void* arg0, void* arg1);

void BSResource_EntryDB_FlushReleases_BSPrecomputedVisibility(void* base)
{
    char* p = (char*)base + 0x100;
    void* local = p;
    BSResource_EntryBucketQueue_Process_lambda_30730e65(p + 0x2600, &local);
}

// @f4 0x1427b9540  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_BSPrecomputedVisibility {
struct BSTSmartPointer {
    void* pPtr;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_BSPrecomputedVisibility_CellVisibilityData(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_BSPrecomputedVisibility();
extern void* BSResource_REntryCache_AcquireIfExist_BSPrecomputedVisibility(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(BSTSmartPointer* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_fdd9da55(char* table, void* key, BSTSmartPointer** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_BSPrecomputedVisibility(Owner* owner, void* arNameID, void** arpEntry, bool abCreateIfNotExist)
{
    void* pentry;
    if (abCreateIfNotExist) {
        pentry = BSResource_REntryCache_Acquire_BSPrecomputedVisibility_CellVisibilityData(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_BSPrecomputedVisibility);
    } else {
        pentry = BSResource_REntryCache_AcquireIfExist_BSPrecomputedVisibility(&owner->table, arNameID);
        if (!pentry) {
            BSTSmartPointer handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.pPtr, arNameID)) {
                BSTSmartPointer* createStream = &handle;
                pentry = BSResource_REntryCache_Acquire_lambda_fdd9da55(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.pPtr);
        }
    }
    *arpEntry = pentry;
    return pentry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BSPrecomputedVisibility

// @f4 0x1427b9600  bscore/bstsingleton.h:184
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSVisDB[];
extern void* BSTSingletonSDMBase_pinstanceS_BSVisDB;
void* BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_ctor(void*);

void BSTSingletonSDM_InitSDM_BSVisDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BSVisDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSVisDB = BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSVisDB);
    }
}

// @f4 0x1427b9630  bscore/bstsingleton.h:101
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSVisDB[];
extern void* BSTSingletonSDMBase_pinstanceS_BSVisDB;
void* BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSVisDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BSVisDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSVisDB = BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSVisDB);
    }
}

// @f4 0x1427b9660  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_BSPrecomputedVisibility {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class M> class BSTSmartPointer {};
namespace BSPrecomputedVisibility { class CellVisibilityData; namespace BSVisDB { struct DBTraits {}; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >,
    64> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1427b9660
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool bfound = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            bfound = true;
        }
    } while (pcurrent && !bfound);

    if (!bfound) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* pgrandparent = Traits::RBTNodeAccess::GetParent(par);
                bool bdone = (par == pgrandparent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, pgrandparent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, pgrandparent);
                if (bdone) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BSPrecomputedVisibility

// @f4 0x1427b9870  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSVisDB {
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
};

extern BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BSVisDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSVisDB_global) {
        BSTSingletonSDMBase_pinstanceS_BSVisDB_global->~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BSVisDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSVisDB

// @f4 0x1427b98a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSVisDB {
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
};

extern BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BSVisDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>>>
struct BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSVisDB_global) {
        BSTSingletonSDMBase_pinstanceS_BSVisDB_global->~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BSVisDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSVisDB

// @f4 0x1427b9a70  bscore/bstlocklessqueue.h:289
// src: PDB 1.10.155 name BSTLocklessQueue::PtrMultiProdCons::Next.
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* QueueA[128];
    volatile long uiQueueStart;
    char pad804[0x7c];
    volatile long uiQueueFetched;
    char pad884[0x7c];
    volatile long uiQueueEnd;
};

// description (ours): (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* BSTLocklessQueue_PtrMultiProdCons_StreamRequest_128_Next(LockFreePointerRing* ring)
{
    unsigned int i = ring->uiQueueStart;
    for (;;) {
        if (i == ring->uiQueueEnd)
            return 0;
        if (_InterlockedCompareExchange(&ring->uiQueueStart, i + 1, i) == i)
            break;
        i = ring->uiQueueStart;
    }
    void* pelement = ring->QueueA[i & 0x7f];
    ring->QueueA[i & 0x7f] = 0;
    unsigned int j = ring->uiQueueFetched;
    while (!ring->QueueA[ring->uiQueueFetched & 0x7f]) {
        if (ring->uiQueueFetched == ring->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&ring->uiQueueFetched, j + 1, j) != j)
            break;
        j = ring->uiQueueFetched;
    }
    return pelement;
}

// @f4 0x1427b9b20  bsresource/bsresourceentrycache.h:69
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_BSPrecomputedVisibility()
{
}

// @f4 0x1427b9b30  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_BSPrecomputedVisibility(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}

// @f4 0x1427b9b40  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_BSPrecomputedVisibility(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}

// @f4 0x1427b9d00  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BSPrecomputedVisibility {
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* data;
};

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;
    namespace BSVisDB { struct DBTraits {}; }
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* ptr;
};

namespace BSResource
{

struct EntryBase
{
    char pad[0x40];
};

struct EntryDBBaseUtil
{
    char pad[0x80];
};

template <class DB>
class EntryDB;

template <class DB, class Database>
struct EntryDBTraits
{
    struct CArgs
    {
        CArgs() {}
        void* unknown;
        BSFixedString NameText;
    };
};

template <class T, class CArgs>
class Entry : public EntryBase
{
public:
    T data;
};

template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
    E* pEntry;
};

template <class Handle, int N>
class Streamer
{
public:
    typedef typename Handle::EntryType EntryType;
    EntryType* PopRequestIfSameOrBetter(unsigned int aPriority,
        EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,
        EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs& cargs) throw();
    char pad[0x2600];
};

typedef EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,
    EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > LocalTraits;

typedef Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,
    BSTSmartPointerIntrusiveRefCount>, LocalTraits::CArgs> VisEntry;

typedef RHandleType<VisEntry, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > VisHandle;

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil
{
protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy) throw();

private:
    bool LoadEntryFromQueue(VisEntry* entry, const LocalTraits::CArgs& cargs, bool abSkipIfBusy) throw();

public:
    char ECache[0x80];
    Streamer<VisHandle, 64> EStreamer;
};

// src: PC_PDB_2019 0x1427b9d00
template <>
bool EntryDBBase<LocalTraits>::PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy) throw()
{
    LocalTraits::CArgs cargs;
    VisEntry* pentry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool bresult = pentry != 0;
    if (bresult)
    {
        if (!LoadEntryFromQueue(pentry, cargs, abSkipIfBusy))
        {
            pentry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
            while (pentry != 0)
            {
                if (LoadEntryFromQueue(pentry, cargs, abSkipIfBusy))
                    break;
                pentry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
            }
        }
    }
    return bresult;
}

}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BSPrecomputedVisibility

// @f4 0x1427b9fc0  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_BSPrecomputedVisibility {
struct BSResource_Entry {
    uint32_t NameID[3];
    uint32_t Ctrl;
};

struct BSResource_StreamerTraits_StreamRequest {
    uint64_t fields0[2];
    BSResource_StreamerTraits_StreamRequest* pLeft;
    BSResource_StreamerTraits_StreamRequest* pRight;
    uint64_t ppRoot;
    uintptr_t ParentAndBlack;
    void** ppTableSlot;
    BSResource_Entry* pEntry;

    BSResource_StreamerTraits_StreamRequest* GetParent() const {
        return reinterpret_cast<BSResource_StreamerTraits_StreamRequest*>(ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
};

struct BSResource_Streamer {
    uint8_t headerData[0x2490];
    BSResource_StreamerTraits_StreamRequest* pLowest;
    void* pTombstone;
    uint32_t TableActive;
};

extern void BSTIntrusiveRBTree_Remove_BSPrecomputedVisibility(BSResource_StreamerTraits_StreamRequest* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
BSResource_StreamerTraits_StreamRequest* PruneExpiredTreeNodes(BSResource_Streamer* owner, BSResource_StreamerTraits_StreamRequest** appDeadHead) {
    BSResource_StreamerTraits_StreamRequest* cur = owner->pLowest;
    while (cur != 0) {
        BSResource_Entry* obj = cur->pEntry;
        if (obj != 0) {
            uint32_t st = obj->Ctrl & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        BSResource_StreamerTraits_StreamRequest* child = cur;
        BSResource_StreamerTraits_StreamRequest* next = 0;
        if (cur->pRight != 0) {
            next = cur->pRight;
            while (next->pLeft != 0) {
                next = next->pLeft;
            }
        } else {
            BSResource_StreamerTraits_StreamRequest* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->pLeft == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->pLowest) {
            owner->pLowest = next;
        }
        BSTIntrusiveRBTree_Remove_BSPrecomputedVisibility(cur);
        *cur->ppTableSlot = owner->pTombstone;
        cur->ppTableSlot = 0;
        --owner->TableActive;
        cur->pRight = *appDeadHead;
        *appDeadHead = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_BSPrecomputedVisibility

// @f4 0x1427ba270  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BSPrecomputedVisibility {
namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t Ctrl;
};

struct BSFixedString {
    const char* pData;
};

struct CArgs {
    uint64_t pad0;
    BSFixedString NameText;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString* BSFixedString_ctor_char(BSResource::BSFixedString* dst, const char* src);
BSResource::BSFixedString* BSFixedString_ctor_2(BSResource::BSFixedString* dst, const BSResource::BSFixedString* src);
void BSFixedString_dtor(BSResource::BSFixedString* str);
bool BSResource_Streamer_Request_BSPrecomputedVisibility(void* streamer, BSResource::Entry* entry, uint32_t prio, const BSResource::CArgs* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter_BSPrecomputedVisibility(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSPrecomputedVisibility(void* db, BSResource::Entry* entry, const BSResource::CArgs* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry* apEntry, uint32_t auiPriority, const CArgs& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1427ba270
uint32_t EntryDBBase::QueueToStreamer(const char* apNameText, Entry* apEntry, uint32_t aPriority, const CArgs& arUserArgs) {
    BSFixedString tmp;
    BSFixedString* pTmp = BSFixedString_ctor_char(&tmp, apNameText);

    CArgs cargs;

    BSFixedString_ctor_2(&cargs.NameText, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t popPriority = aPriority ? (aPriority - 1) : 0;
    uint32_t eresult = 6;
    while (!BSResource_Streamer_Request_BSPrecomputedVisibility(kStreamer, apEntry, aPriority, &cargs)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_BSPrecomputedVisibility(this, popPriority, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue_BSPrecomputedVisibility(this, apEntry, &cargs, 0);
            eresult = ((apEntry->Ctrl & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&cargs.NameText);
    return eresult;
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BSPrecomputedVisibility

// @f4 0x1427ba510  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_BSPrecomputedVisibility {
struct BSResource_StreamerTraits_StreamRequest {
    uint64_t KeyHigh;
    uint64_t KeyLow;
    BSResource_StreamerTraits_StreamRequest* pLeft;
    BSResource_StreamerTraits_StreamRequest* pRight;
    BSResource_StreamerTraits_StreamRequest** ppRoot;
    uintptr_t ParentAndBlack;

    BSResource_StreamerTraits_StreamRequest* GetParent() const {
        return reinterpret_cast<BSResource_StreamerTraits_StreamRequest*>(ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSResource_StreamerTraits_StreamRequest* p) {
        ParentAndBlack &= static_cast<uintptr_t>(1);
        ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~ParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            ParentAndBlack |= 1;
        } else {
            ParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        ParentAndBlack = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSVisDB(BSResource_StreamerTraits_StreamRequest** rootPtr, BSResource_StreamerTraits_StreamRequest*& x, BSResource_StreamerTraits_StreamRequest*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSVisDB_2(BSResource_StreamerTraits_StreamRequest** rootPtr, BSResource_StreamerTraits_StreamRequest*& x, BSResource_StreamerTraits_StreamRequest*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(BSResource_StreamerTraits_StreamRequest* node) {
    bool isBlack = node->IsBlack();
    BSResource_StreamerTraits_StreamRequest** rootPtr = node->ppRoot;
    BSResource_StreamerTraits_StreamRequest* x;
    BSResource_StreamerTraits_StreamRequest* pparent;
    BSResource_StreamerTraits_StreamRequest* y = node;
    BSResource_StreamerTraits_StreamRequest* cx;
    BSResource_StreamerTraits_StreamRequest* cp;

    BSResource_StreamerTraits_StreamRequest* pleftChild = node->pLeft;
    BSResource_StreamerTraits_StreamRequest* right = 0;
    if (pleftChild == 0) {
        cx = node->pRight;
        x = cx;
    } else {
        right = node->pRight;
        if (right == 0) {
            cx = pleftChild;
            x = cx;
        } else {
            y = right;
            while (y->pLeft != 0) {
                y = y->pLeft;
            }
            cx = y->pRight;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        pparent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->pLeft) {
                cp->pLeft = cx;
            } else {
                cp->pRight = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        pleftChild->SetParent(y);
        y->pLeft = pleftChild;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->pLeft = cx;
            y->pRight = right;
            right->SetParent(y);
        }
        BSResource_StreamerTraits_StreamRequest* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->pLeft) {
                nodeParent->pLeft = y;
            } else {
                nodeParent->pRight = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool boldsuccessorBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = boldsuccessorBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->pLeft) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSVisDB(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSVisDB_2(rootPtr, x, pparent);
            }
            if (!done) {
                cx = x;
                cp = pparent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_BSPrecomputedVisibility

// @f4 0x1427ba6b0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSPrecomputedVisibility {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct BSTObjectArena
{
    uint8_t unknown000[0x8];
    Entry* pHead;
    Entry** ppTail;
    Entry* pCurr;
    Entry* pAvail;
    Entry* pCurrAddPos;
    Entry* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_BSPrecomputedVisibility(BSTObjectArena* list, bool abFreeMemory)
{
    Entry** headLink = &list->pHead;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->pCurr)
    {
        list->ppTail = headLink;
        list->pCurrAddPos = NULL;
        list->pCurrHeadPos = NULL;
        list->pCurr = NULL;
    }
    else
    {
        list->pCurrHeadPos = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->pAvail;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->pAvail = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSPrecomputedVisibility

// @f4 0x1427ba730  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_BSPrecomputedVisibility {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_BSPrecomputedVisibility(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_BSPrecomputedVisibility;

struct Entry {
    uint32_t NameID_uiFile;
};

struct BSResource_REntryCache {
    uint64_t f00;
    Entry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;

    void RehashClearTombstones();
};

struct Page {
    Entry* cBuffer[128];
    Page* pNext;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->cBuffer + 128) {
            page = page->pNext;
            if (page) {
                cur = page->cBuffer;
            }
        }
    }
};

struct Alloc {
    uint64_t pScrapHeap;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct BSTObjectArena {
    Alloc alloc;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Entry** pCurrAddPos;
    Entry** pCurrHeadPos;
    uint32_t Size;

    BSTObjectArena()
        : alloc()
        , pHead(NULL)
        , ppTail(&pHead)
        , pCurr(NULL)
        , pAvail(NULL)
        , pCurrAddPos(NULL)
        , pCurrHeadPos(NULL)
        , Size(0) {
    }

    ~BSTObjectArena() {
        BSTObjectArena_dtor_BSPrecomputedVisibility(this);
    }

    Entry** AllocSlot() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + 128) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->pNext = NULL;
                *ppTail = page;
                ppTail = &page->pNext;
                pCurr = page;
            } else {
                pCurr = NULL;
            }
            if (!pCurrHeadPos) {
                pCurrHeadPos = (Entry**)pCurr;
            }
            pCurrAddPos = pCurr->cBuffer;
        }
        ++Size;
        return pCurrAddPos++;
    }

    Entry** EndPtr() const {
        Entry** e = pCurrAddPos;
        if (pCurr && e >= pCurr->cBuffer + 128 && pCurr->pNext) {
            e = pCurr->pNext->cBuffer;
        }
        return e;
    }

    Iter Begin() const {
        return (pCurrHeadPos == pCurrAddPos)
            ? Iter(EndPtr(), NULL)
            : Iter(pHead ? pCurrHeadPos : NULL, pHead);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSResource_REntryCache::RehashClearTombstones() {
    if (Active != 0) {
        BSTObjectArena arena;
        for (uint32_t i = 0; i < TableSize; ++i) {
            Entry* const* slot = &ppTable[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BSPrecomputedVisibility) {
                Entry** dst = arena.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(ppTable, 0, (size_t)TableSize * 8);
        TombstoneCount = 0;

        Iter it = arena.Begin();
        Iter end = arena.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = TableSize - 1;
            Entry** b = ppTable;
            uint32_t idx = e->NameID_uiFile & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(ppTable, 0, (size_t)TableSize * 8);
        TombstoneCount = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_BSPrecomputedVisibility

// @f4 0x1427ba9b0  bsresource/BSResourceEntryDB.h:1429
namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_Request {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

uint32_t BSResource_EntryDBBase_Request_BSPrecomputedVisibility_BSVisDB_char(uint8_t* object, int mode, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value);

uint32_t BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_Request(Object* object, uint64_t arNameID, uint64_t arResult, uint8_t abCreateIfNotExist, uint32_t aPriority, uint64_t aArgs)
{
    uint32_t eresult = BSResource_EntryDBBase_Request_BSPrecomputedVisibility_BSVisDB_char(&object->unknown100, 0, arNameID, arResult, abCreateIfNotExist, aPriority, aArgs);
    if (eresult == BSResource::EC_BUSY)
    {
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return eresult;
}
}   // namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_Request

// @f4 0x1427baa00  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BSPrecomputedVisibility_BSVisDB_char {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_BSPrecomputedVisibility_CellVisibilityData(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_fdd9da55(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_BSPrecomputedVisibility(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_BSPrecomputedVisibility(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_BSPrecomputedVisibility(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_BSPrecomputedVisibility();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BSPrecomputedVisibility_BSVisDB_char(Container* container, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_BSPrecomputedVisibility_CellVisibilityData(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_BSPrecomputedVisibility);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_BSPrecomputedVisibility(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_fdd9da55(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return BSResource::EC_NOT_EXIST;
    if (*arResult == item)
        BSResource_RHandleType_operator_assign_BSPrecomputedVisibility(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_BSPrecomputedVisibility(container, apNameText, item, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSPrecomputedVisibility_BSVisDB_char

// @f4 0x1427bab00  bsresource/BSResourceEntryDB.h:1001
void BSResource_EntryDBBase_Request_BSPrecomputedVisibility_BSVisDB_char(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void BSResource_EntryDBBase_Request_BSPrecomputedVisibility_BSVisDB_ID(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned int aPriority, unsigned __int64 arUserArgs)
{
	BSResource_EntryDBBase_Request_BSPrecomputedVisibility_BSVisDB_char(auiArg0, 0, arNameID, arResult, abCreateIfNotExist, aPriority, arUserArgs);
}

// @f4 0x1427bab30  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_BSPrecomputedVisibility {
// Provider with a virtual query in slot 3.
struct StreamBase {
    virtual void slot_0();
    virtual void DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey();
};

// Holder of an optional provider at +0x10.
struct BSResource_Entry {
    uint64_t m_memberPath_m_stringAndFlag;
    uint64_t m_memberClass;
    StreamBase* pStream;
};

struct BSResource_EntryDBTraits_CArgs {
    uint64_t field_00;
    BSFixedString NameText;
};

struct Element {
    uint64_t field_00;
    BSFixedString name;
};

struct BSResource_StreamerTraits_StreamRequest {
    uint64_t KeyHigh;
    uint64_t KeyLow;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t ParentAndBlack;
    uint64_t ppTableSlot;
    BSResource_Entry* pEntry;
};

struct Table {
    uint64_t field_00;
};

struct BSResource_Streamer {
    uint8_t pad_0000[0x400];
    BSResource_StreamerTraits_StreamRequest Queue_ObjectA[0x40];
    Table table;
    uint8_t pad_1408[0x1a00 - 0x1408];
    void* pool;
    uint8_t pad_1a08[0x2000 - 0x1a08];
    Element elements[0x48];
    uint32_t IDGen;
};

BSResource_StreamerTraits_StreamRequest* BSTLocklessQueue_PtrMultiProdCons_StreamRequest_128_Next(void* pool);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSPrecomputedVisibility(Table* table, BSResource_StreamerTraits_StreamRequest* entry);
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

bool BSResource_Streamer_Request_BSPrecomputedVisibility(BSResource_Streamer* registry, BSResource_Entry* apEntry, uint32_t aPriority, BSResource_EntryDBTraits_CArgs* arArgs)
{
    BSResource_StreamerTraits_StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_StreamRequest_128_Next(&registry->pool);
    if (entry == nullptr) {
        return false;
    }
    Element* element = &registry->elements[static_cast<uint32_t>(entry - registry->Queue_ObjectA)];
    if (element != nullptr) {
        BSFixedString_ctor_2(&element->name, &arArgs->NameText);
    }
    uint32_t serial = _InterlockedExchangeAdd(&registry->IDGen, 1) + 1;
    uint64_t result = apEntry->pStream != nullptr ? apEntry->pStream->DoGetKey() : 0;
    uint64_t key = (static_cast<uint64_t>(aPriority) << 32) | (result >> 32);
    uint64_t value = ((result & 0xffffffff) << 32) | serial;
    entry->pEntry = apEntry;
    entry->ppTableSlot = 0;
    entry->KeyHigh = key;
    entry->KeyLow = value;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSPrecomputedVisibility(&registry->table, entry);
    return true;
}
}   // namespace ns_BSResource_Streamer_Request_BSPrecomputedVisibility

// @f4 0x1427bac20  bsresource/BSResourceEntryDB.h:696
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_operator_assign_BSPrecomputedVisibility(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_BSPrecomputedVisibility(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_BSPrecomputedVisibility(void* object, void* apNameText, uint64_t apEntry, void* arResult, int aPriority, void* arUserArgs) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, apEntry, &status, aPriority);
    BSResource_RHandleType_operator_assign_BSPrecomputedVisibility(arResult, apEntry);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_BSPrecomputedVisibility(object, apNameText, apEntry, aPriority, arUserArgs);
    }
    return result;
}

// @f4 0x1427bacb0  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_BSPrecomputedVisibility {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace PrecomputedVisibilityStreaming {

enum { RequestCapacity = 64, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned NameID_uiFile, NameID_uiExt, NameID_uiDir;
    volatile unsigned Ctrl;
    bool queued() const {
        unsigned state = Ctrl & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t KeyHigh, KeyLow;
    unsigned priority() const { return unsigned(KeyHigh >> 32); }
    void setPriority(unsigned value) {
        KeyHigh = (KeyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *pLeft, *pRight, **ppRoot;
    uintptr_t ParentAndBlack;
    StreamRequest** ppTableSlot;
    ResourceEntry* pEntry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(ParentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (pRight) {
            result = pRight;
            while (result->pLeft) {
                result = result->pLeft;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->pLeft == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return pEntry && pEntry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->pRight = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long uiLock;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* QueueA[TableCapacity];
    __declspec(align(128)) volatile unsigned uiQueueStart;
    __declspec(align(128)) volatile unsigned uiQueueFetched;
    __declspec(align(128)) volatile unsigned uiQueueEnd;
    __declspec(align(128)) volatile unsigned uiQueueAlloced;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->KeyHigh < other.req->KeyHigh) |
               ((req->KeyHigh == other.req->KeyHigh) & (req->KeyLow < other.req->KeyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility;
extern StreamRequest* BSTIntrusiveRBTree_Search_BSPrecomputedVisibility(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_BSPrecomputedVisibility(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_BSPrecomputedVisibility(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_StreamRequest_128_Next(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_BSPrecomputedVisibility(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* pTableA[TableCapacity];
    StreamRequest Queue_ObjectA[RequestCapacity];
    IncomingQueue Queue_Queued, Queue_Free;
    unsigned char CArgsA[RequestCapacity][16];
    BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    unsigned IDGen;
    StreamRequest *pRoot, *pLowest, *pTombstone;
    unsigned TableActive;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(pLowest)) {
            pLowest = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_BSPrecomputedVisibility(&pRoot, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = pTombstone;
        StreamRequest** slot = item->ppTableSlot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->ppTableSlot = 0;
        --TableActive;
        discard.head = item;
        item->pRight = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!pTableA[probe] || pTableA[probe] == pTombstone) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->pEntry) >> 4) & (TableCapacity - 1));
        item->ppTableSlot = &pTableA[slot];
        *item->ppTableSlot = item;
        ++TableActive;
    }
};

// src: RTTI and modding community. The BSPrecomputedVisibility::BSVisDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule_BSPrecomputedVisibility(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->SchedProtect);
        queue->RescheduleSearchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_BSPrecomputedVisibility(queue->pRoot, &queue->RescheduleSearchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->pLowest) {
                queue->pLowest = next;
            }
            BSTIntrusiveRBTree_Remove_BSPrecomputedVisibility(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->pRight = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->pRight;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_StreamRequest_128_Next(&queue->Queue_Queued)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_BSPrecomputedVisibility(queue, &discard.head);
}

} // namespace PrecomputedVisibilityStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_BSPrecomputedVisibility

// @f4 0x1427bb0a0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSPrecomputedVisibility {
struct BSTObjectArena {
    char pad[0x10];
    SlotBlock** ppTail;
    SlotBlock* pCurr;
    SlotBlock* pAvail;
    void** pCurrAddPos;
    SlotBlock* pCurrHeadPos;
    unsigned int Size;
};

void* BSTObjectArenaScrapAlloc_Allocate(BSTObjectArena* queue, unsigned long long size);

void** BSTObjectArena_Reserve_BSPrecomputedVisibility(BSTObjectArena* queue)
{
    if (queue->pCurr == 0 || queue->pCurrAddPos == queue->pCurr->slots + 128) {
        SlotBlock* block = queue->pAvail;
        if (block != 0) {
            queue->pAvail = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->ppTail = block;
            queue->ppTail = &block->next;
        }
        queue->pCurr = block;
        queue->pCurrAddPos = block->slots;
        if (queue->pCurrHeadPos == 0) {
            queue->pCurrHeadPos = block;
        }
    }
    void** slot = queue->pCurrAddPos;
    ++queue->Size;
    queue->pCurrAddPos = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSPrecomputedVisibility

// @f4 0x1427bb130  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_BSPrecomputedVisibility {
struct TreeKey
{
	uint64_t high;
	uint64_t low;
};

struct TreeNode
{
	TreeKey key;
	TreeNode* pLeft;
	TreeNode* pRight;
	TreeNode* ppRoot;
	uint64_t ParentAndBlack;
};

// Shared sentinel node that stands in for null children.
extern TreeNode BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility;

void BSTIntrusiveRBTree_Insert_BSPrecomputedVisibility(TreeNode** root, TreeNode* node, TreeNode** inserted);

struct NodePtr
{
	TreeNode* node;

	NodePtr(TreeNode* n) : node(n) {}
};

inline bool KeyLess(const NodePtr& lhs, const NodePtr& rhs)
{
	bool sameHigh = lhs.node->key.high == rhs.node->key.high;
	bool lowLess = lhs.node->key.low < rhs.node->key.low;
	bool highLess = lhs.node->key.high < rhs.node->key.high;
	return (lowLess & sameHigh) | highLess;
}

inline NodePtr NilIfNull(TreeNode* n)
{
	return n ? NodePtr(n) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility);
}

// Inserts a node into the owner's tree and keeps the cached smallest node current.
void BSResource_Streamer_ScheduleRequest_BSPrecomputedVisibility(char* owner, TreeNode* apReq)
{
	TreeNode** first = reinterpret_cast<TreeNode**>(owner + 0x2490);
	if (KeyLess(NilIfNull(apReq), NilIfNull(*first)))
		*first = apReq;
	TreeNode* inserted;
	BSTIntrusiveRBTree_Insert_BSPrecomputedVisibility(reinterpret_cast<TreeNode**>(owner + 0x2488), apReq, &inserted);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BSPrecomputedVisibility

// @f4 0x1427bb1c0  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_BSPrecomputedVisibility {
struct BSResource_StreamerTraits_StreamRequest {
    uint64_t KeyHigh;
    uint64_t KeyLow;
    void* pLeft;
    BSResource_StreamerTraits_StreamRequest* pRight; // here a list link: next
};

struct NodePtr {
    BSResource_StreamerTraits_StreamRequest* p;
    NodePtr(BSResource_StreamerTraits_StreamRequest* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern BSResource_StreamerTraits_StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility;
extern "C" void BSTIntrusiveRBTree_Insert_BSPrecomputedVisibility(void* tree, BSResource_StreamerTraits_StreamRequest* node, BSResource_StreamerTraits_StreamRequest** outInserted);

struct BSResource_Streamer {
    uint8_t headerBlock[0x2488];
    void* pRoot;
    BSResource_StreamerTraits_StreamRequest* pLowest;
};

static inline bool KeyLess(const BSResource_StreamerTraits_StreamRequest* a, const BSResource_StreamerTraits_StreamRequest* b) {
    return static_cast<bool>((a->KeyHigh < b->KeyHigh) | ((a->KeyHigh == b->KeyHigh) & (a->KeyLow < b->KeyLow)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree(BSResource_Streamer* owner, BSResource_StreamerTraits_StreamRequest** apHead) {
    BSResource_StreamerTraits_StreamRequest* preq = *apHead;
    while (preq != 0) {
        BSResource_StreamerTraits_StreamRequest* next = preq->pRight;
        NodePtr curMin = owner->pLowest ? NodePtr(owner->pLowest) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility);
        if (KeyLess(preq, curMin.p)) {
            owner->pLowest = preq;
        }
        BSResource_StreamerTraits_StreamRequest* inserted;
        BSTIntrusiveRBTree_Insert_BSPrecomputedVisibility(&owner->pRoot, preq, &inserted);
        preq = next;
    }
    *apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_BSPrecomputedVisibility

// @f4 0x1427bb280  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_BSPrecomputedVisibility {
struct TreeKey {
    uint64_t KeyHigh;
    uint64_t KeyLow;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.KeyHigh == y.KeyHigh;
    bool lowLess = x.KeyLow < y.KeyLow;
    bool highLess = x.KeyHigh < y.KeyHigh;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.KeyHigh == y.KeyHigh;
    bool lowMore = x.KeyLow > y.KeyLow;
    bool highMore = x.KeyHigh > y.KeyHigh;
    return sameHigh & lowMore | highMore;
}

struct BSResource_StreamerTraits_StreamRequest {
    TreeKey key;      // +0x00
    BSResource_StreamerTraits_StreamRequest* pLeft;   // +0x10
    BSResource_StreamerTraits_StreamRequest* pRight;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

BSResource_StreamerTraits_StreamRequest* BSTIntrusiveRBTree_Search_BSPrecomputedVisibility(BSResource_StreamerTraits_StreamRequest* apTreeRoot, const TreeKey* const& arKey)
{
    BSResource_StreamerTraits_StreamRequest* pbestNode = 0;
    KeyRef kbest(&BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = kbest.key->KeyHigh == key.KeyHigh;
        bool sameLow = kbest.key->KeyLow == key.KeyLow;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_BSPrecomputedVisibility);
        if (!(*ref.key < key) && *ref.key < *kbest.key) {
            pbestNode = apTreeRoot;
            kbest = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->pLeft;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->pRight;
    }
    return pbestNode;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_BSPrecomputedVisibility

// @f4 0x1427bb3b0  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_BSPrecomputedVisibility {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct BSResource_REntryCache
{
    void* m_flags;            // 00
    HashKey** ppTable;      // 08
    unsigned int TableSize;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_BSPrecomputedVisibility(BSResource_REntryCache* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int toexamine = table->TableSize;
    unsigned int mask = toexamine - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->ppTable[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            toexamine = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                toexamine = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--toexamine != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_BSPrecomputedVisibility

// @f4 0x1427bb610  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSPrecomputedVisibility {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long Ctrl;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSPrecomputedVisibility(LockVal* lockVal, BSSafeSleep* arSleeper) {
    LockVal desired;
    desired.Ctrl = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.Ctrl = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->Ctrl, desired.Ctrl, expected.Ctrl) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->Ctrl);
        if (arSleeper->uiCounter < 10000) {
            ++(arSleeper->uiCounter);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSPrecomputedVisibility

// @f4 0x1427bb6d0  bsresource/bsresourcestreamer.h:352
namespace ns_BSResource_Streamer_UnscheduleRequest_BSPrecomputedVisibility {
struct BSResource_Streamer {
    char pad00[0x2490];
    void* pLowest;  // 2490
};
void* BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight(void* item);
void BSTIntrusiveRBTree_Remove_BSPrecomputedVisibility(void* item);

// Moves the current item on (BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight) when it is item, then runs BSTIntrusiveRBTree_Remove_BSPrecomputedVisibility on item.
void BSResource_Streamer_UnscheduleRequest_BSPrecomputedVisibility(BSResource_Streamer* object, void* apReq)
{
    if (apReq == object->pLowest) {
        object->pLowest = BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight(apReq);
    }
    BSTIntrusiveRBTree_Remove_BSPrecomputedVisibility(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BSPrecomputedVisibility

// @f4 0x1427bb710  bsresource/BSResourceEntryDB.h:1377
// Returns zero.
int BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_UserFlush() { return 0; }

// @f4 0x142b49b50  bsshader/visibility/BSVisDB.cpp:70
// Tail-call stub: the shared symbol map has no name at 0x142b49b50.
// src: disassembled entry (no RTTI/string/mapping provenance available).
extern "C" char BSPrecomputedVisibility_BSVisDB_VisID[];
extern "C" void BSResource_ID_ctor_char_BSResourceID(void* object, const char* kind);

void init_BSPrecomputedVisibility_BSVisDB_VisID()
{
    BSResource_ID_ctor_char_BSResourceID(&BSPrecomputedVisibility_BSVisDB_VisID, ".uvd");
}
