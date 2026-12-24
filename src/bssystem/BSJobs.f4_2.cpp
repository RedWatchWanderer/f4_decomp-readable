// Functions of bssystem/BSJobs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <io.h>

// @f4 0x141b53f00
namespace ns_BSJobs_JobThread_ThreadProc {
extern void (*BSJobs_pThreadEntryCallback)(); // the per-thread start callback, if any

class BSEventFlag
{
public:
	BSEventFlag() { hEvent = CreateEventA(NULL, FALSE, FALSE, NULL); }
	~BSEventFlag() { CloseHandle(hEvent); }

	HANDLE hEvent;
};

class BSSemaphore
{
public:
	void Wait() { WaitForSingleObject(hSemaphore, INFINITE); }

	HANDLE hSemaphore;
};

namespace BSSystemFileStreamer
{
	BSEventFlag* SetThreadEventFlag(BSEventFlag* apFlag);
	void WaitInactive(unsigned int auiTimeout);
}

class BSThread
{
public:
	virtual ~BSThread();
	virtual unsigned int ThreadProc() = 0;

	char pad08[0x50 - 0x8];
};

namespace BSJobs
{
	class JobThread : public BSThread
	{
	private:
		virtual unsigned int ThreadProc();
		void RunJob();

		char pad050[0xa50 - 0x50];
		BSSemaphore* pSemaphore;
		char pada58[0xa74 - 0xa58];
		volatile bool bShutDown;
	};

	// src: PC_PDB_2019 0x141b53f00 (BSSystem/BSJobs.cpp)
	unsigned int JobThread::ThreadProc()
	{
		if (BSJobs_pThreadEntryCallback)
			BSJobs_pThreadEntryCallback();
		BSEventFlag ioEventFlag;
		BSSystemFileStreamer::SetThreadEventFlag(&ioEventFlag);
		while (!bShutDown)
		{
			pSemaphore->Wait();
			if (!bShutDown)
				RunJob();
		}
		BSSystemFileStreamer::WaitInactive(0xffffffff);
		return 0;
	}
}
}   // namespace ns_BSJobs_JobThread_ThreadProc

// @f4 0x141b54110
namespace ns_BSJobs_JobListLocal_TryWait {
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apElem) : m_pElem(apElem) {}
        ~iterator() {}
        T* operator->() const { return m_pElem; }

    private:
        T* m_pElem;
    };

    bool empty() const { return size == 0; }
    iterator back() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + (size - 1)); }
};

template <class T>
class BSTAtomicValue
{
public:
    T value;
};

class BSEventFlag
{
public:
    void* hEvent;
};

namespace BSJobs {

class JobListLocal
{
public:
    struct JobInstance;

    bool TryWait();
    void Wait();
    void Reset();
    bool IsDone() const { return (Flags >> 1) & 1; }

    BSTArray<JobInstance, BSTArrayHeapAllocator> JobA;
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountA;
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountAStatic;
    BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator> StalledJobCountA;
    BSFixedString Name;
    BSEventFlag ThreadSignOffEvent;
    BSTAtomicValue<__int64> lDoneGuards[4];
    BSTAtomicValue<__int64> CurrentJob;
    BSTAtomicValue<__int64> lNumThreadsSignedUp;
    BSTAtomicValue<__int64> lVersion;
    BSTAtomicValue<__int64>* lpWaitForGuard;
    BSEventFlag* pEventFlag;
    unsigned int NumSyncs;
    unsigned int LastSignalJob;
    unsigned int CurrentDoneGuard;
    unsigned int UsedThreads;
    unsigned int Flags;
    unsigned char OverallPriority;
};

inline void JobListLocal::Wait()
{
    if (!JobA.empty())
    {
        if (IsDone())
            return;
        if (SignalJobCountA.empty())
            return;
        while (SignalJobCountA.back()->value > 0)
            SwitchToThread();
        _InterlockedIncrement64(&lVersion.value);
        while (lNumThreadsSignedUp.value > 0)
            WaitForSingleObjectEx(ThreadSignOffEvent.hEvent, 0xffffffff, 0);
        Reset();
    }
    Flags |= 2;
}

// src: PC_PDB_2019 0x141b54110
bool JobListLocal::TryWait()
{
    if (!JobA.empty() && SignalJobCountA.back()->value > 0)
        return false;
    Wait();
    return true;
}

}
}   // namespace ns_BSJobs_JobListLocal_TryWait
