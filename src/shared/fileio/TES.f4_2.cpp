// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1400fc380
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TES_SaveGame {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

extern SettingT<INIPrefSettingCollection> uGridsToLoad;

class TESForm {
public:
    char unknown00[0x14];
    uint32_t formID;
};

class TESObjectCELL : public TESForm {
public:
    char unknown18[0x2c];
    uint8_t cellState;
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell();
};

struct GridCell {
    TESObjectCELL* cell;
};

class GridCellArray {
public:
    GridCell* Get(uint32_t x, uint32_t y) const;

    char unknown00[0x10];
    uint32_t dimension;
};

class TESDataHandler {
public:
    bool IsFormIDCreated(uint32_t formID);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

class BGSSaveGameBuffer {
public:
    void SaveVariableSizedValue(uint32_t value);
    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);

    void SaveDataEndian(const void* data, uint32_t size, uint32_t count, uint32_t flags);

    template <class T>
    void SaveData(const T* data, uint32_t count, uint32_t flags) {
        if (count == 1) {
            T value = *data;
            uint32_t newPosition = position + sizeof(T);
            if (newPosition > capacity) {
                ExpandBuffer(newPosition);
            }
            *reinterpret_cast<T*>(buffer + position) = value;
            position = newPosition;
        } else {
            SaveDataEndian(data, sizeof(T), count, flags);
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

    uint64_t unknown00;
    char* buffer;
    uint32_t capacity;
    uint32_t position;
};

struct TESInteriorState {
    char unknown00[0x58];
    TESObjectCELL* interiorCell;
};

extern TESInteriorState* tes_2;

class TESObjectREFR;

namespace {
// Collects the references of the loaded cells for the save.
struct GatherQueuedRefFunctor {
    BSTArray<TESObjectREFR*> refs;  // src: reasoned
};
}

namespace BSContainer {
enum ForEachResult {
    Stop = 0,      // src: reasoned
    Continue = 1,  // src: reasoned
};
}

struct BSTTupleActorCount {
    TESForm* first;
    uint16_t second;
};

class TES {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    char unknown00[0x18];
    GridCellArray* pGridCellA;
    char unknown20[0xb8];
    TESWorldSpace* pWorldSpace;
    BSTArray<BSTTupleActorCount> DeadCount;
};

BSContainer::ForEachResult TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(TESObjectCELL* cell, const GatherQueuedRefFunctor& functor);

// src: PC_PDB_2019 0x1400fc380
void TES::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    const BSTArray<BSTTupleActorCount>* deadCount = &DeadCount;
    uint32_t deadCountSize = deadCount ? DeadCount.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(deadCountSize);
    for (uint32_t i = 0; i < deadCountSize; ++i) {
        const BSTTupleActorCount& entry = (*deadCount)[i];
        apSaveGameBuffer->SaveFormID(entry.first, 0);
        apSaveGameBuffer->SaveData(&entry.second, 1, 0);
    }
    uint32_t igridSize = uGridsToLoad.uValue.u;
    apSaveGameBuffer->SaveData(&igridSize, 1, 0);
    for (uint32_t x = 0; x < igridSize; ++x) {
        for (uint32_t y = 0; y < igridSize; ++y) {
            GridCellArray* grid = pGridCellA;
            TESObjectCELL* cell = grid->Get(x, y)->cell;
            apSaveGameBuffer->SaveFormID((cell && BSTSingletonSDMBase_pinstanceS_17->IsFormIDCreated(cell->formID)) ? cell->formID : 0, 0);
        }
    }
    GatherQueuedRefFunctor functor;
    if (tes_2->interiorCell) {
        TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(tes_2->interiorCell, functor);
    } else {
        GridCellArray* grid = pGridCellA;
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (uint32_t x = 0; x < grid->dimension && result == BSContainer::Continue; ++x) {
            for (uint32_t y = 0; y < grid->dimension && result == BSContainer::Continue; ++y) {
                TESObjectCELL* cell = grid->Get(x, y)->cell;
                if (cell && cell->cellState == 8) {
                    result = TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(cell, functor);
                }
            }
        }
        if (result == BSContainer::Continue && pWorldSpace) {
            TESObjectCELL* skyCell = pWorldSpace->GetSkyCell();
            if (skyCell && skyCell->cellState == 8) {
                TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(skyCell, functor);
            }
        }
    }
    uint32_t refCount = functor.refs.size;
    apSaveGameBuffer->SaveVariableSizedValue(refCount);
    for (uint32_t i = 0; i < refCount; ++i) {
        apSaveGameBuffer->SaveFormID(reinterpret_cast<TESForm*>(functor.refs[i]), 0);
    }
}
}   // namespace ns_TES_SaveGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400fd390
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TES_PreloadDefaultModels {
#define BSTARRAY_SPECIAL_MEMBERS

enum IO_TASK_PRIORITY {};
enum MEM_CONTEXT {};

extern __declspec(thread) unsigned int etMemContextS_2;   // the thread's memory context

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

class QueuedChildren;

class IOTask
{
public:
    virtual ~IOTask();

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        long iCount = _InterlockedDecrement(&iRefCount);
        if (iCount == 0)
            delete this;
    }

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    long iRefCount;
    unsigned int eState;
    bool bPausable;
};

class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);
    void QueueMe();

    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile unsigned int uiState;
};

namespace BSResource
{
    enum ErrorCode {};

    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
            unsigned int uiUnknown08;      // meaning unknown
            PostFlushNotify* pUnknown10;   // meaning unknown
        };
    };

    template <class Traits>
    class EntryDB;
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

    unsigned int uiUnknown78;   // meaning unknown
    unsigned int uiUnknown7C;   // meaning unknown
    bool bUnknown80;            // meaning unknown
};

template <class DB, int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:

        struct SmallAlloc : public BSTSmallArrayHeapAllocator<48>
    {
        SmallAlloc() { *reinterpret_cast<unsigned int*>(ExtendedBuffer) = 0x80000000; }
    };
    struct SmallArray : public SmallAlloc, public BSTArrayBase {};
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
        : BSQueuedResourceCollectionBase(aePriority, apParent, abPausable)
    {
    }
    virtual ~BSQueuedResourceCollection();
    SmallArray kArray;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : lodMult(0), loadGroup(0)
            {
                useLOD = true;
                loadCollision = false;
                loadAnimation = true;
                allowInstancing = true;
                useMaterialSwaps = false;
                keepModelHandle = true;
            }

            unsigned int lodMult;
            unsigned int loadGroup;
            unsigned char useLOD : 1;
            unsigned char loadCollision : 1;
            unsigned char loadAnimation : 1;
            unsigned char allowInstancing : 1;
            unsigned char useMaterialSwaps : 1;
            unsigned char keepModelHandle : 1;
        };
    };

    class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>
    {
    public:
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
            : BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>(aePriority, apParent, abPausable)
        {
        }
        BSResource::ErrorCode AddRequest(const char* apName, const DBTraits::ArgsType& arArgs);
    };
}

namespace TESModelDB
{
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    public:
        TESQueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
            : BSModelDB::QueuedHandles(aePriority, apParent, abPausable), iUnknownC8(~0u)
        {
        }
        virtual ~TESQueuedHandles();

        unsigned int iUnknownC8;   // meaning unknown
    };
}

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : ePriority(aePriority), pParent(apParent), bPausable(true)
    {
    }
    T* operator->()
    {
        if (!spHandles)
            spHandles = new T(ePriority, pParent, bPausable);
        return spHandles;
    }
    ~BSAutoQueuedResourceCollection()
    {
        if (spHandles)
            spHandles->QueueMe();
    }
    IO_TASK_PRIORITY ePriority;
    NiPointer<T> spHandles;
    QueuedFile* pParent;
    bool bPausable;
};

class NiTexture : public NiRefObject
{
public:
    virtual ~NiTexture();
};

namespace BSTextureDB
{
    BSResource::ErrorCode Demand(const char* apName, NiPointer<NiTexture>& arspTexture, bool abUnknown1, bool abUnknown2,
                                 unsigned int auiUnknown, bool abUnknown3, bool abUnknown4, bool abUnknown5);
}

int FormatTextBuffer(char* apBuffer, uint64_t auiSize, const char* apFormat, ...);

extern const char* sBloodParticleDefault_uValue_str;   // a default model path
extern const char* sSplashParticles_uValue_str;   // a default model path
extern const char* sBloodTextureDefault_uValue_str;   // the blood decal texture path
extern const char* pnamesA_TES[2];   // pnamesA: the default model paths, filled on first use
extern unsigned int S33_TES;     // pnamesA's first-use guard

class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESObjectCELL;
class TESRegion;
class Sky;
class TESWorldSpace;

class TES
{
public:
    void PreloadDefaultModels();

    void* pSinkVtables[2];   // the two event sink bases
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    void* listActiveImageSpaceModifiers[2];   // BSSimpleList<NiPointer<ImageSpaceModifierInstance> >
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
    void* DeadCount[3];   // BSTArray<BSTTuple<TESActorBase*, unsigned short>, BSTArrayHeapAllocator>
    NiPointer<QueuedFile> spPreloadedAddonNodes;
    NiPointer<NiTexture> BloodDecalPreload1;
    NiPointer<QueuedFile> spPreloadedForms;
    NiPointer<QueuedFile> spPreloadedDefaultModels;
};

// src: PC_PDB_2019 0x1400fd390
static_assert(sizeof(QueuedFile)==0x60 && sizeof(TESModelDB::TESQueuedHandles)==0xd0,"allocation sizes");
static_assert(offsetof(TES, spPreloadedDefaultModels) == 0x110, "spPreloadedDefaultModels");
static_assert(offsetof(TES, BloodDecalPreload1) == 0x100, "BloodDecalPreload1");
static_assert(offsetof(IOTask, iRefCount) == 0x30, "iRefCount");

static_assert(offsetof(TESModelDB::TESQueuedHandles, iUnknownC8) == 0xc8, "iUnknownC8");
void TES::PreloadDefaultModels()
{
    if (!spPreloadedDefaultModels)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(92), false, 0, 0);
        if (!(S33_TES & 1))
        {
            S33_TES |= 1;
            pnamesA_TES[0] = sBloodParticleDefault_uValue_str;
            pnamesA_TES[1] = sSplashParticles_uValue_str;
        }
        spPreloadedDefaultModels = new QueuedFile(static_cast<IO_TASK_PRIORITY>(5), 0, true);
        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queued(static_cast<IO_TASK_PRIORITY>(5),
                                                                            spPreloadedDefaultModels);
        for (unsigned int i = 0; i < 2; ++i)
        {
            BSModelDB::DBTraits::ArgsType args;
            queued->AddRequest(pnamesA_TES[i], args);
        }

        if (*sBloodTextureDefault_uValue_str)
        {
            char texname[260];
            FormatTextBuffer(texname, 260, "%s\\%s\\%s", "Data", "Textures", sBloodTextureDefault_uValue_str);
            BloodDecalPreload1 = 0;
            NiPointer<NiTexture> spTexture;
            if (!BSTextureDB::Demand(texname, spTexture, true, false, 0, false, false, true))
                BloodDecalPreload1 = static_cast<NiTexture*>(spTexture);
        }
    }
}
}   // namespace ns_TES_PreloadDefaultModels
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
