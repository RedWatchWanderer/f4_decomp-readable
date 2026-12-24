// Functions of shared/tesforms/objects/BGSStaticCollection in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1402fd9d0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSStaticCollection_QueueFiles {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1402fd9d0

enum IO_TASK_PRIORITY {};
enum ENUM_LOD_MULT {};
enum MEM_CONTEXT {};

extern "C" __declspec(thread) unsigned int ModelLoader_uiTextureLoadLevel;
extern unsigned char bUsePreCreatedSCOL_uValue_str;
extern bool bCombineStaticCollectionArtOnClone_uValue_str;

class QueuedFile;

class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        long newRefCount = _InterlockedDecrement(&iRefCount);
        if (newRefCount == 0)
            delete this;
    }

    unsigned __int64 iKey;             // 0x08
    IOTask* pLeft;                     // 0x10
    IOTask* pRight;                    // 0x18
    IOTask** ppRoot;                   // 0x20
    unsigned __int64 uiParentAndBlack; // 0x28
    volatile long iRefCount;           // 0x30
    int eState;                        // 0x34
    bool bPausable;                    // 0x38
};

class QueuedFile : public IOTask
{
public:
    void QueueMe();

    MEM_CONTEXT eContext;              // 0x40
    QueuedFile* spParent;              // 0x48
    void* pChildren;                   // 0x50
    volatile unsigned int uiState;     // 0x58
};

template<class T> struct BSTSmartPointerGamebryoRefCount
{
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    static void Release(T* apObject) { apObject->DecRefCount(); }
};

template<class T, template<class> class RefManager> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;    // 0x00
};

template<class T> class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(QueuedFile* apParent, IO_TASK_PRIORITY aePriority) : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (spCollection)
            spCollection->QueueMe();
    }
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;   // 0x08
    QueuedFile* pParent;                                                // 0x10
    IO_TASK_PRIORITY ePriority;                                         // 0x18
};

namespace BSModelDB
{
    namespace DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;      // 0x00 // src: PDB 1.10.155
            unsigned int uiLoadLevel;        // 0x04
            char bPrepareAfterLoad : 1;      // 0x08
            char bFaceGenModel : 1;
            char bUseErrorMarker : 1;
            char bPerformProcess : 1;
            char bCreateFadeNode : 1;
            char bLoadTextures : 1;
        };
    }

    class QueuedHandles : public QueuedFile
    {
    public:
        unsigned char pad60[0x70];           // 0x60
    };
}

namespace TESModelDB
{
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    };
}

struct ModelEntry
{

    unsigned char pad00[0x0c];
    volatile unsigned int uiCtrl;            // 0x0c // src: PDB 1.10.155
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(ModelEntry* apEntry);
int BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResource_EntryBase(ModelEntry* apEntry);
int TES_GetLODMult(void* apObject);
void BSResource_REntryCache_NoOpFunctor_BGSGrassManager();

struct ModelReleaseQueue
{
    struct Bucket
    {
        void* pField00;
        void* pField08;
        void* pField10;
    };

    Bucket buckets[512];                     // 0x0000
    volatile unsigned int uiStep;            // 0x3000
};

struct ModelEntryDB
{
    unsigned char pad000[0x180];
    unsigned char eCache[0x88580];           // 0x180
    ModelReleaseQueue releaseQueue;          // 0x88700
};

extern ModelEntryDB* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryQueue_Push_BGSDeferredPathHelper(ModelReleaseQueue::Bucket* apBucket, ModelEntry* apEntry);

struct ModelHandle
{
    ModelHandle() : pEntry(nullptr) {}

    ModelEntry* pEntry;                      // 0x00
};

namespace
{
    class QueuedBGSStaticCollection : public TESModelDB::TESQueuedHandles
    {
    public:
        ModelHandle hCollectionHandle;       // 0xd0
    };
}

class BGSModelMaterialSwap
{
public:
    unsigned char pad00[0x40];
};

struct ModelID
{
    unsigned __int64 uiDataLow;              // 0x00
    unsigned int uiDataHigh;                 // 0x08
};

struct ModelDataMap
{
    unsigned char pad00[8];
    unsigned char scatterTable[8];           // 0x08
};

class BGSStaticCollection
{
public:
    void QueueFiles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);    // src: PC_PDB_2019 0x1402fd9d0

    unsigned char pad00[0x68];
    BGSModelMaterialSwap modelSwap;          // 0x68
    ModelDataMap* pDataMap;                  // 0xa8
};

void TESModel_QueueChildData(BGSModelMaterialSwap* apModel, QueuedFile* apParent, unsigned int auiLevel);
int TESModelDB_Request(BGSModelMaterialSwap* apModel, ModelHandle* ahCollection, QueuedFile* apParent, BSModelDB::DBTraits::ArgsType* apArgs);
void BGSStaticCollection_GenerateNIFID(BGSStaticCollection* apCollection, ModelID* apID, bool abCombine);
ModelEntry* BSResource_REntryCache_Acquire_BGSGrassManager(void* apCache, ModelID* apID, void* apNoOpFunctor);
void BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_BGSGrassManager(TESModelDB::TESQueuedHandles* apCollection, ModelHandle* ahCollection, bool abLoaded, const BSFixedString& arString);

struct QueueFunctor
{
    void* pQueuedCollection;                 // 0x00
    BSModelDB::DBTraits::ArgsType* pArgs;    // 0x08
};

void* BSTScatterTableBase_ForEachImpl_lambda_6d69de54(void* apTable, QueueFunctor* apFunctor);

// src: PC_PDB_2019 0x1402fd9d0
void BGSStaticCollection::QueueFiles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    if (pDataMap == nullptr)
        return;

    unsigned int uiLoadLevel = ModelLoader_uiTextureLoadLevel;
    BSModelDB::DBTraits::ArgsType args;
    args.eLODFadeMult = (ENUM_LOD_MULT)TES_GetLODMult(this);
    args.uiLoadLevel = uiLoadLevel;
    args.bPrepareAfterLoad = 1;
    args.bFaceGenModel = 0;
    args.bUseErrorMarker = 0;
    args.bPerformProcess = 1;
    args.bCreateFadeNode = 1;
    args.bLoadTextures = 1;

    ModelHandle hcollection;

    if (!bUsePreCreatedSCOL_uValue_str || TESModelDB_Request(&modelSwap, &hcollection, apParent, &args) == 1)
    {
        ModelID id;
        id.uiDataLow = 0;
        id.uiDataHigh = 0;
        BGSStaticCollection_GenerateNIFID(this, &id, bCombineStaticCollectionArtOnClone_uValue_str);
        int action = 8;
        ModelEntry* pCachedEntry = BSResource_REntryCache_Acquire_BGSGrassManager(&BSTSingletonSDMBase_pinstanceS_4->eCache, &id, (void*)&BSResource_REntryCache_NoOpFunctor_BGSGrassManager);
        if (pCachedEntry != nullptr)
        {
            if (hcollection.pEntry == pCachedEntry && hcollection.pEntry != nullptr)
            {
                ModelEntry* pEntry = hcollection.pEntry;
                hcollection.pEntry = nullptr;
                if (pEntry != nullptr)
                {
                    ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_4;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
                    {
                        unsigned int uiIndex = pDB->releaseQueue.uiStep + 511;
                        uiIndex &= 0x1ff;
                        ModelReleaseQueue::Bucket* buckets = pDB->releaseQueue.buckets;
                        BSResource_EntryQueue_Push_BGSDeferredPathHelper(buckets + uiIndex, pEntry);
                    }
                }
            }
            action = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResource_EntryBase(pCachedEntry);
        }
        if (pCachedEntry != hcollection.pEntry)
        {
            ModelEntry* pOldEntry = hcollection.pEntry;
            hcollection.pEntry = pCachedEntry;
            if (pOldEntry != nullptr)
            {
                ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_4;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOldEntry))
                {
                    unsigned int uiIndex = pDB->releaseQueue.uiStep + 511;
                    uiIndex &= 0x1ff;
                    ModelReleaseQueue::Bucket* buckets = pDB->releaseQueue.buckets;
                    BSResource_EntryQueue_Push_BGSDeferredPathHelper(buckets + uiIndex, pOldEntry);
                }
            }
        }
        if (action != 0)
        {
            BSAutoQueuedResourceCollection<QueuedBGSStaticCollection> queuedCollection(apParent, aePriority);
            QueuedBGSStaticCollection* pQueuedCollection = queuedCollection.operator->().pPtr;
            if (hcollection.pEntry != pQueuedCollection->hCollectionHandle.pEntry)
            {
                ModelEntry* pQueuedEntry = pQueuedCollection->hCollectionHandle.pEntry;
                pQueuedCollection->hCollectionHandle.pEntry = hcollection.pEntry;
                hcollection.pEntry = pQueuedEntry;
            }
            QueueFunctor functor;
            functor.pQueuedCollection = &queuedCollection;
            functor.pArgs = &args;
            BSTScatterTableBase_ForEachImpl_lambda_6d69de54((unsigned char*)pDataMap + 8, &functor);
        }
    }
    else
    {
        TESModel_QueueChildData(&modelSwap, apParent, uiLoadLevel);
        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedHandles(apParent, aePriority);
        TESModelDB::TESQueuedHandles* pHandles = queuedHandles.operator->().pPtr;
        bool bLoaded = false;
        if (hcollection.pEntry != nullptr)
        {
            unsigned int state = hcollection.pEntry->uiCtrl & 0x70000000;
            bLoaded = state == 0x10000000 || state == 0x20000000;
        }
        BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_BGSGrassManager(pHandles, &hcollection, bLoaded, BSFixedString());
    }

    ModelEntry* pEntry = hcollection.pEntry;
    if (pEntry != nullptr)
    {
        ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_4;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
        {
            unsigned int uiIndex = pDB->releaseQueue.uiStep + 511;
            uiIndex &= 0x1ff;
            ModelReleaseQueue::Bucket* buckets = pDB->releaseQueue.buckets;
            BSResource_EntryQueue_Push_BGSDeferredPathHelper(buckets + uiIndex, pEntry);
        }
    }
}
}   // namespace ns_BGSStaticCollection_QueueFiles
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
