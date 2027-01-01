#include "f4_common.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSNonReentrantSpinLock.h"
#include <new>
#include "shared/BSEventFlag.h"
#include "BSTSingletonSDM.h"
#include "types/hkTaskQueue.h"
#include "types/hkThreadPool.h"

namespace BSStringPool { class Entry; }
class BSFixedString {
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

namespace BSJobs {
class JobListLocal;
class JobList {
    JobListLocal* pJob;
public:
    JobList(const BSFixedString&, unsigned char, unsigned, unsigned, unsigned, bool, BSEventFlag*, bool);
};
}
class bhkThreadPool : public hkThreadPool {
public:
    hkTaskQueue* uiUnknown10; // meaning unknown
    unsigned uiUnknown18; // meaning unknown
    BSJobs::JobList* uiUnknown20; // meaning unknown
    BSEventFlag* uiUnknown28; // meaning unknown
    BSNonReentrantSpinLock uiUnknown30; // meaning unknown
    unsigned uiUnknown34; // meaning unknown

    bhkThreadPool(BSJobs::JobList* list, BSEventFlag* event)
        : uiUnknown20(list), uiUnknown28(event)
    {
        uiUnknown30.uiLock = 0;
    }
};
struct hkJobQueueHwSetup {
    hkJobQueueHwSetup();
    ~hkJobQueueHwSetup();
    unsigned m_cellRules; // meaning unknown
    bool m_noSpu; // meaning unknown
    unsigned m_spuSchedulePolicy; // meaning unknown
    unsigned m_numCpuThreads; // meaning unknown
    void* m_threadIdsSharingCaches_m_data; // meaning unknown
    int m_threadIdsSharingCaches_m_size; // meaning unknown
    unsigned m_threadIdsSharingCaches_m_capacityAndFlags; // meaning unknown
};
struct hkJobQueueCinfo {
    hkJobQueueHwSetup m_jobQueueHwSetup; // meaning unknown
    unsigned m_maxNumJobTypes; // meaning unknown
};
class hkJobQueue {
public:
    hkJobQueue(const hkJobQueueCinfo&);
};
class hclWorld { public: static void registerWithJobQueue(hkJobQueue*); };
class hkbBehaviorJobQueueUtils { public: static void registerWithJobQueue(hkJobQueue*); };
enum MEM_CONTEXT
{
};
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
class bhkMultithreadedSystem : public BSTSingletonSDM<bhkMultithreadedSystem, BSTSingletonSDMOpStaticBuffer> {
    SettingT<INISettingCollection> iNumThreads;
    unsigned uiMTResourceOwner;
    hkJobQueue* pJobQueue;
    hkThreadPool* pJobThreadPool;
    BSEventFlag JobsComplete;
    BSJobs::JobList* pJobList;
    void InitMTSystem(unsigned const& arIdToAcquireFor, bool abLargerSPUBufferSize);
};

// src: PC_PDB_2019 0x141db90b0
void bhkMultithreadedSystem::InitMTSystem(unsigned const& arIdToAcquireFor, bool abLargerSPUBufferSize)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(50), false, 0, 0);
    uiMTResourceOwner = arIdToAcquireFor;
    pJobList = new BSJobs::JobList(BSFixedString("HavokJobs"), 1, 6, 3, 1, false, &JobsComplete, false);

    bhkThreadPool* pool = new bhkThreadPool(pJobList, &JobsComplete);
    if (pool) {
        pool->uiUnknown34 = 4;
    }
    pJobThreadPool = pool;

    hkJobQueueCinfo jobQueueInfo;
    jobQueueInfo.m_jobQueueHwSetup.m_numCpuThreads = iNumThreads.uValue.i;
    jobQueueInfo.m_maxNumJobTypes = 15;
    jobQueueInfo.m_jobQueueHwSetup.m_cellRules = 1;
    void* queueMemory = hkMemoryRouter::getInstance().heap().blockAlloc(0x350);
    pJobQueue = queueMemory ? new (queueMemory) hkJobQueue(jobQueueInfo) : 0;
    hkbBehaviorJobQueueUtils::registerWithJobQueue(pJobQueue);
    hclWorld::registerWithJobQueue(pJobQueue);
}
