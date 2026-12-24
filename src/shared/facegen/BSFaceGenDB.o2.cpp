// Functions of shared/facegen/BSFaceGenDB in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"

// @f4 0x14066c110
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace ns_BSFaceGenDB_FG_Demand {
// src: PC_PDB_2019 0x14066c110
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

namespace BSFaceGenDB
{
namespace FG
{
struct DBTraits;
class CoordData;
}
}

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

template <> class BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSFaceGenDB::FG::CoordData* pPtr;
};

namespace BSResource
{
enum ErrorCode
{
    EC_NONE = 0,
    EC_NOT_FOUND = 1,
    EC_BUSY = 6
};

struct ID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

template <class T_DBTraits>
class EntryDB;

template <class T_DBTraits, class T_DB>
struct EntryDBTraits
{
    struct CArgs {};
};

template <class T_Data, class T_CArgs>
class Entry
{
public:
    ID NameID;
    volatile unsigned int uiCtrl;   // Q14: volatile, the control word is changed with interlocked operations on other threads; the wait path reloads the handle after reading it
    void* pStream;
    Entry* pNext;
    T_Data Data;
};

template <class T_Entry, class T_DB>
class RHandleType
{
public:
    RHandleType& operator=(T_Entry* apEntry);
    T_Entry* pEntry;
};

typedef EntryDB<BSFaceGenDB::FG::DBTraits> FGEntryDB;
typedef EntryDBTraits<BSFaceGenDB::FG::DBTraits, FGEntryDB> FGEntryDBTraits;
typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, FGEntryDBTraits::CArgs> FGEntry;
typedef RHandleType<FGEntry, FGEntryDB> FGHandle;
}

extern "C" const char string_52[];
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_91;
extern "C" void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

extern "C" const char* BSResource_PrepareName(char* apBuffer, int aBufferSize, const char* apName, const char* apPrefix);
extern "C" BSResource::ID* BSResource_ID_ctor_char(BSResource::ID* apID, const char* apName);
extern "C" bool BSResource_IEntryDB_QCanRequestWait();
extern "C" void BSResource_REntryCache_NoOpFunctor_BSFaceGenDB(void* apEntry);
extern "C" void* BSResource_REntryCache_Acquire_BSFaceGenDB(void* apCache, BSResource::ID* apID, void (*apFunctor)(void*));
extern "C" int BSResource_EntryDBBaseUtil_RequestEntryAction(void* apBase, void* apEntry, int* apAction, int aFlag);
extern "C" int BSResource_EntryDBBase_QueueToStreamer_BSFaceGenDB(void* apBase, const char* apName, void* apEntry, int aFlag, bool* apUserArgs);
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* apEntry, bool aWait, unsigned int aMode, void* apIEntryDB);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BSFaceGenDB(void* apBase, void* apEntry, void* apIEntryDB);
extern "C" void* BSTSmartPointer_operator_assign_BSFaceGenDB(void* apResult, void* apRhs);
extern "C" void FanFgFileDataS_dtor(void* apData);
extern "C" void BSFixedString_dtor(void* apString);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

struct FaceGenReleaseBucket
{
    void* slots[3];
};

extern "C" void BSResource_EntryQueue_Push_ModelLoader_3(FaceGenReleaseBucket* apBucket, void* apEntry);

class FaceGenStream;

namespace BSResource
{
struct EntryBase;
class Stream;

class EntryDBBaseUtil
{
public:
    enum RequestAction
    {
        RA_NONE = 0,
        RA_LOAD = 1
    };
    ErrorCode DemandEntryAction(const char* apName, EntryBase* apEntry,
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream, RequestAction& arAction, bool abWait) const;
    static void PostDemandEntryAction(EntryBase* apEntry);
};

template <class T_Traits>
class EntryDBBase : public EntryDBBaseUtil
{
public:
    char basePad[0x80];
    char Cache[0x10580];

    ErrorCode AcquireNow(const char* pName, ID& id, FGHandle& handle)
    {
        bool bUserArgs = false;
        ID* pID = BSResource_ID_ctor_char(&id, pName);
        ErrorCode err = EC_NOT_FOUND;
        FGEntry* pAcquired = reinterpret_cast<FGEntry*>(BSResource_REntryCache_Acquire_BSFaceGenDB(&Cache, pID, BSResource_REntryCache_NoOpFunctor_BSFaceGenDB));
        if (pAcquired != NULL)
            err = DemandEntry(pName, pAcquired, handle, bUserArgs, true);
        return err;
    }

protected:
    ErrorCode DemandEntry(const char* apName, FGEntry* apEntry, FGHandle& arHandle, const bool& arUserArgs, bool abWait);
};
}

namespace BSFaceGenDB
{
namespace TRI
{
class TriData
{
public:
    ~TriData();
};
}
}

class FaceGenStream
{
public:
    virtual void Destroy(bool abFree);
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6();
    virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14();
    virtual bool GetName(void* apName);
    char pad8[4];
    volatile long iRefCount;
};

template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    FaceGenStream* pPtr;
};

namespace BSFaceGenDB
{
namespace FG
{
struct DBTraits
{
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, const char* apName,
        bool abUserArgs, BSTSmartPointer<CoordData, BSTSmartPointerIntrusiveRefCount>& arData);
};
}
}

extern "C" void BSFixedString_ctor_void(BSFixedString* apString);

// @f4-second-body 0x140670d90
template <class T_Entry, class T_DB>
BSResource::RHandleType<T_Entry, T_DB>& BSResource::RHandleType<T_Entry, T_DB>::operator=(T_Entry* apEntry)
{
    // Same code as the intrusive smart pointer assignment: the count sits at offset 0 of the object.
    T_Entry* pOld = pEntry;
    if (apEntry != pOld)
    {
        if (apEntry != NULL)
            _InterlockedIncrement(reinterpret_cast<long*>(&reinterpret_cast<BSIntrusiveRefCounted*>(apEntry)->uiRefCount));
        pEntry = apEntry;
        if (pOld != NULL && reinterpret_cast<BSIntrusiveRefCounted*>(pOld)->DecRef() == 0)
        {
            reinterpret_cast<BSFaceGenDB::TRI::TriData*>(pOld)->~TriData();
            MemoryManager::Instance().Deallocate(pOld, false);
        }
    }
    return *this;
}

// @f4-second-body 0x140673460
template <class T_Traits>
BSResource::ErrorCode BSResource::EntryDBBase<T_Traits>::DemandEntry(const char* apName, FGEntry* apEntry,
    FGHandle& arHandle, const bool& arUserArgs, bool abWait)
{
    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    spStream.pPtr = NULL;
    RequestAction eAction = RA_NONE;
    ErrorCode err = DemandEntryAction(apName, reinterpret_cast<EntryBase*>(apEntry), spStream, eAction, abWait);
    FaceGenStream*& pStream = spStream.pPtr;
    arHandle = apEntry;
    if (eAction == RA_LOAD)
    {
        BSFixedString pNameString;
        BSFixedString_ctor_void(&pNameString);
        if ((apName == NULL || *apName == 0) && pStream->GetName(&pNameString))
            apName = pNameString.QString();
        BSFaceGenDB::FG::DBTraits::Create(spStream, apName, arUserArgs, apEntry->Data);
        PostDemandEntryAction(reinterpret_cast<EntryBase*>(apEntry));
        BSFixedString_dtor(&pNameString);
    }
    if (pStream != NULL)
    {
        long iOld;
        long iNew;
        do
        {
            iOld = pStream->iRefCount;
            iNew = iOld - 0x1000;
        } while (_InterlockedCompareExchange(&pStream->iRefCount, iNew, iOld) != iOld);
        if ((iNew & 0xfffff000) == 0)
            pStream->Destroy(true);
    }
    return err;
}

namespace BSFaceGenDB
{
namespace FG
{

struct FanFgFileDataS
{
    char cData[0x30];
};

class CoordData : public BSIntrusiveRefCounted
{
public:
    ~CoordData();
    static void operator delete(void* ptr)
    {
        MemoryManager::Instance().Deallocate(ptr, false);
    }
    BSFixedString Name;
    FanFgFileDataS Data;
};

BSResource::ErrorCode Demand(const char* apNameText,
                             BSTSmartPointer<CoordData, BSTSmartPointerIntrusiveRefCount>& arResult);
}
}

struct FaceGenReleaseQueue
{
    FaceGenReleaseBucket Buckets[32];
    volatile unsigned int uiStep;
};

struct FaceGenEntryDB
{
    char pad0[0x100];
    BSResource::EntryDBBase<BSResource::FGEntryDBTraits> EntryDBBase;
    FaceGenReleaseQueue ReleaseQueue;
};

struct BSResourceNameContext
{
    char cBuff[0x104];
    const char* pName;
};

inline BSFaceGenDB::FG::CoordData::~CoordData()
{
    FanFgFileDataS_dtor(&Data);
    BSFixedString_dtor(&Name);
}

inline FaceGenEntryDB* QInstance()
{
    return reinterpret_cast<FaceGenEntryDB*>(BSTSingletonSDMBase_pinstanceS_91);
}

static inline void ReleaseData(BSFaceGenDB::FG::CoordData* data)
{
    data->~CoordData();
    MemoryManager::Instance().Deallocate(data, false);
}

static inline BSResource::ErrorCode WaitLocal(BSResource::FGHandle& handle)
{
    FaceGenEntryDB* pDB = QInstance();
    BSResource::ErrorCode err = BSResource::EC_NOT_FOUND;
    if (handle.pEntry == NULL)
        return BSResource::EC_NOT_FOUND;
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(handle.pEntry, false, 7, pDB))
        BSResource_EntryDBBase_ForceLoadEntry_BSFaceGenDB(&pDB->EntryDBBase, handle.pEntry, pDB);
    unsigned int state = handle.pEntry->uiCtrl & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000)
        err = BSResource::EC_NONE;
    return err;
}

static inline BSResource::ErrorCode RequestLocal(FaceGenEntryDB* pDB, const char* pName, BSResource::ID& id,
    BSResource::FGHandle& handle)
{
    bool bUserArgs = false;
    BSResource::ID* pID = BSResource_ID_ctor_char(&id, pName);
    BSResource::ErrorCode err = BSResource::EC_NOT_FOUND;
    BSResource::FGEntry* pAcquired = reinterpret_cast<BSResource::FGEntry*>(BSResource_REntryCache_Acquire_BSFaceGenDB(&pDB->EntryDBBase.Cache, pID, BSResource_REntryCache_NoOpFunctor_BSFaceGenDB));
    if (pAcquired != NULL)
    {
        int iAction = 0;
        err = static_cast<BSResource::ErrorCode>(BSResource_EntryDBBaseUtil_RequestEntryAction(&pDB->EntryDBBase, pAcquired, &iAction, 1));
        handle.pEntry = pAcquired;
        if (iAction == 1)
            err = static_cast<BSResource::ErrorCode>(BSResource_EntryDBBase_QueueToStreamer_BSFaceGenDB(&pDB->EntryDBBase, pName, pAcquired, 1, &bUserArgs));
        if (err != BSResource::EC_BUSY)
            return err;
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return err;
}

BSResource::ErrorCode BSFaceGenDB::FG::Demand(const char* apNameText,
                                             BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>& arResult)
{
    if (apNameText == NULL || *apNameText == 0)
        return BSResource::EC_NOT_FOUND;

    BSResourceNameContext ctx;
    ctx.pName = BSResource_PrepareName(ctx.cBuff, 260, apNameText, string_52);

    BSResource::FGHandle handle;
    handle.pEntry = NULL;
    BSResource::ID ids[2];

    bool bCanWait = BSResource_IEntryDB_QCanRequestWait();
    FaceGenEntryDB* pDB = QInstance();
    unsigned int err;

    if (bCanWait)
    {
        err = RequestLocal(pDB, ctx.pName, ids[0], handle);
        if (err != BSResource::EC_BUSY)
            goto applyResult;

        err = WaitLocal(handle);
    }
    else
    {
        err = pDB->EntryDBBase.AcquireNow(ctx.pName, ids[1], handle);
    }

applyResult:
    if (!err)
    {
        BSTSmartPointer_operator_assign_BSFaceGenDB(&arResult, &handle.pEntry->Data);
        goto release;
    }
    if (arResult.pPtr != NULL)
    {
        BSFaceGenDB::FG::CoordData* pPtr = arResult.pPtr;
        arResult.pPtr = NULL;
        if (pPtr->DecRef() == 0)
            ReleaseData(pPtr);
    }

release:
    if (handle.pEntry != NULL)
    {
        FaceGenEntryDB* pDB2 = QInstance();
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(handle.pEntry))
        {
            unsigned int uiBucket = pDB2->ReleaseQueue.uiStep + 31;
            uiBucket &= 31;
            BSResource_EntryQueue_Push_ModelLoader_3(&pDB2->ReleaseQueue.Buckets[uiBucket], handle.pEntry);
        }
    }
    return static_cast<BSResource::ErrorCode>(err);
}
}   // namespace ns_BSFaceGenDB_FG_Demand
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
