// Functions of bsshader/visibility/BSPrecomputedVisibility in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x1427ae4b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoQuery {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiCamera;
class NiAVObject;
struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, unsigned int N> class BSTObjectArena;
namespace BSPreCulledObjects { struct ObjectRecord; }

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

// The Umbra 3 runtime is a static library without names in the map: its members are called through FUN_ placeholders,
// wrapped in inline members that carry the library's public names.
namespace Umbra {
class Tome;
class TomeCollection;
class Query;
class IndexList;
class Visibility;
class OcclusionBuffer;
class ShadowCullerExt;
class DebugRenderer;
class Vector3 {
public:
    float v[3];
};
}
extern Umbra::Query* Umbra_QueryExt_ctor_Umbra_Tome(void* self, const Umbra::Tome* tome);                 // Umbra::Query::Query(const Tome*)
extern Umbra::Query* Umbra_QueryExt_ctor_Umbra_TomeCollection(void* self, const Umbra::TomeCollection* collection); // Umbra::Query::Query(const TomeCollection*)
extern void Umbra_Query_dtor(Umbra::Query* self);                                           // Umbra::Query::~Query
extern void Umbra_Query_setGateStates(Umbra::Query* self, Umbra::DebugRenderer* debug);              // Umbra::Query::setDebugRenderer
extern int Umbra_Query_queryPortalVisibility(Umbra::Query* self, unsigned int flags, const Umbra::Visibility& visibility, const void* camera,
                         float distance, float accurateDistance, const int* clusters, int numClusters, int numThreads,
                         int threadId);                                                  // Umbra::Query::queryPortalVisibility
extern int Umbra_QueryExt_buildMaskShadowCuller(Umbra::Query* self, Umbra::ShadowCullerExt* culler, const Umbra::Visibility& visibility,
                         const Umbra::Vector3* lightDir, const Umbra::Vector3* dynBounds, int numDynBounds,
                         const float* maxDistance, int flags, const void* extra, int extraCount);
extern int Umbra_QueryExt_queryStaticShadowCasters(Umbra::Query* self, Umbra::ShadowCullerExt* culler, Umbra::IndexList* outObjects, int flags,
                         int jobIdx, int numJobs, const void* extra);
extern int Umbra_TomeCollection_getObjectCount(const Umbra::TomeCollection* self);                             // Umbra::TomeCollection::getObjectCount
extern unsigned int Umbra_TomeCollection_getObjectUserID(const Umbra::TomeCollection* self, int idx);           // Umbra::TomeCollection::getObjectUserID
extern void Umbra_IndexList_ctor_int_int_int(Umbra::IndexList* self, int* arr, int capacity, int size);     // Umbra::IndexList::IndexList
extern int Umbra_IndexList_getSize(const Umbra::IndexList* self);                                  // Umbra::IndexList::getSize
extern void Umbra_IndexList_setSize(Umbra::IndexList* self, int size);                             // Umbra::IndexList::setSize
extern int* Umbra_IndexList_getPtr(const Umbra::IndexList* self);                                 // Umbra::IndexList::getPtr
extern void Umbra_Visibility_ctor(Umbra::Visibility* self);                                      // Umbra::Visibility::Visibility
extern void Umbra_Visibility_setOutputObjects(Umbra::Visibility* self, Umbra::IndexList* objects);           // Umbra::Visibility::setOutputObjects
extern void Umbra_Visibility_setOutputBuffer(Umbra::Visibility* self, Umbra::OcclusionBuffer* buffer);      // Umbra::Visibility::setOutputBuffer

namespace Umbra {
class Tome {
public:
    int getObjectCount() const;
    unsigned int getObjectUserID(int idx) const;
};
class TomeCollection {
public:
    int getObjectCount() const { return Umbra_TomeCollection_getObjectCount(this); }
    unsigned int getObjectUserID(int idx) const { return Umbra_TomeCollection_getObjectUserID(this, idx); }
};
class IndexList {
public:
    IndexList(int* arr, int capacity, int size = 0) { Umbra_IndexList_ctor_int_int_int(this, arr, capacity, size); }
    int getSize() const { return Umbra_IndexList_getSize(this); }
    void setSize(int size) { Umbra_IndexList_setSize(this, size); }
    int* getPtr() const { return Umbra_IndexList_getPtr(this); }
    char m_mem[0x20];
};
class Visibility {
public:
    Visibility() { Umbra_Visibility_ctor(this); }
    void setOutputObjects(IndexList* objects) { Umbra_Visibility_setOutputObjects(this, objects); }
    void setOutputBuffer(OcclusionBuffer* buffer) { Umbra_Visibility_setOutputBuffer(this, buffer); }
    char m_mem[0x80];
};
class CameraTransform {
public:
    CameraTransform();
    char m_mem[0x200];
};
}

extern bool BSPrecomputedVisibility_DoMultithreadedVisQuery_uValue_str;                  // background queries enabled
extern float BSPrecomputedVisibility_fAccurateOcclusionThreshold;
extern bool BSPrecomputedVisibility_bUseCameraBufferZone;
extern float BSPrecomputedVisibility_fUncertaintyDistance;
extern Umbra::DebugRenderer* BSPrecomputedVisibility_DoorStateData_pDoors;
extern char BSGraphics_gRenderer[];                // renderer object locked around the wait
extern bool BSGraphics_Renderer_TryUnlockForDebugGeometry(void* self);
extern void BSGraphics_Renderer_LockForDebugGeometry(void* self);
extern bool BSDynamicObjectQueryManager_QEnabled();                // BSDynamicObjectQueryManager::QActive

template <class T, class Policy>
class BSTSet {
public:
    unsigned int Size() const { return uiSize - uiFree; }
    unsigned int pad00;
    unsigned int pad04;
    unsigned int pad08;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pEntries[3];
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
public:
    explicit BSScrapArray(uint32_t auiReserveSize) { InitialReserve(Functor(this), auiReserveSize, sizeof(T)); }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T* begin() {
        T* first = static_cast<T*>(data);
        if (!size)
            first = 0;
        return first;
    }
    uint32_t GetSize() const { return size; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;
public:
    bool SetSize(uint32_t aiNewSize);
    // inline here because the game's code has the body in line at the rain site
    void SetAllocSize(uint32_t aiAllocSize) { BSTArrayBase::SetAllocSize(Functor(this), this->capacity, aiAllocSize, sizeof(T)); }
    T* GetData() { return static_cast<T*>(this->data); }
    uint32_t Add(const T& arItem) {
        uint32_t uiIndex = AddUninitialized(Functor(this), this->capacity, sizeof(T));
        new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }
};
// The game calls the kept copy of BSTArray<unsigned int>::SetAllocSize at the shadow site and has the same body in line
// at the rain site; a member cannot be both, so the call goes through the placeholder.
extern void BSTArray_unsigned_int_BSTArrayHeapAllocator_SetAllocSize(BSTArray<unsigned int, BSTArrayHeapAllocator>* self, unsigned int aiAllocSize);

class BitBuffer {
public:
    void SetSize(int aSize);
    bool GetBit(int aiBit) const {
        if (!pData)
            return false;
        return (pData[aiBit >> 5] & (1 << (aiBit & 31))) != 0;
    }
    void SetBit(int aiBit) {
        if (pData)
            pData[aiBit >> 5] |= 1 << (aiBit & 31);
    }
    // true when the bit was already set
    bool TestAndSet(int aiBit) {
        if (GetBit(aiBit))
            return true;
        SetBit(aiBit);
        return false;
    }
    unsigned int* pData;
    int iSize;
};

struct BSEventFlag {
    void Wait() { WaitForSingleObjectEx(hEvent, 0xffffffff, 0); }
    void* hEvent;
};

extern void BSJobs_JobList_Wait(void* self);      // BSJobs::JobList::Reset
namespace BSJobs {
class JobList {
public:
    void AddJob(void (*aFunction)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitForJobList, bool abSingleThreaded);
    void Reset() { BSJobs_JobList_Wait(this); }
};
}

namespace BSDynamicObjectQueryManager {
typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> ObjectArena;
void ExecuteQuery_OcclusionBuffer(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA,
                                  const NiCamera* apCamera, const Umbra::OcclusionBuffer* apUmbraObject,
                                  bool aUpdateFadeNodes, ObjectArena* apOUTVisibleObjects,
                                  BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
void ExecuteQuery_ShadowCullerExt(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA,
                                  const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                  bool aUpdateFadeNodes, ObjectArena* apOUTVisibleObjects,
                                  BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
}

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace BSPrecomputedVisibility {
typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> ObjectArena;

namespace DoorStateData {
template <class T> void Update(T* apUmbraObject);
}
void SetupUmbraCameraTransform(NiCamera* apCamera, Umbra::CameraTransform& arOUTUmbraCameraTransform);

struct TomeCollection {
    void* pad00;
    Umbra::TomeCollection* pUmbraTomeCollection;
    // the PDB gives no members for this class; names are descriptive
    Umbra::TomeCollection* Get() const { return pUmbraTomeCollection; }
};

enum { NUM_BACKGROUND_QUERIES = 4 };
// unsigned: the listing compares the signed loop counter against it with an unsigned branch (cmp ebx, 5; jb)
static const unsigned int NUM_BACKGROUND_SHADOW_QUERIES = 5;

struct BackgroundQuery {
    void CombineResult(const BackgroundQuery& arOtherQuery);
    char QueryBuffer[0x19200];
    unsigned int* pVisibleBits;
    Umbra::OcclusionBuffer* pOcclusionBuffer;
    int eError;
    int pad19214;
    int iObjectCount;
    int pad1921c;
};

struct BackgroundShadowQuery {
    template <class T> void PrepareForQuery(T* apTome, Umbra::ShadowCullerExt* apShadowCuller);
    Umbra::Query* QQuery() { return reinterpret_cast<Umbra::Query*>(QueryBuffer); }
    void DoQuery() {
        Umbra_QueryExt_queryStaticShadowCasters(QQuery(), pShadowCuller, &Objects, 0, iJobIndex, NUM_BACKGROUND_SHADOW_QUERIES, 0);
    }
    char QueryBuffer[0x19000];
    Umbra::ShadowCullerExt* pShadowCuller;
    Umbra::IndexList Objects;
    int pad19028[3];
    int iJobIndex;
};

class MultiCellVisibilityData {
public:
    enum QueryMode { QUERY_NONE = 0, QUERY_SINGLE_CELL = 1, QUERY_MULTI_CELL = 2 };

    bool DoQuery(NiCamera* apCamera, BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTVisibleIDs,
                 ObjectArena* apOUTVisibleObjects, bool abDirectionalShadow, const NiPoint3& aLightDirection,
                 float afShadowFarPlane, BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTShadowVisibleIDs,
                 ObjectArena* apOUTShadowVisibleObjects, bool abDirectionalRain, const NiPoint3& aRainDirection,
                 float afRainFarPlane, BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTRainVisibleIDs,
                 ObjectArena* apOUTRainVisibleObjects);
    void TrySwapTomes();

private:
    void DoDynamicObjectQuery_OcclusionBuffer(const NiCamera* apCamera, const Umbra::OcclusionBuffer* apUmbraObject,
                                              bool abUpdateFadeNodes, ObjectArena* apOUTVisibleObjects,
                                              BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
    template <class T>
    void DoDynamicObjectQuery(const NiCamera* apCamera, const T* apUmbraObject, bool abUpdateFadeNodes,
                              ObjectArena* apOUTVisibleObjects, BSScrapArray<Umbra::Vector3>* apOUTDynamicObjectBoundsA);
    static void LaunchShadowQueryFn(void* apData);

    // members at their PDB offsets and names; the ones this function does not touch are byte blocks or plain pointers
    char pad00[0x40];
    BSEventFlag QueryDoneEvent;
    BSJobs::JobList* pQueryJobList;
    BSEventFlag ShadowQueryDoneEvent;
    BSJobs::JobList* pShadowQueryJobList;
    BitBuffer DuplicateMask;
    char ActiveCellVisibilityDataA[0x18];
    BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy> DynamicObjectsA;
    char PendingDynamicObjectUpdatesA[0x18];
    void* spTomeCollectionBuildTask;
    const Umbra::Tome* pSingleCellUmbraTome;
    BSTSmartPointer<TomeCollection> spUmbraTomeCollection;
    BSTSmartPointer<TomeCollection> spPendingUmbraTomeCollection;
    Umbra::ShadowCullerExt* pShadowCuller;
    Umbra::ShadowCullerExt* pRainCuller;
    QueryMode CurrentQueryMode;
    bool bIsPaused;
    bool bNeedsBuild;
    BackgroundQuery* pBackgroundQueriesA;
    BackgroundShadowQuery* pBackgroundShadowQueriesA;
    Umbra::OcclusionBuffer* pUmbraOcclusionBuffer;
};

// src: PC_PDB_2019 0x1427ae4b0
bool MultiCellVisibilityData::DoQuery(NiCamera* apCamera, BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTVisibleIDs,
                                      ObjectArena* apOUTVisibleObjects, bool abDirectionalShadow,
                                      const NiPoint3& aLightDirection, float afShadowFarPlane,
                                      BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTShadowVisibleIDs,
                                      ObjectArena* apOUTShadowVisibleObjects, bool abDirectionalRain,
                                      const NiPoint3& aRainDirection, float afRainFarPlane,
                                      BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTRainVisibleIDs,
                                      ObjectArena* apOUTRainVisibleObjects)
{
    bool bResult = false;
    if (CurrentQueryMode != QUERY_NONE) {
        MemoryManager::AutoScrapBuffer qb(0x19000, 0x10);
        // pQuery, uiObjectCount and eError are not PDB locals (it lists frame locals only); the listing keeps them in
        // rsp+0x50, ebx / the this home, and ebx
        Umbra::Query* pQuery;
        unsigned int uiObjectCount;
        if (CurrentQueryMode == QUERY_SINGLE_CELL) {
            pQuery = qb.pPtr ? Umbra_QueryExt_ctor_Umbra_Tome(qb.pPtr, pSingleCellUmbraTome) : 0;
            uiObjectCount = pSingleCellUmbraTome->getObjectCount();
            DoorStateData::Update<const Umbra::Tome>(pSingleCellUmbraTome);
        } else if (CurrentQueryMode == QUERY_MULTI_CELL) {
            pQuery = qb.pPtr ? Umbra_QueryExt_ctor_Umbra_TomeCollection(qb.pPtr, spUmbraTomeCollection->Get()) : 0;
            uiObjectCount = spUmbraTomeCollection->Get()->getObjectCount();
            DoorStateData::Update<Umbra::TomeCollection>(spUmbraTomeCollection->Get());
        } else {
            return false;
        }
        if (BSPrecomputedVisibility_DoorStateData_pDoors)
            Umbra_Query_setGateStates(pQuery, BSPrecomputedVisibility_DoorStateData_pDoors);

        MemoryManager::AutoScrapBuffer ob(uiObjectCount * sizeof(int), 0x10);
        Umbra::IndexList objects(static_cast<int*>(ob.pPtr), uiObjectCount);
        Umbra::Visibility visibility;
        int eError;
        if (!BSPrecomputedVisibility_DoMultithreadedVisQuery_uValue_str) {
            Umbra::CameraTransform umbraCameraTransform;
            SetupUmbraCameraTransform(apCamera, umbraCameraTransform);
            visibility.setOutputObjects(&objects);
            visibility.setOutputBuffer(pUmbraOcclusionBuffer);
            unsigned int uiFlags = 0;
            if (BSPrecomputedVisibility_bUseCameraBufferZone)
                uiFlags = 2;
            eError = Umbra_Query_queryPortalVisibility(pQuery, uiFlags, visibility, &umbraCameraTransform, BSPrecomputedVisibility_fUncertaintyDistance,
                                   BSPrecomputedVisibility_fAccurateOcclusionThreshold, 0, 0, 1, 0);
        } else {
            bool bLocked = BSGraphics_Renderer_TryUnlockForDebugGeometry(BSGraphics_gRenderer);
            QueryDoneEvent.Wait();
            pQueryJobList->Reset();
            if (bLocked)
                BSGraphics_Renderer_LockForDebugGeometry(BSGraphics_gRenderer);
            for (int i = 1; i < NUM_BACKGROUND_QUERIES; ++i)
                pBackgroundQueriesA[0].CombineResult(pBackgroundQueriesA[i]);
            BackgroundQuery* pResult = pBackgroundQueriesA;
            const unsigned int* pVisibleBits = pResult->pVisibleBits;
            for (int i = 0; i < pResult->iObjectCount; ++i) {
                if (pVisibleBits[i >> 5] & (1 << (i & 31))) {
                    objects.setSize(objects.getSize() + 1);
                    int iLast = objects.getSize();
                    objects.getPtr()[iLast - 1] = i;
                }
            }
            Umbra::OcclusionBuffer* pBuffer = pBackgroundQueriesA->pOcclusionBuffer;
            pBackgroundQueriesA->pOcclusionBuffer = pUmbraOcclusionBuffer;
            pUmbraOcclusionBuffer = pBuffer;
            eError = pBackgroundQueriesA->eError;
            visibility.setOutputObjects(&objects);
            visibility.setOutputBuffer(pUmbraOcclusionBuffer);
        }

        if (pUmbraOcclusionBuffer && eError == 0) {
            int iVisibleCount = objects.getSize();
            if (iVisibleCount > 0) {
                int* pObject = objects.getPtr();
                int* pEnd = pObject + iVisibleCount;
                arOUTVisibleIDs.SetSize(iVisibleCount);
                unsigned int* pID = arOUTVisibleIDs.GetData();
                if (CurrentQueryMode == QUERY_SINGLE_CELL) {
                    for (; pObject != pEnd; ++pObject, ++pID)
                        *pID = pSingleCellUmbraTome->getObjectUserID(*pObject);
                } else {
                    for (; pObject != pEnd; ++pObject, ++pID)
                        *pID = spUmbraTomeCollection->Get()->getObjectUserID(*pObject);
                }
            }

            if (!abDirectionalShadow && !abDirectionalRain) {
                DoDynamicObjectQuery_OcclusionBuffer(apCamera, pUmbraOcclusionBuffer, true, apOUTVisibleObjects, 0);
            } else {
                BSScrapArray<Umbra::Vector3> dynamicBoundsA(DynamicObjectsA.Size() * 8);
                {
                    // not a PDB local (it lists frame locals only): the listing reads the member before the QActive call
                    const Umbra::OcclusionBuffer* pBuffer = pUmbraOcclusionBuffer;
                    if (BSDynamicObjectQueryManager_QEnabled())
                        BSDynamicObjectQueryManager::ExecuteQuery_OcclusionBuffer(DynamicObjectsA, apCamera, pBuffer, true,
                                                                                  apOUTVisibleObjects, &dynamicBoundsA);
                    else
                        DoDynamicObjectQuery<Umbra::OcclusionBuffer>(apCamera, pBuffer, true, apOUTVisibleObjects,
                                                                     &dynamicBoundsA);
                }

                if (abDirectionalShadow) {
                    eError = Umbra_QueryExt_buildMaskShadowCuller(pQuery, pShadowCuller, visibility,
                                           reinterpret_cast<const Umbra::Vector3*>(&aLightDirection),
                                           dynamicBoundsA.begin(), dynamicBoundsA.GetSize() / 2,
                                           afShadowFarPlane > 0.0f ? &afShadowFarPlane : 0, 0, 0, 0);
                    if (eError == 0) {
                        BSTArray_unsigned_int_BSTArrayHeapAllocator_SetAllocSize(&arOUTShadowVisibleIDs, uiObjectCount);
                        DuplicateMask.SetSize(uiObjectCount);
                        for (int i = 0; i < NUM_BACKGROUND_SHADOW_QUERIES; ++i) {
                            if (CurrentQueryMode == QUERY_SINGLE_CELL)
                                pBackgroundShadowQueriesA[i].PrepareForQuery<const Umbra::Tome>(pSingleCellUmbraTome,
                                                                                               pShadowCuller);
                            else if (CurrentQueryMode == QUERY_MULTI_CELL)
                                pBackgroundShadowQueriesA[i].PrepareForQuery<Umbra::TomeCollection>(
                                    spUmbraTomeCollection->Get(), pShadowCuller);
                            if (i > 0)
                                pShadowQueryJobList->AddJob(LaunchShadowQueryFn, &pBackgroundShadowQueriesA[i], 0);
                        }
                        pShadowQueryJobList->Submit(0, false);
                        pBackgroundShadowQueriesA[0].DoQuery();
                        ShadowQueryDoneEvent.Wait();
                        pShadowQueryJobList->Reset();
                        for (int i = 0; i < NUM_BACKGROUND_SHADOW_QUERIES; ++i) {
                            int iCount = pBackgroundShadowQueriesA[i].Objects.getSize();
                            int* pObject = pBackgroundShadowQueriesA[i].Objects.getPtr();
                            int* pEnd = pObject + iCount;
                            while (pObject != pEnd) {
                                int iObject = *pObject++;
                                if (DuplicateMask.TestAndSet(iObject))
                                    continue;
                                if (CurrentQueryMode == QUERY_SINGLE_CELL)
                                    arOUTShadowVisibleIDs.Add(pSingleCellUmbraTome->getObjectUserID(iObject));
                                else
                                    arOUTShadowVisibleIDs.Add(
                                        spUmbraTomeCollection->Get()->getObjectUserID(iObject));
                            }
                        }
                        // as above: the member is read before the QActive call
                        const Umbra::ShadowCullerExt* pCuller = pShadowCuller;
                        if (BSDynamicObjectQueryManager_QEnabled())
                            BSDynamicObjectQueryManager::ExecuteQuery_ShadowCullerExt(DynamicObjectsA, apCamera, pCuller,
                                                                                      false, apOUTShadowVisibleObjects, 0);
                        else
                            DoDynamicObjectQuery<Umbra::ShadowCullerExt>(apCamera, pCuller, false,
                                                                         apOUTShadowVisibleObjects, 0);
                    }
                }

                if (abDirectionalRain && afRainFarPlane > 0.0f) {
                    float maxraindist = afRainFarPlane;
                    eError = Umbra_QueryExt_buildMaskShadowCuller(pQuery, pRainCuller, visibility,
                                           reinterpret_cast<const Umbra::Vector3*>(&aRainDirection),
                                           dynamicBoundsA.begin(), dynamicBoundsA.GetSize() / 2, &maxraindist, 0, 0, 0);
                    if (eError == 0) {
                        arOUTRainVisibleIDs.SetAllocSize(uiObjectCount);
                        DuplicateMask.SetSize(uiObjectCount);
                        for (int i = 0; i < NUM_BACKGROUND_SHADOW_QUERIES; ++i) {
                            if (CurrentQueryMode == QUERY_SINGLE_CELL)
                                pBackgroundShadowQueriesA[i].PrepareForQuery<const Umbra::Tome>(pSingleCellUmbraTome,
                                                                                               pRainCuller);
                            else if (CurrentQueryMode == QUERY_MULTI_CELL)
                                pBackgroundShadowQueriesA[i].PrepareForQuery<Umbra::TomeCollection>(
                                    spUmbraTomeCollection->Get(), pRainCuller);
                            if (i > 0)
                                pShadowQueryJobList->AddJob(LaunchShadowQueryFn, &pBackgroundShadowQueriesA[i], 0);
                        }
                        pShadowQueryJobList->Submit(0, false);
                        pBackgroundShadowQueriesA[0].DoQuery();
                        ShadowQueryDoneEvent.Wait();
                        pShadowQueryJobList->Reset();
                        for (int i = 0; i < NUM_BACKGROUND_SHADOW_QUERIES; ++i) {
                            int iCount = pBackgroundShadowQueriesA[i].Objects.getSize();
                            int* pObject = pBackgroundShadowQueriesA[i].Objects.getPtr();
                            int* pEnd = pObject + iCount;
                            while (pObject != pEnd) {
                                int iObject = *pObject++;
                                if (DuplicateMask.TestAndSet(iObject))
                                    continue;
                                if (CurrentQueryMode == QUERY_SINGLE_CELL)
                                    arOUTRainVisibleIDs.Add(pSingleCellUmbraTome->getObjectUserID(iObject));
                                else
                                    arOUTRainVisibleIDs.Add(
                                        spUmbraTomeCollection->Get()->getObjectUserID(iObject));
                            }
                        }
                        DoDynamicObjectQuery<Umbra::ShadowCullerExt>(apCamera, pRainCuller, false,
                                                                     apOUTRainVisibleObjects, 0);
                    }
                }
            }
            bResult = true;
        }
        Umbra_Query_dtor(pQuery);
        pSingleCellUmbraTome = 0;
        CurrentQueryMode = QUERY_NONE;
    }
    TrySwapTomes();
    return bResult;
}
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoQuery
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
