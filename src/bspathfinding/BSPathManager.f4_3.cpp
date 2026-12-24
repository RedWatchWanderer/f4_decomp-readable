// Functions of bspathfinding/BSPathManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include <new.h>
#include <stdlib.h>

// @f4 0x1424a60d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PathingTaskData_ProcessPhysicsPathingTask {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSPathingRequest;
class BSPathingSolution;
class BSActorPathingMessageQueue;
class BSPathingNode;
class PathManagerImpl;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_RESULT_0 = 0
};

enum RAYCAST_REQUEST_TYPE
{
    RAYCAST_REQUEST_TYPE_0 = 0
};

struct BSRayCastPathRequest
{
    RAYCAST_REQUEST_TYPE eType;
    uint8_t unknown004[4];
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spInitialPathRequest;
    uint8_t unknown018[0x70];
};

struct BSRayCastPath
{
    RAYCAST_REQUEST_TYPE eType;
    RAYCASTPATH_RESULT eResult;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
};

class BSPathingSearchRayCast
{
public:
    BSPathingSearchRayCast(float fMaxTime);
    virtual ~BSPathingSearchRayCast();
    RAYCASTPATH_RESULT BuildPath(BSRayCastPathRequest& request, BSRayCastPath& path);

private:
    uint8_t unknown008[0xc0];
};

class BSPathing
{
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& spRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& spSolution);
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS; // pathing singleton instance pointer
extern float BSPrecisionTimer_fFrequencyMS; // BSPrecisionTimer::fFrequencyMS
extern float BSPrecisionTimer_fFrequencyMSRecip; // BSPrecisionTimer::fFrequencyMSRecip
extern float real_7f7fffff;

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    void Reset(float aSeconds)
    {
        iStartTime = GetTimer();
        iTargetTime = (__int64)(BSPrecisionTimer_fFrequencyMS * aSeconds);
    }

    bool Check() const
    {
        return iTargetTime != 0 && GetTimer() - iStartTime > iTargetTime;
    }

    float RemainingTime() const
    {
        if (iTargetTime != 0)
            return (float)(iStartTime + iTargetTime - GetTimer()) * BSPrecisionTimer_fFrequencyMSRecip;
        return real_7f7fffff;
    }

    __int64 iStartTime;
    __int64 iTargetTime;
};

struct BSPerformanceTimer
{
    uint8_t unknown000;
};

class BSPathManager
{
public:
    BSPathManager()
    {
        UpdateTimer.iStartTime = 0;
        UpdateTimer.iTargetTime = 0;
        bForceImmediate = false;
        pImpl = 0;
    }
    ~BSPathManager();

    static BSPathManager* QInstance();

    void SetUpdateTime(float aSeconds) { UpdateTimer.Reset(aSeconds); }
    bool CheckUpdateTime() const { return UpdateTimer.Check(); }
    float QUpdateTimeRemaining() const
    {
        if (UpdateTimer.iTargetTime != 0)
            return (float)(UpdateTimer.iStartTime + UpdateTimer.iTargetTime - BSPrecisionTimer::GetTimer()) * BSPrecisionTimer_fFrequencyMSRecip;
        return real_7f7fffff;
    }

    PathManagerImpl* pImpl;
    BSPrecisionTimer UpdateTimer;
    BSPerformanceTimer PerformanceTimer;
    bool bForceImmediate;
};

extern BSPathManager BSPathManager_QInstance_instance; // the path manager instance (src: PC_PDB_2019 0x14000e820)
extern unsigned int BSPathManager_QInstance_local_static_guard;
void atexit_BSPathManager_QInstance_instance(); // dynamic atexit destructor for 'instance' (src: PDB 1.10.155)

// Q14: the function-local static of this function, written out as the compiler generates it (guard bit,
// construction, registration), because its symbols are only known as placeholders.
BSPathManager* BSPathManager::QInstance()
{
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        new (&BSPathManager_QInstance_instance) BSPathManager();
        atexit(atexit_BSPathManager_QInstance_instance);
    }
    return &BSPathManager_QInstance_instance;
}

enum MEM_CONTEXT
{
    MEM_CONTEXT_0 = 0
};

// Scoped guard that files allocations under one memory context for its lifetime.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bOverridable, const char* apFile, int aiLine)
        : iOldMemContext((MEM_CONTEXT)etMemContextS_2)
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

class IPathBuilder
{
public:
    virtual ~IPathBuilder();
    virtual bool BuildPath() = 0;
    virtual bool CheckSearchFinished() const = 0;
};

class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    static void ProcessPhysicsPathingTask(void* apData);

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    IPathBuilder* pPathBuilder;
    PathingTaskData* pNext;
    BSSpinLock RayCastLock;
    BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator> RayCastRequests;
    BSTArray<BSRayCastPath*, BSTArrayHeapAllocator> RayCastPaths;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue;
    bool bWaitingForRayCasts;
    bool bWaitingForHavokPath;
    bool bRunning;
    bool bYielding;
    bool bAttachFailed;
    bool bFirstOfJobBatch;
};

// src: PC_PDB_2019 0x1424a60d0
void PathingTaskData::ProcessPhysicsPathingTask(void* apData)
{
    AutoMemContext memContext((MEM_CONTEXT)74, false, 0, 0);
    PathingTaskData* pTaskData = static_cast<PathingTaskData*>(apData);

    if (pTaskData->bFirstOfJobBatch)
        BSPathManager::QInstance()->SetUpdateTime(5.0f);

    if (BSPathManager::QInstance()->CheckUpdateTime())
        return;

    if (pTaskData->bWaitingForRayCasts)
    {
        if (pTaskData->RayCastPaths.size > 0)
        {
            BSAutoLock<BSSpinLock> lock(pTaskData->RayCastLock);
            RAYCASTPATH_RESULT eResult = (RAYCASTPATH_RESULT)1;
            unsigned int uiRayCastIndex = 0;
            while (pTaskData->bWaitingForRayCasts && eResult != 0)
            {
                if (BSPathManager::QInstance()->CheckUpdateTime())
                    break;

                BSPathingSearchRayCast rayCastSearch(BSPathManager::QInstance()->QUpdateTimeRemaining());

                eResult = static_cast<BSRayCastPath**>(pTaskData->RayCastPaths.QBuffer())[uiRayCastIndex]->eResult;
                if (eResult == 0)
                    eResult = rayCastSearch.BuildPath(*static_cast<BSRayCastPathRequest**>(pTaskData->RayCastRequests.QBuffer())[uiRayCastIndex], *static_cast<BSRayCastPath**>(pTaskData->RayCastPaths.QBuffer())[uiRayCastIndex]);

                bool& rbWaiting = pTaskData->bWaitingForRayCasts;
                rbWaiting = eResult == 0 || ++uiRayCastIndex < pTaskData->RayCastRequests.size;
            }
        }
        else
        {
            pTaskData->bWaitingForRayCasts = false;
        }
    }
    else if (pTaskData->bWaitingForHavokPath)
    {
        BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->BuildPath(pTaskData->spRequest, pTaskData->spSolution);
        pTaskData->bWaitingForHavokPath = pTaskData->pPathBuilder && !pTaskData->pPathBuilder->CheckSearchFinished();
    }

    pTaskData->bAttachFailed = true;
}
}   // namespace ns_PathingTaskData_ProcessPhysicsPathingTask
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
