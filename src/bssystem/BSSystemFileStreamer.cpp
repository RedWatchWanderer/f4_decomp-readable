// Functions of bssystem/BSSystemFileStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <Windows.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include <atomic>
#include "shared/BSEventFlag.h"
#include "shared/BSSystemFile.h"
#include "shared/Bucket.h"
#include "shared/ScatterEntry.h"
#include "BSTSingletonImplicit.h"
#include "layout/BSSystemFileStreamer_ControlRequest.h"
#include "layout/BSSystemFileStreamer_Streamer.h"
#include "layout/BSTArray_unsigned_int64.h"
#include "layout/BSTAtomicValue_unsigned_int64.h"
#include "layout/ControlRequestTree_Node.h"

namespace BSSystemFileStreamer { struct ControlRequest; }
namespace BSSystemFileStreamer { struct PhysicalRequest; }

// @f4 0x141b48000  bssystem/BSSystemFileStreamer.cpp:2690
namespace ns_BSSystemFileStreamer_Enable {
void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
void BSSystemFileStreamer_Streamer_Enable(void* context, bool flag);

// src: reasoned; BSSystemFileStreamer_Streamer_Enable on the current context (BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance) with the flag. Name unknown.
void BSSystemFileStreamer_Enable(bool abEnable)
{
    BSSystemFileStreamer_Streamer_Enable(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(), abEnable);
}
}   // namespace ns_BSSystemFileStreamer_Enable

// @f4 0x141b48030  bssystem/BSSystemFileStreamer.cpp:2695
namespace ns_BSSystemFileStreamer_QEnabled {
// src: reasoned; the current context keeps a flag byte at +0x275
struct Context {
    char unk000[0x275];
    unsigned char flag;  // 275
};

void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();

// src: reasoned; the flag byte of the current context. Name unknown.
unsigned char BSSystemFileStreamer_QEnabled()
{
    return static_cast<Context*>(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance())->flag;
}
}   // namespace ns_BSSystemFileStreamer_QEnabled

// @f4 0x141b48050  bssystem/BSSystemFileStreamer.cpp:2725
namespace ns_BSSystemFileStreamer_Signal {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();

struct BSSystemFileStreamer_Streamer {
    char unk000[0x118];
    void* ControlHasWork;        // 118
    char unk120[0x155];
    volatile bool bEnabled;  // 275
};

// src: Windows import (SetEvent); signals the current context event when it is waiting. Name unknown.
void BSSystemFileStreamer_Signal()
{
    BSSystemFileStreamer_Streamer* instance = static_cast<BSSystemFileStreamer_Streamer*>(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance());
    if (instance->bEnabled) {
        SetEvent(instance->ControlHasWork);
    }
}
}   // namespace ns_BSSystemFileStreamer_Signal

// @f4 0x141b48090  bssystem/BSSystemFileStreamer.cpp:2701
namespace ns_BSSystemFileStreamer_UncacheAll {
class BSSystemFileStreamerManager;

BSSystemFileStreamerManager* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
void BSSystemFileStreamer_Streamer_RequestUncache(BSSystemFileStreamerManager* streamer, bool block);

namespace BSSystemFileStreamer {

// Drops everything the file streamer has cached, waiting for it when asked to block.  src: modding community (CommonLibF4 + Address Library)
void UncacheAll(bool abBlock)
{
    BSSystemFileStreamer_Streamer_RequestUncache(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(), abBlock);
}

}
}   // namespace ns_BSSystemFileStreamer_UncacheAll

// @f4 0x141b480c0  bssystem/BSSystemFileStreamer.cpp:2708
extern "C" {
    void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(void* param_rcx);
    void BSSystemFileStreamer_Streamer_RegisterPath(void* param_rcx, void* param_rdx, void* param_r8);
}

void BSSystemFileStreamer_GetIDForPath_BSFixedString(void* arID, void* arPath) {
    void* result_rax = BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(arID);
    void* arg_r8 = arPath;
    void* arg_rdx = arID;
    void* arg_rcx = result_rax;

    BSSystemFileStreamer_Streamer_RegisterPath(arg_rcx, arg_rdx, arg_r8);
}

// @f4 0x141b48100  bssystem/BSSystemFileStreamer.cpp:2717
namespace ns_BSSystemFileStreamer_GetIDForPath_char {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z, ??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

struct Registry;
Registry* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance() throw();
void BSSystemFileStreamer_Streamer_RegisterPath(Registry* registry, const char* name, const BSFixedString& key) throw();

void BSSystemFileStreamer_GetIDForPath_char(const char* arID, const char* apPath)
{
    BSSystemFileStreamer_Streamer_RegisterPath(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(), arID, BSFixedString(apPath));
}
}   // namespace ns_BSSystemFileStreamer_GetIDForPath_char

// @f4 0x141b48150  bssystem/BSSystemFileStreamer.cpp:2750
namespace ns_BSSystemFileStreamer_RequestAt {


namespace BSSystemFileStreamer
{
    struct ID { unsigned int uiID; };

    class Streamer
    {
    public:
        bool RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag);

        char pad[0x275];
        volatile bool bRunning;     // +0x275, cleared by the streamer thread on shutdown
    };

    bool RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag);
}

// src: PC_PDB_2019 0x141b48150
bool BSSystemFileStreamer::RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag)
{
    Streamer& instance = BSTSingletonImplicit<Streamer>::QInstance();
    if (instance.bRunning && instance.RequestAt(apFile, arID, aSize, aOffset, aPriority, apEventFlag))
        return true;
    return false;
}
}   // namespace ns_BSSystemFileStreamer_RequestAt

// @f4 0x141b481e0  bssystem/BSSystemFileStreamer.cpp:2809
namespace ns_BSSystemFileStreamer_ReadAt {
class BSSystemFile
{
public:
    enum ErrorCode
    {
        kErrorNone = 0,      // guess: success
        kErrorDisabled = 6   // guess: returned while the streamer is disabled
    };

    unsigned int uiFlags;
    void* hFile;
};

class BSTDefaultScatterTable;

// Only the size (48 bytes) is known here.
template<class Key, class Value, class Table>
class BSTHashMap
{
public:
    unsigned __int64 uiUnknown00;
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
};


class BSCriticalSection
{
public:
    CRITICAL_SECTION Section;   // guess: wraps a Windows critical section (40 bytes)
};


namespace BSSystemFileStreamer
{
    struct ID
    {
        unsigned int uiID;
    };

    struct Entry;
    struct ControlRequest;
    struct AsyncParams;

    class Streamer : public BSTSingletonImplicit<Streamer>
    {
    public:
        // Thread members: only their size (96 bytes) is known here.
        class ControlThread
        {
        public:
            void* pUnknown00;   // meaning unknown (likely a vtable)
            unsigned __int64 uiUnknown08;
            unsigned __int64 uiUnknown10;
            unsigned __int64 uiUnknown18;
            unsigned __int64 uiUnknown20;
            unsigned __int64 uiUnknown28;
            unsigned __int64 uiUnknown30;
            unsigned __int64 uiUnknown38;
            unsigned __int64 uiUnknown40;
            unsigned __int64 uiUnknown48;
            unsigned __int64 uiUnknown50;
            unsigned __int64 uiUnknown58;
        };

        class PhysicalReadThread
        {
        public:
            void* pUnknown00;   // meaning unknown (likely a vtable)
            unsigned __int64 uiUnknown08;
            unsigned __int64 uiUnknown10;
            unsigned __int64 uiUnknown18;
            unsigned __int64 uiUnknown20;
            unsigned __int64 uiUnknown28;
            unsigned __int64 uiUnknown30;
            unsigned __int64 uiUnknown38;
            unsigned __int64 uiUnknown40;
            unsigned __int64 uiUnknown48;
            unsigned __int64 uiUnknown50;
            unsigned __int64 uiUnknown58;
        };

        bool Request(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
            unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int* apSignal,
            unsigned int& arSignalCount, unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag);
        void WaitOnSignalCount(const volatile unsigned int* apSignal, unsigned int aCount, bool abCache,
            BSEventFlag* apEventFlag);
        bool ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
            unsigned __int64 aOffset, AsyncParams& arParams);

        virtual ~Streamer();   // guess: the only virtual is not used here

        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> RegisteredPaths;
        BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;
        BSReadWriteLock FileVersionProtect;
        ControlThread Control;
        PhysicalReadThread PhysicalRead;
        BSEventFlag ControlHasWork;
        BSEventFlag PhysicalHasWork;
        BSEventFlag ControlEndPhase;
        BSCriticalSection RegisterProtect;
        BSCriticalSection EnableProtect;
        BSCriticalSection SignalWaitLock;
        unsigned __int64 ServicedFromCache;
        unsigned __int64 Misses;
        unsigned __int64 PinHits;            // BSTAtomicValue<unsigned __int64>
        unsigned __int64 PinMisses;          // BSTAtomicValue<unsigned __int64>
        volatile unsigned __int64 uiUncacheRequestID;
        volatile unsigned __int64 uiUncachedHandledID;
        void* pControlRequestQueue;          // lockless queue, not used here
        void* pPhysicalRequestQueue;         // lockless queue, not used here
        void* pCompletedPhysicalQueue;       // lockless queue, not used here
        Entry* Entries;
        Entry** CacheTable;
        Entry* pAlloc;
        Entry* pAllocEnd;
        Entry* pTombstone;
        Entry** ppTombstoneSlot;
        Entry* pOldestEntry;
        Entry* pOldestHot;
        void* pPageMemAddr;
        char* pPageMemAlloc;
        char* pPageMemEnd;
        ControlRequest* pActiveControl;
        ControlRequest* pPrioTree;
        ControlRequest* pLowestPrio;
        ControlRequest* pFileTree;
        unsigned int uiCurrentID;
        unsigned int ThreadEventTls;
        unsigned int HotEntryCount;
        volatile bool bRun;
        volatile bool bEnabled;
        volatile bool bSignaledForWait;
    };

    // Field names are guesses; the layout matches AsyncParams::Reset and AsyncParams::Wait.
    struct AsyncParams
    {
        BSEventFlag* pEventFlag;
        unsigned __int64 uiRead;
        volatile unsigned int uiSignal;
        unsigned int uiPriority;
        unsigned int uiSignalsToWait;
        bool bCache;

        AsyncParams(BSEventFlag* apEventFlag, unsigned int aPriority, bool abCache)
            : pEventFlag(apEventFlag), uiRead(0), uiSignal(0), uiPriority(aPriority), uiSignalsToWait(0), bCache(abCache)
        {
        }

        void Wait() const volatile
        {
            Streamer::QInstance().WaitOnSignalCount(&uiSignal, uiSignalsToWait, bCache, pEventFlag);
        }
    };

    inline bool Streamer::ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
        unsigned __int64 aOffset, AsyncParams& arParams)
    {
        bool bResult = Request(apFile, arID, apBuffer, aSize, aOffset, arParams.uiPriority, &arParams.uiSignal,
            arParams.uiSignalsToWait, &arParams.uiRead, arParams.bCache, arParams.pEventFlag);
        if (bResult)
        {
            WaitOnSignalCount(&arParams.uiSignal, arParams.uiSignalsToWait, arParams.bCache, arParams.pEventFlag);
        }
        return bResult;
    }

    BSSystemFile::ErrorCode ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
        unsigned __int64 aOffset, unsigned __int64& arRead, unsigned int aPriority, bool abCache,
        BSEventFlag* apEventFlag);
}

// src: PC_PDB_2019 0x141b481e0
BSSystemFile::ErrorCode BSSystemFileStreamer::ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer,
    unsigned __int64 aSize, unsigned __int64 aOffset, unsigned __int64& arRead, unsigned int aPriority, bool abCache,
    BSEventFlag* apEventFlag)
{
    Streamer& streamer = Streamer::QInstance();
    AsyncParams params(apEventFlag ? apEventFlag : (BSEventFlag*)TlsGetValue(streamer.ThreadEventTls), aPriority,
        abCache);
    BSSystemFile::ErrorCode result = BSSystemFile::kErrorDisabled;
    if (streamer.bEnabled && streamer.ReadAt(apFile, arID, apBuffer, aSize, aOffset, params))
    {
        result = BSSystemFile::kErrorNone;
    }
    arRead = params.uiRead;
    params.Wait();
    return result;
}
}   // namespace ns_BSSystemFileStreamer_ReadAt

// @f4 0x141b48350  bssystem/BSSystemFileStreamer.cpp:2763
namespace ns_BSSystemFileStreamer_ReadAtAsync_AsyncParams {
class BSSystemFile;
// src: PC_PDB_2019 0x141b48350

extern "C" void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
extern "C" bool BSSystemFileStreamer_Streamer_ReadAtAsync(void* streamer, const void* file, const uint64_t& id, void* buffer, uint64_t size, uint64_t a5, uint64_t a6);

struct Streamer { uint8_t pad[0x275]; volatile uint8_t bEnabled; };

int32_t ReadAtAsync(const BSSystemFile* apFile, const uint64_t& arID, void* apBuffer, uint64_t aSize, uint64_t aOffset, uint64_t arParams) {
    Streamer* instance = (Streamer*)BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
    int32_t result = 6;
    if (instance->bEnabled) {
        if (BSSystemFileStreamer_Streamer_ReadAtAsync(instance, apFile, arID, apBuffer, aSize, aOffset, arParams)) result = 0;
    }
    return result;
}
}   // namespace ns_BSSystemFileStreamer_ReadAtAsync_AsyncParams

// @f4 0x141b483f0  bssystem/BSSystemFileStreamer.cpp:2786
namespace ns_BSSystemFileStreamer_ReadAtAsync_uint {
// src: PC_PDB_2019 (layout)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_FAILED = 6
    };

    uint32_t uiFlags;
    void* hFile;
};


namespace BSSystemFileStreamer
{
    // src: PC_PDB_2019 (layout)
    struct ID
    {
        uint32_t uiID;
    };

    class Streamer
    {
    public:
        bool ReadAtAsync(const BSSystemFile* apFile, const ID& arID, void* apBuffer, uint64_t aSize, uint64_t aOffset,
                         uint32_t aPriority, volatile uint32_t* apSignal, uint32_t& arSignalCount, uint64_t* apRead,
                         bool abCache, BSEventFlag* apEventFlag);

        char pad00[0x275];
        volatile bool bEnabled;   // 0x275
    };

    // src: PC_PDB_2019 0x141b483f0
    BSSystemFile::ErrorCode ReadAtAsync(const BSSystemFile* apFile, const ID& arID, void* apBuffer, uint64_t aSize,
                                        uint64_t aOffset, uint32_t aPriority, volatile uint32_t* apSignal,
                                        uint32_t& arSignalCount, BSEventFlag* apEventFlag, bool abCache,
                                        uint64_t* apRead)
    {
        Streamer& instance = BSTSingletonImplicit<Streamer>::QInstance();
        BSSystemFile::ErrorCode eresult = BSSystemFile::EC_FAILED;
        if (instance.bEnabled)
        {
            if (instance.ReadAtAsync(apFile, arID, apBuffer, aSize, aOffset, aPriority, apSignal, arSignalCount, apRead,
                                     abCache, apEventFlag))
                eresult = BSSystemFile::EC_NONE;
        }
        return eresult;
    }
}
}   // namespace ns_BSSystemFileStreamer_ReadAtAsync_uint

// @f4 0x141b484d0  bssystem/BSSystemFileStreamer.cpp:2828
namespace ns_BSSystemFileStreamer_WaitOnSignalCount {
class BSEventFlag;
extern "C" void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
extern "C" void BSSystemFileStreamer_Streamer_WaitOnSignalCount(void* self, void* a, uint32_t b, uint8_t c, void* d);

extern "C" void BSSystemFileStreamer_WaitOnSignalCount(void* apSignal, uint32_t aSignalCount, bool abCached, BSEventFlag* apEventFlag)
{
    void* p = BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
    BSSystemFileStreamer_Streamer_WaitOnSignalCount(p, apSignal, aSignalCount, abCached, apEventFlag);
}
}   // namespace ns_BSSystemFileStreamer_WaitOnSignalCount

// @f4 0x141b48530  bssystem/BSSystemFileStreamer.cpp:2839
namespace ns_BSSystemFileStreamer_WaitInactive {
// src: PC_PDB_2019 0x141b48530


namespace BSSystemFileStreamer {

// The engine's critical section, locked through BSAutoLock.
struct BSCriticalSection {
    CRITICAL_SECTION cs;

    void Lock() { ::EnterCriticalSection(&cs); }
    void Unlock() { ::LeaveCriticalSection(&cs); }
};

class Streamer {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    HANDLE wakeEvent;       // 0x118
    uint64_t unk120;
    HANDLE inactiveEvent;   // 0x128
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    BSCriticalSection lock; // 0x180
};

void WaitInactive(unsigned int aWaitTimeMS)
{
    Streamer& streamer = BSTSingletonImplicit<Streamer>::QInstance();
    BSAutoLock<BSCriticalSection> lock(streamer.lock);
    ::SetEvent(streamer.wakeEvent);
    ::WaitForSingleObjectEx(streamer.inactiveEvent, aWaitTimeMS, FALSE);
}

}
}   // namespace ns_BSSystemFileStreamer_WaitInactive

// @f4 0x141b485a0  bssystem/BSSystemFileStreamer.cpp:2862
uint64_t BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();

void BSSystemFileStreamer_QueryHitMissStats(uint64_t aHit, uint64_t aMiss, uint64_t aPinHit, uint64_t aPinMiss)
{
    const uint64_t callResult1 = BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1a8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1b0);
    *reinterpret_cast<uint64_t*>(aHit) = (value2 - value3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1b0);
    *reinterpret_cast<uint64_t*>(aMiss) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1b8);
    *reinterpret_cast<uint64_t*>(aPinHit) = value7;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1c0);
    *reinterpret_cast<uint64_t*>(aPinMiss) = value9;
}

// @f4 0x141b48620  bssystem/BSSystemFileStreamer.cpp:2851
namespace ns_BSSystemFileStreamer_UpdateFileVersion {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct BSSystemFileStreamer_Streamer
{
    char pad00[0x38];
    volatile int64_t* FileVersionA_pBuffer;             // 0x38
    char pad40[0x10];
    BSReadWriteLock FileVersionProtect;         // 0x50
};

struct ID
{
    uint32_t uiID;

    void BSSystemFileStreamer_UpdateFileVersion();
};

BSSystemFileStreamer_Streamer* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();

void ID::BSSystemFileStreamer_UpdateFileVersion()
{
    BSSystemFileStreamer_Streamer* stats = BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
    if (uiID != 0xffffffff)
    {
        BSAutoWriteLock guard(&stats->FileVersionProtect);
        _InterlockedIncrement64(&stats->FileVersionA_pBuffer[uiID]);
    }
}
}   // namespace ns_BSSystemFileStreamer_UpdateFileVersion

// @f4 0x141b48680  bssystem/BSSystemFileStreamer.cpp:2881
namespace ns_BSSystemFileStreamer_SetThreadEventFlag {
extern "C" void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(void* self);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(uint32_t index, void* value);

struct Cls {
    uint8_t unk00[0x26c];
    uint32_t tlsIndex;
};

extern "C" void* BSSystemFileStreamer_SetThreadEventFlag(Cls* apEventFlag)
{
    Cls* obj = static_cast<Cls*>(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(apEventFlag));
    void* old = TlsGetValue(obj->tlsIndex);
    TlsSetValue(obj->tlsIndex, apEventFlag);
    return old;
}
}   // namespace ns_BSSystemFileStreamer_SetThreadEventFlag

// @f4 0x141b486e0  bssystem/BSSystemFileStreamer.cpp:2886
namespace ns_BSSystemFileStreamer_GetThreadEventFlag {
struct ThreadState;

struct ThreadStateManager
{
    unsigned long TlsIndex() const
    {
        const size_t tlsIndexOffset = 0x26c;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const unsigned long*>(storage + tlsIndexOffset);
    }
};

ThreadStateManager* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

ThreadState* BSSystemFileStreamer_GetThreadEventFlag()
{
    return static_cast<ThreadState*>(TlsGetValue(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance()->TlsIndex()));
}
}   // namespace ns_BSSystemFileStreamer_GetThreadEventFlag

// @f4 0x141b48700  bssystem/BSSystemFileStreamer.cpp:2892
namespace ns_BSSystemFileStreamer_SetThreadAffinityEnabled {
void BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();

void BSSystemFileStreamer_SetThreadAffinityEnabled(void)
{
    BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
    return;
}
}   // namespace ns_BSSystemFileStreamer_SetThreadAffinityEnabled

// @f4 0x141b48710  bssystem/BSSystemFileStreamer.cpp:2899
// Does nothing (an empty override or callback).
void BSSystemFileStreamer_EnableBulkLoading(bool abEnable)
{
}

// @f4 0x141b48720  bssystem/BSSystemFileStreamer.cpp:2683
namespace ns_BSSystemFileStreamer_AsyncParams_dtor {


namespace BSSystemFileStreamer
{
class Streamer
{
public:
    void WaitOnSignalCount(const volatile uint32_t* apSignal, uint32_t auiCount, bool abCache, BSEventFlag* apEventFlag);
};

struct AsyncParams
{
    BSEventFlag* pEventFlag;                // 0x00
    uint64_t uiRead;                        // 0x08
    volatile uint32_t uiSignal;             // 0x10
    uint32_t uiPriority;                    // 0x14
    uint32_t uiSignalsToWait;               // 0x18
    bool bCache;                            // 0x1c

    void Wait() const volatile;
};

// src: PC_PDB_2019 0x141b48720
void AsyncParams::Wait() const volatile
{
    BSTSingletonImplicit<Streamer>::QInstance().WaitOnSignalCount(&uiSignal, uiSignalsToWait, bCache, pEventFlag);
}
}
}   // namespace ns_BSSystemFileStreamer_AsyncParams_dtor

// @f4 0x141b48760  bssystem/BSSystemFileStreamer.cpp:2662
namespace ns_BSSystemFileStreamer_AsyncParams_Wait {

namespace BSSystemFileStreamer
{
    class Streamer
    {
    public:
        void WaitOnSignalCount(const volatile unsigned int* apSignal, unsigned int auiCount, bool abCache, BSEventFlag* apEvent);
    };

    struct AsyncParams
    {
        BSEventFlag* pEventFlag;
        unsigned long long uiRead;
        volatile unsigned int uiSignal;
        unsigned int uiPriority;
        unsigned int uiSignalsToWait;
        bool bCache;
        void Wait() const volatile;
    };
}


void BSSystemFileStreamer::AsyncParams::Wait() const volatile
{
    BSTSingletonImplicit<Streamer>::QInstance().WaitOnSignalCount(&uiSignal, uiSignalsToWait, bCache, pEventFlag);
}
}   // namespace ns_BSSystemFileStreamer_AsyncParams_Wait

// @f4 0x141b487a0  bssystem/BSSystemFileStreamer.cpp:2669
namespace ns_BSSystemFileStreamer_AsyncParams_Reset {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);

struct AsyncParams {
    void* pEventFlag;
    uint64_t uiRead;
    uint32_t uiSignal;
    uint32_t uiPriority;
    uint32_t uiSignalsToWait;
    uint8_t bCache;
};

extern "C" AsyncParams* BSSystemFileStreamer_AsyncParams_Reset(AsyncParams* self, uint32_t aPriority, bool abCache)
{
    void* p = self->pEventFlag;
    if (p != nullptr) {
        ResetEvent(*reinterpret_cast<void**>(p));
    }
    self->uiPriority = aPriority;
    self->uiRead = 0;
    self->uiSignalsToWait = 0;
    self->uiSignal = 0;
    self->bCache = abCache;
    return self;
}
}   // namespace ns_BSSystemFileStreamer_AsyncParams_Reset

// @f4 0x141b48800  bssystem/BSSystemFileStreamer.cpp:2657
// Does nothing (an empty override or callback).
void BSSystemFileStreamer_ID_dtor()
{
}

// @f4 0x141b48810  bssystem/BSSystemFileStreamer.cpp:2631
namespace ns_BSSystemFileStreamer_Streamer_ControlThread_ThreadProc {
void BSSystemFileStreamer_Streamer_RunControl(void* streamer);

struct ControlThread {
    char unk00[0x50];
    void* pThis;  // 50
    volatile bool bRunning;  // 58
};

// src: reasoned; runs BSSystemFileStreamer_Streamer_RunControl on the streamer with the running flag set; returns 0 (a thread body). Name unknown.
unsigned int BSSystemFileStreamer_Streamer_ControlThread_ThreadProc(ControlThread* thread)
{
    if (thread->pThis) {
        thread->bRunning = true;
        BSSystemFileStreamer_Streamer_RunControl(thread->pThis);
        thread->bRunning = false;
    }
    return 0;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_ControlThread_ThreadProc

// @f4 0x141b48840  bssystem/BSSystemFileStreamer.cpp:2644
namespace ns_BSSystemFileStreamer_Streamer_PhysicalReadThread_ThreadProc {
void BSSystemFileStreamer_Streamer_RunPhysicalRead(void* streamer);

struct PhysicalReadThread {
    char unk00[0x50];
    void* pThis;  // 50
    volatile bool bRunning;  // 58
};

// src: reasoned; runs BSSystemFileStreamer_Streamer_RunPhysicalRead on the streamer with the running flag set; returns 0 (a thread body). Name unknown.
unsigned int BSSystemFileStreamer_Streamer_PhysicalReadThread_ThreadProc(PhysicalReadThread* thread)
{
    if (thread->pThis) {
        thread->bRunning = true;
        BSSystemFileStreamer_Streamer_RunPhysicalRead(thread->pThis);
        thread->bRunning = false;
    }
    return 0;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_PhysicalReadThread_ThreadProc

// @f4 0x141b48900  bssystem/BSSystemFileStreamer.cpp:1995
namespace ns_BSSystemFileStreamer_lambda_1892d44c_operator_call {
struct DrainTask;
void BSSystemFileStreamer_lambda_1892d44c_operator_call(DrainTask* self);

struct BSSystemFileStreamer {
    struct Entry {
        Entry* pLeft; // here a list link: next
        Entry* pRight; // here a list link: prev
        uint64_t uiPageNo;
        void* uiTotalBytes;
        uint64_t unk20[4];
        Entry* pReloadRight;
        uint32_t uiID;
        int32_t uiBusy;
        uint64_t unk50;
        int32_t IsHot;
    };

    struct RequestQueue {
        Entry* QueueA[0x2000];
        volatile uint32_t uiQueueStart;
        uint8_t pad[0x7c];
        volatile uint32_t uiQueueEnd;
    };

    struct Streamer {
        uint8_t unk[0x1e8];
        RequestQueue* pCompletedPhysicalQueue;
        uint8_t unk1f0[0x38];
        Entry* pOldestHot;
        uint8_t unk230[0x40];
        int32_t HotEntryCount;
    private:
        friend void BSSystemFileStreamer_lambda_1892d44c_operator_call(DrainTask* self);
        bool UpdateEntryFileVersion(Entry* entry);
        unsigned int ServiceRequestsFromCache(Entry* entry);
    };
};

struct DrainTask {
    BSSystemFileStreamer::Streamer* __this;
    int* cachedBusyCount;
    uint64_t preloadQueueHead;
    BSSystemFileStreamer::Entry*** ppreloadQueueTail;
};

static BSSystemFileStreamer::Entry* PopRequest(BSSystemFileStreamer::RequestQueue* q)
{
    uint32_t writeIndex = q->uiQueueEnd;
    if (q->uiQueueStart == writeIndex) {
        return 0;
    }
    BSSystemFileStreamer::Entry* e = q->QueueA[q->uiQueueStart];
    q->uiQueueStart = (q->uiQueueStart + 1) & 0x1FFF;
    _mm_mfence();
    return e;
}

// src: PC_PDB_2019 0x141b48900
void BSSystemFileStreamer_lambda_1892d44c_operator_call(DrainTask* self)
{
    BSSystemFileStreamer::Entry* entry = PopRequest(self->__this->pCompletedPhysicalQueue);
    while (entry) {
        --*self->cachedBusyCount;
        if (self->__this->UpdateEntryFileVersion(entry)) {
            **self->ppreloadQueueTail = entry;
            *self->ppreloadQueueTail = &entry->pReloadRight;
            entry->pReloadRight = 0;
            entry->uiBusy = 1;
        } else {
            BSSystemFileStreamer::Streamer* s = self->__this;
            BSSystemFileStreamer::Entry* head = s->pOldestHot;
            s->HotEntryCount++;
            if (head) {
                entry->pRight = head;
                entry->pLeft = s->pOldestHot->pLeft;
                s->pOldestHot->pLeft->pRight = entry;
                s->pOldestHot->pLeft = entry;
                if (!entry->uiTotalBytes) {
                    s->pOldestHot = entry;
                }
            } else {
                entry->pRight = entry;
                entry->pLeft = entry;
                s->pOldestHot = entry;
            }
            entry->IsHot = 1;
            self->__this->ServiceRequestsFromCache(entry);
        }
        entry = PopRequest(self->__this->pCompletedPhysicalQueue);
    }
}
}   // namespace ns_BSSystemFileStreamer_lambda_1892d44c_operator_call

// @f4 0x141b48a80  bscore/bstintrusiverbtree.h:45
// Node in the linked hierarchy walked by this routine. Field offsets are taken
// from the accesses performed here; the untouched bytes are named stand-ins.
struct FunNode {
    int unk00, unk04, unk08, unk0C;
    int unk10, unk14, unk18, unk1C;
    FunNode* TRFile_pLeft;        // 0x20
    FunNode* TRFile_pRight;    // 0x28
    int unk30, unk34;
    FunNode* TRFile_ParentAndBlack;    // 0x38, low bit is a tag
};

// Returns the deepest child below this node's first child, or, when there is
// no first child, the node in the tagged sibling chain whose back-pointer
// matches the node ahead of it.
FunNode* BSTIntrusiveRBTree_Iterate_FileKey(FunNode* a) {
    FunNode* result = 0;
    if (a) {
        if (a->TRFile_pRight) {
            FunNode* p = a->TRFile_pRight;
            FunNode* n = p->TRFile_pLeft;
            if (n) {
                FunNode* prev;
                do {
                    prev = n;
                    n = n->TRFile_pLeft;
                } while (n);
                return prev;
            }
            return p;
        }

        FunNode* n = reinterpret_cast<FunNode*>(reinterpret_cast<uintptr_t>(a->TRFile_ParentAndBlack) & ~static_cast<uintptr_t>(1));
        if (n) {
            FunNode* cur = a;
            do {
                if (result) break;
                if (n->TRFile_pLeft == cur) {
                    result = n;
                } else {
                    cur = n;
                    n = reinterpret_cast<FunNode*>(reinterpret_cast<uintptr_t>(n->TRFile_ParentAndBlack) & ~static_cast<uintptr_t>(1));
                }
            } while (n);
        }
    }
    return result;
}

// @f4 0x141b48af0  bscore/bstintrusiverbtree.h:45
// Tree node layout as used by this function: left child, right child, an unused slot, and the parent
// pointer with the color flag packed into its low bit.
struct BSTreeNode {
    BSTreeNode* left;
    BSTreeNode* right;
    uintptr_t reserved10;
    uintptr_t TRPrio_ParentAndBlack;
};

BSTreeNode* BSTIntrusiveRBTree_Iterate_PrioAccess(BSTreeNode* node) {
    BSTreeNode* found = nullptr;
    if (node) {
        BSTreeNode* sub = node->right;
        if (sub) {
            BSTreeNode* cur = sub->left;
            if (cur) {
                BSTreeNode* prev;
                do {
                    prev = cur;
                    cur = cur->left;
                } while (cur);
                return prev;
            }
            return sub;
        }
        BSTreeNode* child = node;
        BSTreeNode* parent = reinterpret_cast<BSTreeNode*>(node->TRPrio_ParentAndBlack & ~static_cast<uintptr_t>(1));
        while (parent && !found) {
            if (parent->left == child) {
                found = parent;
            } else {
                child = parent;
                parent = reinterpret_cast<BSTreeNode*>(parent->TRPrio_ParentAndBlack & ~static_cast<uintptr_t>(1));
            }
        }
    }
    return found;
}

// @f4 0x141b48b60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_uint {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* field_18;
    Slot* pTable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_uint(BSTScatterTableBase* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* pentry = container->pTable;
    if (pentry) {
        for (uint32_t uisize = container->uiSize; uisize-- != 0;) {
            if (pentry->field_10) {
                aFunctor(pentry, &pentry->field_08);
                pentry->field_10 = 0;
                BSFixedString_dtor(pentry);
            }
            ++pentry;
        }
        if (abFreeMemory) {
            void* memory = container->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->uiSize = 0;
            container->pTable = 0;
        }
    } else {
        container->uiSize = 0;
    }
    container->uiFree = container->uiSize;
    container->uiLastFree = container->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_uint

// @f4 0x141b48c20  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer {
struct BSSystemFileStreamer_ControlRequest {
    BSSystemFileStreamer_ControlRequest** TRPrio_pLeft;
    uint64_t TRPrio_pRight;
    uint64_t TRPrio_ppRoot;
    uint64_t TRPrio_ParentAndBlack;
    BSSystemFileStreamer_ControlRequest* TRFile_pLeft;
    BSSystemFileStreamer_ControlRequest* TRFile_pRight;
    uint64_t TRFile_ppRoot;
    uintptr_t TRFile_ParentAndBlack;

    BSSystemFileStreamer_ControlRequest* GetParent() const {
        return reinterpret_cast<BSSystemFileStreamer_ControlRequest*>(TRFile_ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSSystemFileStreamer_ControlRequest* p) {
        TRFile_ParentAndBlack &= static_cast<uintptr_t>(1);
        TRFile_ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (TRFile_ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~TRFile_ParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            TRFile_ParentAndBlack |= 1;
        } else {
            TRFile_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = TRFile_ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        TRFile_ParentAndBlack = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_ControlRequestTree_FileKey_FileAccess_RightLeft(BSSystemFileStreamer_ControlRequest*& root, BSSystemFileStreamer_ControlRequest* node);
extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_ControlRequestTree_FileKey_FileAccess_LeftRight(BSSystemFileStreamer_ControlRequest*& root, BSSystemFileStreamer_ControlRequest* node);

static inline void RotateInline(BSSystemFileStreamer_ControlRequest*& root, BSSystemFileStreamer_ControlRequest* node) {
    BSSystemFileStreamer_ControlRequest* y = node->TRFile_pRight;
    BSSystemFileStreamer_ControlRequest* p = node->GetParent();
    BSSystemFileStreamer_ControlRequest* yl = y->TRFile_pLeft;
    y->TRFile_pLeft = node;
    node->SetParent(y);
    node->TRFile_pRight = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->TRFile_pLeft == node) {
        p->TRFile_pLeft = y;
    } else {
        p->TRFile_pRight = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(BSSystemFileStreamer_ControlRequest*& arpTreeRoot, BSSystemFileStreamer_ControlRequest*& arpChild, BSSystemFileStreamer_ControlRequest*& arpParent) {
    BSSystemFileStreamer_ControlRequest* ptemp = arpParent->TRFile_pRight;
    if (ptemp->IsRed()) {
        ptemp->TRFile_ParentAndBlack |= 1;
        arpParent->TRFile_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        ptemp = arpParent->TRFile_pRight;
    }
    BSSystemFileStreamer_ControlRequest* ptempChild0 = ptemp->TRFile_pLeft;
    BSSystemFileStreamer_ControlRequest* wr = ptemp->TRFile_pRight;
    bool done = false;
    if ((ptempChild0 == 0 || ptempChild0->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        ptemp->TRFile_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            ptempChild0->TRFile_ParentAndBlack |= 1;
            ptemp->TRFile_ParentAndBlack &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_ControlRequestTree_FileKey_FileAccess_RightLeft(arpTreeRoot, ptemp);
            ptemp = arpParent->TRFile_pRight;
        }
        ptemp->SetBlackMasked(arpParent->IsBlack());
        arpParent->TRFile_ParentAndBlack |= 1;
        if (ptemp->TRFile_pRight != 0) {
            ptemp->TRFile_pRight->TRFile_ParentAndBlack |= 1;
        }
        BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_ControlRequestTree_FileKey_FileAccess_LeftRight(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer

// @f4 0x141b48d60  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer {
struct BSSystemFileStreamer_ControlRequest {
    BSSystemFileStreamer_ControlRequest* TRPrio_pLeft;
    BSSystemFileStreamer_ControlRequest* TRPrio_pRight;
    uint64_t TRPrio_ppRoot;
    uintptr_t TRPrio_ParentAndBlack;

    BSSystemFileStreamer_ControlRequest* GetParent() const {
        return reinterpret_cast<BSSystemFileStreamer_ControlRequest*>(TRPrio_ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSSystemFileStreamer_ControlRequest* p) {
        TRPrio_ParentAndBlack &= static_cast<uintptr_t>(1);
        TRPrio_ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (TRPrio_ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~TRPrio_ParentAndBlack & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = TRPrio_ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        TRPrio_ParentAndBlack = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_uint64_ControlRequestTree_PrioAccess_RightLeft(BSSystemFileStreamer_ControlRequest*& root, BSSystemFileStreamer_ControlRequest* node);

static inline void RotateInline(BSSystemFileStreamer_ControlRequest*& root, BSSystemFileStreamer_ControlRequest* node) {
    BSSystemFileStreamer_ControlRequest* y = node->TRPrio_pRight;
    BSSystemFileStreamer_ControlRequest* p = node->GetParent();
    BSSystemFileStreamer_ControlRequest* yl = y->TRPrio_pLeft;
    y->TRPrio_pLeft = node;
    node->SetParent(y);
    node->TRPrio_pRight = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->TRPrio_pLeft == node) {
        p->TRPrio_pLeft = y;
    } else {
        p->TRPrio_pRight = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(BSSystemFileStreamer_ControlRequest*& arpTreeRoot, BSSystemFileStreamer_ControlRequest*& arpChild, BSSystemFileStreamer_ControlRequest*& arpParent) {
    BSSystemFileStreamer_ControlRequest* ptemp = arpParent->TRPrio_pRight;
    if (ptemp->IsRed()) {
        ptemp->TRPrio_ParentAndBlack |= 1;
        arpParent->TRPrio_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        ptemp = arpParent->TRPrio_pRight;
    }
    BSSystemFileStreamer_ControlRequest* ptempChild0 = ptemp->TRPrio_pLeft;
    BSSystemFileStreamer_ControlRequest* ptempChild1 = ptemp->TRPrio_pRight;
    bool done = false;
    if ((ptempChild0 == 0 || ptempChild0->IsBlack()) && (ptempChild1 == 0 || ptempChild1->IsBlack())) {
        ptemp->TRPrio_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (ptempChild1 == 0 || ptempChild1->IsBlack()) {
            ptempChild0->TRPrio_ParentAndBlack |= 1;
            ptemp->TRPrio_ParentAndBlack &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_uint64_ControlRequestTree_PrioAccess_RightLeft(arpTreeRoot, ptemp);
            ptemp = arpParent->TRPrio_pRight;
        }
        ptemp->SetBlackMasked(arpParent->IsBlack());
        arpParent->TRPrio_ParentAndBlack |= 1;
        if (ptemp->TRPrio_pRight != 0) {
            ptemp->TRPrio_pRight->TRPrio_ParentAndBlack |= 1;
        }
        RotateInline(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer

// @f4 0x141b48f10  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_2 {
struct BSSystemFileStreamer_ControlRequest {
    BSSystemFileStreamer_ControlRequest** TRPrio_pLeft;
    uint64_t TRPrio_pRight;
    uint64_t TRPrio_ppRoot;
    uint64_t TRPrio_ParentAndBlack;
    BSSystemFileStreamer_ControlRequest* TRFile_pLeft;
    BSSystemFileStreamer_ControlRequest* TRFile_pRight;
    uint64_t TRFile_ppRoot;
    uintptr_t TRFile_ParentAndBlack;

    BSSystemFileStreamer_ControlRequest* GetParent() const {
        return reinterpret_cast<BSSystemFileStreamer_ControlRequest*>(TRFile_ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSSystemFileStreamer_ControlRequest* p) {
        TRFile_ParentAndBlack &= static_cast<uintptr_t>(1);
        TRFile_ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (TRFile_ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~TRFile_ParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            TRFile_ParentAndBlack |= 1;
        } else {
            TRFile_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = TRFile_ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        TRFile_ParentAndBlack = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_ControlRequestTree_FileKey_FileAccess_LeftRight(BSSystemFileStreamer_ControlRequest*& root, BSSystemFileStreamer_ControlRequest* node);
extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_ControlRequestTree_FileKey_FileAccess_RightLeft(BSSystemFileStreamer_ControlRequest*& root, BSSystemFileStreamer_ControlRequest* node);

static inline void RotateInline(BSSystemFileStreamer_ControlRequest*& root, BSSystemFileStreamer_ControlRequest* node) {
    BSSystemFileStreamer_ControlRequest* y = node->TRFile_pLeft;
    BSSystemFileStreamer_ControlRequest* p = node->GetParent();
    BSSystemFileStreamer_ControlRequest* yl = y->TRFile_pRight;
    y->TRFile_pRight = node;
    node->SetParent(y);
    node->TRFile_pLeft = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->TRFile_pRight == node) {
        p->TRFile_pRight = y;
    } else {
        p->TRFile_pLeft = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight(BSSystemFileStreamer_ControlRequest*& arpTreeRoot, BSSystemFileStreamer_ControlRequest*& arpChild, BSSystemFileStreamer_ControlRequest*& arpParent) {
    BSSystemFileStreamer_ControlRequest* ptemp = arpParent->TRFile_pLeft;
    if (ptemp->IsRed()) {
        ptemp->TRFile_ParentAndBlack |= 1;
        arpParent->TRFile_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        ptemp = arpParent->TRFile_pLeft;
    }
    BSSystemFileStreamer_ControlRequest* ptempChild0 = ptemp->TRFile_pRight;
    BSSystemFileStreamer_ControlRequest* wr = ptemp->TRFile_pLeft;
    bool done = false;
    if ((ptempChild0 == 0 || ptempChild0->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        ptemp->TRFile_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            ptempChild0->TRFile_ParentAndBlack |= 1;
            ptemp->TRFile_ParentAndBlack &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_ControlRequestTree_FileKey_FileAccess_LeftRight(arpTreeRoot, ptemp);
            ptemp = arpParent->TRFile_pLeft;
        }
        ptemp->SetBlackMasked(arpParent->IsBlack());
        arpParent->TRFile_ParentAndBlack |= 1;
        if (ptemp->TRFile_pLeft != 0) {
            ptemp->TRFile_pLeft->TRFile_ParentAndBlack |= 1;
        }
        BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_ControlRequestTree_FileKey_FileAccess_RightLeft(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_2

// @f4 0x141b49050  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer_2 {
struct BSSystemFileStreamer_ControlRequest {
    BSSystemFileStreamer_ControlRequest* TRPrio_pLeft;
    BSSystemFileStreamer_ControlRequest* TRPrio_pRight;
    uint64_t TRPrio_ppRoot;
    uintptr_t TRPrio_ParentAndBlack;

    BSSystemFileStreamer_ControlRequest* GetParent() const {
        return reinterpret_cast<BSSystemFileStreamer_ControlRequest*>(TRPrio_ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSSystemFileStreamer_ControlRequest* p) {
        TRPrio_ParentAndBlack &= static_cast<uintptr_t>(1);
        TRPrio_ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (TRPrio_ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~TRPrio_ParentAndBlack & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = TRPrio_ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        TRPrio_ParentAndBlack = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_uint64_ControlRequestTree_PrioAccess_LeftRight(BSSystemFileStreamer_ControlRequest*& root, BSSystemFileStreamer_ControlRequest* node);

static inline void RotateInline(BSSystemFileStreamer_ControlRequest*& root, BSSystemFileStreamer_ControlRequest* node) {
    BSSystemFileStreamer_ControlRequest* y = node->TRPrio_pLeft;
    BSSystemFileStreamer_ControlRequest* p = node->GetParent();
    BSSystemFileStreamer_ControlRequest* yl = y->TRPrio_pRight;
    y->TRPrio_pRight = node;
    node->SetParent(y);
    node->TRPrio_pLeft = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->TRPrio_pRight == node) {
        p->TRPrio_pRight = y;
    } else {
        p->TRPrio_pLeft = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight(BSSystemFileStreamer_ControlRequest*& arpTreeRoot, BSSystemFileStreamer_ControlRequest*& arpChild, BSSystemFileStreamer_ControlRequest*& arpParent) {
    BSSystemFileStreamer_ControlRequest* ptemp = arpParent->TRPrio_pLeft;
    if (ptemp->IsRed()) {
        ptemp->TRPrio_ParentAndBlack |= 1;
        arpParent->TRPrio_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        ptemp = arpParent->TRPrio_pLeft;
    }
    BSSystemFileStreamer_ControlRequest* ptempChild0 = ptemp->TRPrio_pRight;
    BSSystemFileStreamer_ControlRequest* ptempChild1 = ptemp->TRPrio_pLeft;
    bool done = false;
    if ((ptempChild0 == 0 || ptempChild0->IsBlack()) && (ptempChild1 == 0 || ptempChild1->IsBlack())) {
        ptemp->TRPrio_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (ptempChild1 == 0 || ptempChild1->IsBlack()) {
            ptempChild0->TRPrio_ParentAndBlack |= 1;
            ptemp->TRPrio_ParentAndBlack &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_uint64_ControlRequestTree_PrioAccess_LeftRight(arpTreeRoot, ptemp);
            ptemp = arpParent->TRPrio_pLeft;
        }
        ptemp->SetBlackMasked(arpParent->IsBlack());
        arpParent->TRPrio_ParentAndBlack |= 1;
        if (ptemp->TRPrio_pLeft != 0) {
            ptemp->TRPrio_pLeft->TRPrio_ParentAndBlack |= 1;
        }
        RotateInline(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer_2

// @f4 0x141b49200  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer {
struct ControlRequest {
    void* TRPrio_pLeft;            // 0x00
    void* TRPrio_pRight;            // 0x08
    void* TRPrio_ppRoot;            // 0x10
    void* TRPrio_ParentAndBlack;            // 0x18
    ControlRequest* TRFile_pLeft;         // 0x20
    ControlRequest* TRFile_pRight;         // 0x28
    void* TRFile_ppRoot;            // 0x30
    union {
        unsigned __int64 m_parentColor;  // 0x38, parent pointer | colour
        ControlRequest* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    ControlRequest* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer(RbTree* arpTreeRoot, ControlRequest** apNode, ControlRequest** apParent, ControlRequest* apGrandparent) {
    ControlRequest* puncle = apGrandparent->TRFile_pRight;
    if (puncle != 0 && (unsigned char)(puncle->m_colorByte ^ 1) & 1) {
        (*apParent)->m_parentColor |= 1;
        puncle->m_parentColor |= 1;
        ControlRequest* grand = (ControlRequest*)(apGrandparent->m_parentColor & ~(unsigned __int64)1);
        *apParent = grand;
        if (grand == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->m_parentColor &= ~(unsigned __int64)1;
        return (*apParent)->m_color;
    }

    ControlRequest* n = *apParent;
    if (*apNode == n->TRFile_pRight) {
        ControlRequest* y = n->TRFile_pRight;
        ControlRequest* middle = y->TRFile_pLeft;
        unsigned __int64 parent = n->m_parentColor;
        y->TRFile_pLeft = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->TRFile_pRight = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            arpTreeRoot->m_root = y;
        else if (((ControlRequest*)parent)->TRFile_pLeft == n)
            ((ControlRequest*)parent)->TRFile_pLeft = y;
        else
            ((ControlRequest*)parent)->TRFile_pRight = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        ControlRequest* oldA = *apNode;
        ControlRequest* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    ControlRequest* top = *apParent;
    top->m_parentColor |= 1;
    apGrandparent->m_parentColor &= ~(unsigned __int64)1;
    ControlRequest* l = apGrandparent->TRFile_pLeft;
    ControlRequest* lr = l->TRFile_pRight;
    unsigned __int64 parent2 = apGrandparent->m_parentColor;
    l->TRFile_pRight = apGrandparent;
    apGrandparent->m_parentColor &= 1;
    apGrandparent->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->TRFile_pLeft = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)apGrandparent;
    }
    if (parent2 == 0)
        arpTreeRoot->m_root = l;
    else if (((ControlRequest*)parent2)->TRFile_pRight == apGrandparent)
        ((ControlRequest*)parent2)->TRFile_pRight = l;
    else
        ((ControlRequest*)parent2)->TRFile_pLeft = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(ControlRequest*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer

// @f4 0x141b49340  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer {
struct ControlRequest
{
    ControlRequest* TRPrio_pLeft;
    ControlRequest* TRPrio_pRight;
    uint64_t TRPrio_ppRoot;
    uintptr_t TRPrio_ParentAndBlack;
};

static inline bool invertedBit(ControlRequest* node)
{
    uint8_t bits = (uint8_t)node->TRPrio_ParentAndBlack;
    uint8_t inverted = (uint8_t)~bits;
    return (inverted & 1) != 0;
}

static inline ControlRequest* parentOf(ControlRequest* node)
{
    return (ControlRequest*)(node->TRPrio_ParentAndBlack & ~(uintptr_t)1);
}

static inline void setParent(ControlRequest* node, ControlRequest* parent)
{
    node->TRPrio_ParentAndBlack = (node->TRPrio_ParentAndBlack & 1) | (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141b49340
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer(ControlRequest** arpTreeRoot, ControlRequest** apNode, ControlRequest** apParent, ControlRequest* apGrandparent)
{
    ControlRequest* puncle = apGrandparent->TRPrio_pRight;
    if (puncle != 0 && invertedBit(puncle))
    {
        ControlRequest* first = *apParent;
        first->TRPrio_ParentAndBlack |= 1;
        puncle->TRPrio_ParentAndBlack |= 1;
        ControlRequest* p = parentOf(apGrandparent);
        *apParent = p;
        if (p == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->TRPrio_ParentAndBlack &= ~(uintptr_t)1;
        return (*apParent)->TRPrio_ParentAndBlack & 1;
    }

    ControlRequest* cur = *apParent;
    ControlRequest* next = cur->TRPrio_pRight;
    if (*apNode == next)
    {
        ControlRequest* carry = next->TRPrio_pLeft;
        uintptr_t bits = cur->TRPrio_ParentAndBlack;
        next->TRPrio_pLeft = cur;
        setParent(cur, next);
        ControlRequest* p = (ControlRequest*)(bits & ~(uintptr_t)1);
        cur->TRPrio_pRight = carry;
        if (carry != 0)
            setParent(carry, cur);
        if (p == 0)
            *arpTreeRoot = next;
        else if (p->TRPrio_pLeft == cur)
            p->TRPrio_pLeft = next;
        else
            p->TRPrio_pRight = next;
        setParent(next, p);
        ControlRequest* oldA = *apNode;
        ControlRequest* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    ControlRequest* last = *apParent;
    last->TRPrio_ParentAndBlack |= 1;
    uintptr_t pv = apGrandparent->TRPrio_ParentAndBlack & ~(uintptr_t)1;
    (&apGrandparent->TRPrio_ParentAndBlack)[0] = pv;
    ControlRequest* left = (&apGrandparent->TRPrio_pLeft)[0];
    ControlRequest* p = (ControlRequest*)(pv & ~(uintptr_t)1);
    ControlRequest* pAgain = (ControlRequest*)((&apGrandparent->TRPrio_ParentAndBlack)[0] & ~(uintptr_t)1);
    ControlRequest* inner = left->TRPrio_pRight;
    left->TRPrio_pRight = apGrandparent;
    setParent(apGrandparent, left);
    apGrandparent->TRPrio_pLeft = inner;
    if (inner != 0)
        setParent(inner, apGrandparent);
    if (p == 0)
    {
        *arpTreeRoot = left;
        setParent(left, pAgain);
        return true;
    }
    if (p->TRPrio_pRight == apGrandparent)
    {
        p->TRPrio_pRight = left;
        setParent(left, p);
        return true;
    }
    p->TRPrio_pLeft = left;
    setParent(left, p);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer

// @f4 0x141b49480  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_2 {
struct ControlRequest {
    void* TRPrio_pLeft;            // 0x00
    void* TRPrio_pRight;            // 0x08
    void* TRPrio_ppRoot;            // 0x10
    void* TRPrio_ParentAndBlack;            // 0x18
    ControlRequest* TRFile_pLeft;         // 0x20
    ControlRequest* TRFile_pRight;         // 0x28
    void* TRFile_ppRoot;            // 0x30
    union {
        unsigned __int64 m_parentColor;  // 0x38, parent pointer | colour
        ControlRequest* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    ControlRequest* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_2(RbTree* arpTreeRoot, ControlRequest** apNode, ControlRequest** apParent, ControlRequest* apGrandparent) {
    ControlRequest* puncle = apGrandparent->TRFile_pLeft;
    if (puncle != 0 && (unsigned char)(puncle->m_colorByte ^ 1) & 1) {
        (*apParent)->m_parentColor |= 1;
        puncle->m_parentColor |= 1;
        ControlRequest* grand = (ControlRequest*)(apGrandparent->m_parentColor & ~(unsigned __int64)1);
        *apParent = grand;
        if (grand == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->m_parentColor &= ~(unsigned __int64)1;
        return (*apParent)->m_color;
    }

    ControlRequest* n = *apParent;
    if (*apNode == n->TRFile_pLeft) {
        ControlRequest* y = n->TRFile_pLeft;
        ControlRequest* middle = y->TRFile_pRight;
        unsigned __int64 parent = n->m_parentColor;
        y->TRFile_pRight = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->TRFile_pLeft = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            arpTreeRoot->m_root = y;
        else if (((ControlRequest*)parent)->TRFile_pRight == n)
            ((ControlRequest*)parent)->TRFile_pRight = y;
        else
            ((ControlRequest*)parent)->TRFile_pLeft = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        ControlRequest* oldA = *apNode;
        ControlRequest* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    ControlRequest* top = *apParent;
    top->m_parentColor |= 1;
    apGrandparent->m_parentColor &= ~(unsigned __int64)1;
    ControlRequest* l = apGrandparent->TRFile_pRight;
    ControlRequest* lr = l->TRFile_pLeft;
    unsigned __int64 parent2 = apGrandparent->m_parentColor;
    l->TRFile_pLeft = apGrandparent;
    apGrandparent->m_parentColor &= 1;
    apGrandparent->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->TRFile_pRight = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)apGrandparent;
    }
    if (parent2 == 0)
        arpTreeRoot->m_root = l;
    else if (((ControlRequest*)parent2)->TRFile_pLeft == apGrandparent)
        ((ControlRequest*)parent2)->TRFile_pLeft = l;
    else
        ((ControlRequest*)parent2)->TRFile_pRight = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(ControlRequest*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_2

// @f4 0x141b495c0  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer_2 {
struct ControlRequest
{
    ControlRequest* TRPrio_pLeft;
    ControlRequest* TRPrio_pRight;
    uint64_t TRPrio_ppRoot;
    union
    {
        uintptr_t parent;
        uint8_t flag;
    };
};

static inline void SetParent(ControlRequest* node, ControlRequest* parent)
{
    node->parent &= 1;
    node->parent |= (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141b495c0
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer_2(ControlRequest** arpTreeRoot, ControlRequest** apNode, ControlRequest** apParent, ControlRequest* apGrandparent)
{
    ControlRequest* puncle = apGrandparent->TRPrio_pLeft;
    if (puncle != 0 && ((uint8_t)~puncle->flag & 1))
    {
        (*apParent)->parent |= 1;
        puncle->parent |= 1;
        uintptr_t parentBits = apGrandparent->parent & ~(uintptr_t)1;
        *apParent = (ControlRequest*)parentBits;
        if (parentBits == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->parent &= ~(uintptr_t)1;
        return (*apParent)->parent & 1;
    }

    ControlRequest* currentRoot = *apParent;
    ControlRequest* rootLeft = currentRoot->TRPrio_pLeft;
    if (*apNode == rootLeft)
    {
        ControlRequest* pivot = rootLeft;
        ControlRequest* pivotNext = pivot->TRPrio_pRight;
        uintptr_t oldParent = currentRoot->parent;
        pivot->TRPrio_pRight = currentRoot;
        SetParent(currentRoot, pivot);
        oldParent &= ~(uintptr_t)1;
        currentRoot->TRPrio_pLeft = pivotNext;
        if (pivotNext != 0)
            SetParent(pivotNext, currentRoot);
        if (oldParent == 0)
            *arpTreeRoot = pivot;
        else if (((ControlRequest*)oldParent)->TRPrio_pRight == currentRoot)
            ((ControlRequest*)oldParent)->TRPrio_pRight = pivot;
        else
            ((ControlRequest*)oldParent)->TRPrio_pLeft = pivot;
        SetParent(pivot, (ControlRequest*)oldParent);

        ControlRequest* savedSecond = *apNode;
        ControlRequest* savedRoot = *apParent;
        *apParent = savedSecond;
        *apNode = savedRoot;
    }

    (*apParent)->parent |= 1;
    uintptr_t pv = apGrandparent->parent & ~(uintptr_t)1;
    (&apGrandparent->parent)[0] = pv;
    ControlRequest* child = (&apGrandparent->TRPrio_pRight)[0];
    uintptr_t parentBits = pv & ~(uintptr_t)1;
    ControlRequest* parentAgain = (ControlRequest*)((&apGrandparent->parent)[0] & ~(uintptr_t)1);
    ControlRequest* childLeft = child->TRPrio_pLeft;
    child->TRPrio_pLeft = apGrandparent;
    SetParent(apGrandparent, child);
    apGrandparent->TRPrio_pRight = childLeft;
    if (childLeft != 0)
        SetParent(childLeft, apGrandparent);

    if (parentBits == 0)
    {
        *arpTreeRoot = child;
        SetParent(child, parentAgain);
        return true;
    }
    if (((ControlRequest*)parentBits)->TRPrio_pLeft == apGrandparent)
    {
        ((ControlRequest*)parentBits)->TRPrio_pLeft = child;
        SetParent(child, (ControlRequest*)parentBits);
        return true;
    }
    ((ControlRequest*)parentBits)->TRPrio_pRight = child;
    SetParent(child, (ControlRequest*)parentBits);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer_2

// @f4 0x141b49700  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeLeftWithParentTagAt38(uintptr_t* root, layout::BSSystemFileStreamer_ControlRequest* node) {
    layout::BSSystemFileStreamer_ControlRequest* pnewRotationRoot = node->TRFile.pRight;
    const uintptr_t oldParentAndColor = node->TRFile.ParentAndBlack;
    layout::BSSystemFileStreamer_ControlRequest* moved = pnewRotationRoot->TRFile.pLeft;
    pnewRotationRoot->TRFile.pLeft = node;
    node->TRFile.ParentAndBlack = (node->TRFile.ParentAndBlack & 1) | reinterpret_cast<uintptr_t>(pnewRotationRoot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node->TRFile.pRight = moved;
    if (moved) {
        layout::BSSystemFileStreamer_ControlRequest* child = moved;
        child->TRFile.ParentAndBlack = (child->TRFile.ParentAndBlack & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    layout::BSSystemFileStreamer_ControlRequest* replacement = pnewRotationRoot;
    layout::BSSystemFileStreamer_ControlRequest* original = node;
    if (!parent) {
        *root = reinterpret_cast<uintptr_t>(replacement);
    } else if (parent[4] == reinterpret_cast<uintptr_t>(original)) {
        parent[4] = reinterpret_cast<uintptr_t>(replacement);
    } else {
        parent[5] = reinterpret_cast<uintptr_t>(replacement);
    }
    pnewRotationRoot->TRFile.ParentAndBlack = (pnewRotationRoot->TRFile.ParentAndBlack & 1) | oldParent;
}

// @f4 0x141b49770  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_uint64_ControlRequestTree_PrioAccess_LeftRight {
struct ControlRequest
{
    ControlRequest* TRPrio_pLeft;
    ControlRequest* TRPrio_pRight;
    void* TRPrio_ppRoot;
    uintptr_t TRPrio_ParentAndBlack;

    ControlRequest* Parent() const
    {
        return reinterpret_cast<ControlRequest*>(TRPrio_ParentAndBlack & ~uintptr_t(1));
    }

    void SetParent(ControlRequest* parent)
    {
        TRPrio_ParentAndBlack &= 1;
        TRPrio_ParentAndBlack |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    ControlRequest* root;
};

void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_uint64_ControlRequestTree_PrioAccess_LeftRight(Tree* arpTreeRoot, ControlRequest* apNode)
{
    ControlRequest* pnewRotationRoot = apNode->TRPrio_pRight;
    ControlRequest* parent = apNode->Parent();
    ControlRequest* inner = pnewRotationRoot->TRPrio_pLeft;
    pnewRotationRoot->TRPrio_pLeft = apNode;
    apNode->SetParent(pnewRotationRoot);
    apNode->TRPrio_pRight = inner;
    if (inner)
        inner->SetParent(apNode);
    if (!parent)
        arpTreeRoot->root = pnewRotationRoot;
    else if (parent->TRPrio_pLeft == apNode)
        parent->TRPrio_pLeft = pnewRotationRoot;
    else
        parent->TRPrio_pRight = pnewRotationRoot;
    pnewRotationRoot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_ControlRequest_uint64_ControlRequestTree_PrioAccess_LeftRight

// @f4 0x141b497d0  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt38(uintptr_t* root, layout::BSSystemFileStreamer_ControlRequest* node) {
    layout::BSSystemFileStreamer_ControlRequest* pnewRotationRoot = node->TRFile.pLeft;
    const uintptr_t oldParentAndColor = node->TRFile.ParentAndBlack;
    layout::BSSystemFileStreamer_ControlRequest* moved = pnewRotationRoot->TRFile.pRight;
    pnewRotationRoot->TRFile.pRight = node;
    node->TRFile.ParentAndBlack = (node->TRFile.ParentAndBlack & 1) | reinterpret_cast<uintptr_t>(pnewRotationRoot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node->TRFile.pLeft = moved;
    if (moved) {
        layout::BSSystemFileStreamer_ControlRequest* child = moved;
        child->TRFile.ParentAndBlack = (child->TRFile.ParentAndBlack & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    layout::BSSystemFileStreamer_ControlRequest* replacement = pnewRotationRoot;
    layout::BSSystemFileStreamer_ControlRequest* original = node;
    if (!parent) {
        *root = reinterpret_cast<uintptr_t>(replacement);
    } else if (parent[5] == reinterpret_cast<uintptr_t>(original)) {
        parent[5] = reinterpret_cast<uintptr_t>(replacement);
    } else {
        parent[4] = reinterpret_cast<uintptr_t>(replacement);
    }
    pnewRotationRoot->TRFile.ParentAndBlack = (pnewRotationRoot->TRFile.ParentAndBlack & 1) | oldParent;
}

// @f4 0x141b49840  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt18(uintptr_t* root, layout::BSSystemFileStreamer_ControlRequest* node) {
    layout::BSSystemFileStreamer_ControlRequest* pnewRotationRoot = node->TRPrio.pLeft;
    const uintptr_t oldParentAndColor = node->TRPrio.ParentAndBlack;
    layout::BSSystemFileStreamer_ControlRequest* moved = pnewRotationRoot->TRPrio.pRight;
    pnewRotationRoot->TRPrio.pRight = node;
    node->TRPrio.ParentAndBlack = (node->TRPrio.ParentAndBlack & 1) | reinterpret_cast<uintptr_t>(pnewRotationRoot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node->TRPrio.pLeft = moved;
    if (moved) {
        layout::BSSystemFileStreamer_ControlRequest* child = moved;
        child->TRPrio.ParentAndBlack = (child->TRPrio.ParentAndBlack & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    layout::BSSystemFileStreamer_ControlRequest* replacement = pnewRotationRoot;
    layout::BSSystemFileStreamer_ControlRequest* original = node;
    if (!parent) {
        *root = reinterpret_cast<uintptr_t>(replacement);
    } else if (parent[1] == reinterpret_cast<uintptr_t>(original)) {
        parent[1] = reinterpret_cast<uintptr_t>(replacement);
    } else {
        parent[0] = reinterpret_cast<uintptr_t>(replacement);
    }
    pnewRotationRoot->TRPrio.ParentAndBlack = (pnewRotationRoot->TRPrio.ParentAndBlack & 1) | oldParent;
}

// @f4 0x141b498a0  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSSystemFileStreamer {
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

struct BSTScatterTableEntry_BSFixedString_unsigned_int;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_uint(BSTScatterTableEntry_BSFixedString_unsigned_int* dst, BSTScatterTableEntry_BSFixedString_unsigned_int* next, const BSFixedString* key, const uint32_t* value);

struct BSTScatterTableEntry_BSFixedString_unsigned_int {
    BSFixedString Key;
    uint32_t Value;
    BSTScatterTableEntry_BSFixedString_unsigned_int* pNext;
    __forceinline BSTScatterTableEntry_BSFixedString_unsigned_int(BSTScatterTableEntry_BSFixedString_unsigned_int* nextEntry, const BSFixedString& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_2(&Key, &newKey);
        Value = newValue;
        pNext = nextEntry;
    }
};

struct ScatterTable;
extern BSTScatterTableEntry_BSFixedString_unsigned_int* BSTScatterTableKernel_GetNewEntry_BSFixedString_uint(ScatterTable* table, BSTScatterTableEntry_BSFixedString_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_BSFixedString_unsigned_int* sentinel;
    int SetAtIfNotPresent(BSTScatterTableEntry_BSFixedString_unsigned_int* entries, uint32_t hash, const BSFixedString* key, const uint32_t* value, uint32_t* prevVal);
};

// src: PC_PDB_2019 0x141b498a0
int ScatterTable::SetAtIfNotPresent(BSTScatterTableEntry_BSFixedString_unsigned_int* entries, uint32_t auiHashValue, const BSFixedString* aKey, const uint32_t* aValue, uint32_t* arPreviousValueHandler) {
    int result = 0;
    if (entries) {
        BSTScatterTableEntry_BSFixedString_unsigned_int* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->pNext) {
            new (entry) BSTScatterTableEntry_BSFixedString_unsigned_int(sentinel, *aKey, *aValue);
            --freeCount;
            result = 1;
        } else {
            BSTScatterTableEntry_BSFixedString_unsigned_int* cur = entry;
            do {
                if (cur->Key.pData == aKey->pData) {
                    *arPreviousValueHandler = cur->Value;
                    result = -1;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry_BSFixedString_unsigned_int* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_uint(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->Key.pData, 0);
                    BSTScatterTableEntry_BSFixedString_unsigned_int* pcoll = &entries[existingHash & (capacity - 1)];
                    if (entry == pcoll) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_uint(freeEntry, entry->pNext, aKey, aValue);
                        entry->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != entry) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_BSFixedString_unsigned_int), entry, sizeof(BSTScatterTableEntry_BSFixedString_unsigned_int));
                        pcoll->pNext = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_uint(entry, sentinel, aKey, aValue);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSSystemFileStreamer

// @f4 0x141b49a10  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_uint {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct BSTScatterTableBase
{
    uint32_t unk00;     // 00
    uint32_t uiSize;  // 04
    uint64_t unk08;     // 08
    void* pTerminator;     // 10
    uint64_t unk18;     // 18
    void* pTable;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_BSSystemFileStreamer(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_BSFixedString_uint();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_uint(void** a_key, void* a_value, void* a_extra);
};

bool BSTScatterTableBase::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_uint(void** aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = CalculateHash(*aKey);
    int iresult = BSTScatterTableKernel_SetAtIfNotPresent_BSSystemFileStreamer(pTable, hash, aKey, aValue, arPreviousValue);
    while (iresult == 0) {
        BSTScatterTableBase_Rehash_BSFixedString_uint();
        iresult = BSTScatterTableKernel_SetAtIfNotPresent_BSSystemFileStreamer(pTable, hash, aKey, aValue, arPreviousValue);
    }
    return iresult == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_uint

// @f4 0x141b49b60  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_ctor {
struct BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int { char pad00[0x8]; unsigned int Value; };   // the members used here

extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int* fields, const uintptr_t* aKey, const uint32_t* aValue) {
    BSFixedString_ctor_2(fields, aKey);
    fields->Value = *aValue;
    return reinterpret_cast<uint8_t*>(fields);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_ctor

// @f4 0x141b49b90  bscore/BSTScatterTable.h:70
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner(uint8_t* fields, const void* apNext, const uintptr_t* aKey, const uint32_t* aValue) {
    BSFixedString_ctor_2(fields, aKey);
    *reinterpret_cast<uint32_t*>(fields + 8) = *aValue;
    *reinterpret_cast<const void**>(fields + 16) = apNext;
    return fields;
}

// @f4 0x141b49c10
void BSTLocklessQueue_ObjQueueBase_ctor_ControlRequest(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSSystemFileStreamer(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_ControlRequest(apThis);
	return apThis;
}

// @f4 0x141b49c30  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_ControlRequest {
class BSEventFlag;
class BSSystemFile;
namespace BSSystemFileStreamer {
struct ControlRequestTreeNode {
    void* pLeft;
    void* pRight;
    void** ppRoot;
    uint64_t uiParentAndBlack;
};
struct ControlRequest {
    ControlRequestTreeNode TRPrio;
    ControlRequestTreeNode TRFile;
    BSEventFlag* pEventFlag;
    uint64_t uiSize;
    uint64_t uiOffset;
    ControlRequest* pLeft;
    ControlRequest* pRight;
    const BSSystemFile* pFile;
    volatile uint32_t* puiSignal;
    uint64_t* puiRead;
    void* pDest;
    uint32_t uiID;
    uint32_t uiPriority;
    uint32_t ArrivalID;
    bool bCache;
    bool bFileTreeNode;
};
}  // namespace BSSystemFileStreamer
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141b49c30
template <>
ObjQueueBase<
    PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>,
    BSSystemFileStreamer::ControlRequest,
    8192,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 8192; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_ControlRequest

// @f4 0x141b49de0  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_PtrSingleProdCons {
class BSSystemFile;
namespace BSSystemFileStreamer {
struct Entry;
struct ControlRequest;
struct PhysicalRequest {
    uint64_t uiOffset;
    const BSSystemFile* pFile;
    Entry* pEntry;
    ControlRequest* pReq;
    uint32_t uiID;
};
}  // namespace BSSystemFileStreamer
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141b49de0
template <>
ObjQueueBase<
    PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>,
    BSSystemFileStreamer::PhysicalRequest,
    4,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 4; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_PtrSingleProdCons

// @f4 0x141b49fc0
void BSTLocklessQueue_ObjQueueBase_ctor_PtrSingleProdCons(void* apThis);

void* BSTLocklessQueue_ObjSingleProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_PtrSingleProdCons(apThis);
	return apThis;
}

// @f4 0x141b49fe0  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char QueueA[0x20000];
    uint32_t count20000;
    char unknown20004[0x7c];
    uint32_t uiQueueFetched;
    char unknown20084[0x7c];
    uint32_t uiQueueEnd;
    char unknown20104[0x7c];
    uint32_t uiQueueAlloced;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemFileStreamer();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemFileStreamer()
{
    memset(QueueA, 0, sizeof(QueueA));
    count20000 = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
    return this;
}

// @f4 0x141b4a020  bscore/bstlocklessqueue.h:92
namespace ns_BSTLocklessQueue_PtrSingleProdCons_BSSystemFileStreamer_Entry_8192_ctor {
// src: REASONED clears the ring storage and resets its indices.
uint32_t* ClearRingStorage10000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x10000);
    fields[16384] = 0;
    fields[16416] = 0;
    return fields;
}
}   // namespace ns_BSTLocklessQueue_PtrSingleProdCons_BSSystemFileStreamer_Entry_8192_ctor

// @f4 0x141b4a0b0  bssystem/BSSystemFileStreamer.cpp:602
namespace ns_BSSystemFileStreamer_Streamer_ControlThread_ctor {
class BSThread {
public:
    BSThread();
    virtual ~BSThread();
    virtual unsigned ThreadProc();

private:
    CRITICAL_SECTION criticalSection;
    HANDLE thread;
    HANDLE creatorThread;
    DWORD threadID;
    DWORD creatorThreadID;
    bool initialized;
};

static_assert(sizeof(BSThread) == 0x50, "thread base size");

class BSSystemFileStreamer {
public:
    class Streamer {
    public:
        class StreamerThread : public BSThread {
        public:
            StreamerThread() : streamer(nullptr), running(false) {}
            virtual ~StreamerThread();

        private:
            Streamer* streamer;
            volatile bool running;
        };

        class ControlThread : public StreamerThread {
        public:
            ControlThread();
            virtual ~ControlThread();
            virtual unsigned ThreadProc();
        };
    };
};

// src: PC_PDB_2019 0x141b4a0b0
BSSystemFileStreamer::Streamer::ControlThread::ControlThread() {}
}   // namespace ns_BSSystemFileStreamer_Streamer_ControlThread_ctor

// @f4 0x141b4a140  bssystem/BSSystemFileStreamer.cpp:614
namespace ns_BSSystemFileStreamer_Streamer_PhysicalReadThread_ctor {
class BSThread {
public:
    BSThread();
    virtual ~BSThread();
    virtual unsigned ThreadProc();

private:
    CRITICAL_SECTION criticalSection;
    HANDLE thread;
    HANDLE creatorThread;
    DWORD threadID;
    DWORD creatorThreadID;
    bool initialized;
};

static_assert(sizeof(BSThread) == 0x50, "thread base size");

class BSSystemFileStreamer {
public:
    class Streamer {
    public:
        class StreamerThread : public BSThread {
        public:
            StreamerThread() : streamer(nullptr), running(false) {}
            virtual ~StreamerThread();

        private:
            Streamer* streamer;
            volatile bool running;
        };

        class PhysicalReadThread : public StreamerThread {
        public:
            PhysicalReadThread();
            virtual ~PhysicalReadThread();
            virtual unsigned ThreadProc();
        };
    };
};

// src: PC_PDB_2019 0x141b4a140
BSSystemFileStreamer::Streamer::PhysicalReadThread::PhysicalReadThread() {}
}   // namespace ns_BSSystemFileStreamer_Streamer_PhysicalReadThread_ctor

// @f4 0x141b4a3a0  bssystem/BSSystemFileStreamer.cpp:583
namespace ns_BSSystemFileStreamer_Streamer_StreamerThread_ctor {
struct StreamerThread
{
	void** pVtable;
	char pad08[0x48];
	unsigned __int64 pThis;
	unsigned char bRunning;
};
extern void* BSSystemFileStreamer_Streamer_StreamerThread_vftable[];
void BSThread_ctor(StreamerThread* apThis);

StreamerThread* BSSystemFileStreamer_Streamer_StreamerThread_ctor(StreamerThread* apThis)
{
	BSThread_ctor(apThis);
	apThis->pVtable = BSSystemFileStreamer_Streamer_StreamerThread_vftable;
	apThis->pThis = 0;
	apThis->bRunning = 0;
	return apThis;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_StreamerThread_ctor

// @f4 0x141b4a410  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_uint {
// One chained hash-table slot.
struct BSTScatterTableEntry_BSFixedString_unsigned_int
{
    void* Key;        // 00
    void* value;      // 08
    BSTScatterTableEntry_BSFixedString_unsigned_int* pNext;  // 10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t uiLastFree;    // 0C
    void* end;         // 10
    int m_version;
    BSTScatterTableEntry_BSFixedString_unsigned_int* buckets;  // 20
};

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint(BSTScatterTableEntry_BSFixedString_unsigned_int* entry, void** value);
void BSFixedString_dtor(BSTScatterTableEntry_BSFixedString_unsigned_int* entry);
void MemoryManager_UpdateInitState(void* global, void* flag);
void MemoryManager_Deallocate(void* global, void* block, int mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_BSFixedString_uint(HashTable* table)
{
    BSTScatterTableEntry_BSFixedString_unsigned_int* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->pNext != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint(entry, &entry->value);
                entry->pNext = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        entry = table->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->uiLastFree = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_uint

// @f4 0x141b4a770
namespace ns_BSSystemFileStreamer_Entry_vector_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseMemory(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

struct ArrayCookie
{
    size_t count;
};

void* BSSystemFileStreamer_Entry_vector_deleting_dtor(void* elements, uint32_t flags)
{
    if (flags & 2)
    {
        ArrayCookie* cookie = static_cast<ArrayCookie*>(elements) - 1;
        if (flags & 1)
            ReleaseMemory(cookie);
        return cookie;
    }
    if (flags & 1)
        ReleaseMemory(elements);
    return elements;
}
}   // namespace ns_BSSystemFileStreamer_Entry_vector_deleting_dtor

// @f4 0x141b4a800
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSSystemFileStreamer(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141b4a860
namespace ns_BSSystemFileStreamer_Streamer_ControlThread_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSThread_dtor(void* object);

namespace BSSystemFileStreamer
{
	namespace Streamer
	{
// src: RTTI (BSSystemFileStreamer::Streamer::StreamerThread, vtable slot 0 is its scalar deleting destructor)
		class StreamerThread
		{
		public:
			virtual ~StreamerThread() { BSThread_dtor(this); }

			void* BSSystemFileStreamer_Streamer_ControlThread_scalar_deleting_dtor(unsigned int flags);
		};

		void* StreamerThread::BSSystemFileStreamer_Streamer_ControlThread_scalar_deleting_dtor(unsigned int flags)
		{
			this->StreamerThread::~StreamerThread();
			if (flags & 1) {
				if (MemoryManager_Instance_uiinitFence != 2)
					MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
				MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
			}
			return this;
		}
	}
}
}   // namespace ns_BSSystemFileStreamer_Streamer_ControlThread_scalar_deleting_dtor

// @f4 0x141b4a8c0
namespace ns_BSSystemFileStreamer_Streamer_PhysicalReadThread_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

namespace BSSystemFileStreamer
{
namespace Streamer
{
class StreamerThread;
}
}

void BSThread_dtor(BSSystemFileStreamer::Streamer::StreamerThread* thread);

namespace BSSystemFileStreamer
{
namespace Streamer
{
// Worker thread of the file streamer.  src: RTTI
class StreamerThread
{
public:
    virtual ~StreamerThread() { BSThread_dtor(this); }
};

// Thread that performs the physical reads.  src: RTTI
class PhysicalReadThread : public StreamerThread
{
public:
    PhysicalReadThread* BSSystemFileStreamer_Streamer_PhysicalReadThread_scalar_deleting_dtor(uint32_t flags);
};
}
}

using BSSystemFileStreamer::Streamer::PhysicalReadThread;
using BSSystemFileStreamer::Streamer::StreamerThread;

// Deleting destructor: tears down to the thread base and frees the object when asked to.
PhysicalReadThread* PhysicalReadThread::BSSystemFileStreamer_Streamer_PhysicalReadThread_scalar_deleting_dtor(uint32_t flags)
{
    this->StreamerThread::~StreamerThread();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_PhysicalReadThread_scalar_deleting_dtor

// @f4 0x141b4a920
namespace ns_BSSystemFileStreamer_Streamer_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSSystemFileStreamer {
    class Streamer;
}

void BSSystemFileStreamer_Streamer_dtor(BSSystemFileStreamer::Streamer* object);  // BSSystemFileStreamer::Streamer's destructor

// src: RTTI (slot 0 of BSSystemFileStreamer::Streamer's vtable, .?AVStreamer@BSSystemFileStreamer@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSystemFileStreamer::Streamer* object, unsigned int flags)
{
    BSSystemFileStreamer_Streamer_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_scalar_deleting_dtor

// @f4 0x141b4a980
namespace ns_BSSystemFileStreamer_Streamer_StreamerThread_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSThread_dtor(void* object);

namespace BSSystemFileStreamer
{
	namespace Streamer
	{
// src: RTTI (BSSystemFileStreamer::Streamer::StreamerThread, vtable slot 0 is its scalar deleting destructor)
		class StreamerThread
		{
		public:
			virtual ~StreamerThread() { BSThread_dtor(this); }

			void* BSSystemFileStreamer_Streamer_StreamerThread_scalar_deleting_dtor(unsigned int flags);
		};

		void* StreamerThread::BSSystemFileStreamer_Streamer_StreamerThread_scalar_deleting_dtor(unsigned int flags)
		{
			this->StreamerThread::~StreamerThread();
			if (flags & 1) {
				if (MemoryManager_Instance_uiinitFence != 2)
					MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
				MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
			}
			return this;
		}
	}
}
}   // namespace ns_BSSystemFileStreamer_Streamer_StreamerThread_scalar_deleting_dtor

// @f4 0x141b4a9e0  bssystem/BSSystemFileStreamer.cpp:969
namespace ns_AcquireMatchingCacheEntry {
struct ID { unsigned int uiID; };   // the members used here

struct CacheEntryConcurrentState { volatile unsigned int state; };
extern void** BSSystemFileStreamer_Streamer_FindSlot(void* cache, unsigned int key, unsigned __int64 tag);
// src: reasoned name; acquires a matching live cache entry and records hits or misses.
void* AcquireMatchingCacheEntry(layout::BSSystemFileStreamer_Streamer* cache, const ID* key, unsigned __int64 token, void* context)
{
    unsigned __int64 uipageNo = token >> 16;
    void* pentry = *BSSystemFileStreamer_Streamer_FindSlot(cache, key->uiID, uipageNo);
    void* presult = 0;
    layout::BSSystemFileStreamer_Streamer* state = cache;
    if (pentry && pentry != state->pTombstone) {
        char* node = static_cast<char*>(pentry);
        long* lock = reinterpret_cast<long*>(node + 0x50);
        unsigned int uioldCtrl = *lock & 0x7fffffff;
        if (_InterlockedCompareExchange(lock, uioldCtrl + 1, uioldCtrl) == uioldCtrl) {
            if (*reinterpret_cast<unsigned int*>(node + 0x48) == key->uiID &&
                *reinterpret_cast<unsigned __int64*>(node + 0x10) == uipageNo &&
                reinterpret_cast<CacheEntryConcurrentState*>(node + 0x4c)->state == 0 &&
                *reinterpret_cast<void**>(node + 0x18) &&
                *reinterpret_cast<void**>(node + 0x38) == context) {
                _InterlockedIncrement(reinterpret_cast<long*>(node + 0x54));
                presult = pentry;
                _InterlockedIncrement64(reinterpret_cast<__int64*>(&state->PinHits.Value));
            } else {
                _InterlockedDecrement(lock);
            }
        }
    }
    _InterlockedExchangeAdd64(reinterpret_cast<__int64*>(&state->PinMisses.Value), presult == 0 ? 1 : 0);
    return presult;
}
}   // namespace ns_AcquireMatchingCacheEntry

// @f4 0x141b4aab0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer {
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[0x4000];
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

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer(void* apElement) {
    unsigned int i;
    for (i = uiQueueAlloced; ; i = uiQueueAlloced) {
        if (((uiQueueFetched ^ (i + 1)) & 0x3fff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&uiQueueAlloced, i + 1, i) == i) {
            break;
        }
    }
    QueueA[i & 0x3fff] = apElement;
    unsigned int j = uiQueueEnd;
    if (QueueA[j & 0x3fff]) {
        do {
            if (uiQueueEnd == uiQueueAlloced) {
                break;
            }
            if (_InterlockedCompareExchange(&uiQueueEnd, j + 1, j) != j) {
                break;
            }
            j = uiQueueEnd;
        } while (QueueA[j & 0x3fff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer

// @f4 0x141b4ab80  bscore/bstlocklessqueue.h:112
namespace ns_BSTLocklessQueue_PtrSingleProdCons_BSSystemFileStreamer_Entry_8192_Add {
namespace BSSystemFileStreamer {
struct Entry;
}

namespace BSTLocklessQueue {

// Single-producer/single-consumer ring of pointers; the start and end indices sit on their own 128-byte lines.
template <class T, unsigned int SIZE>
class PtrSingleProdCons {
public:
    void Add(T* element);

    T* QueueA[SIZE];
    __declspec(align(128)) volatile unsigned int uiQueueStart;
    __declspec(align(128)) volatile unsigned int uiQueueEnd;
};

// src: PC_PDB_2019 0x141b4ab80
template <>
void PtrSingleProdCons<BSSystemFileStreamer::Entry, 8192>::Add(BSSystemFileStreamer::Entry* element)
{
    unsigned int sleeper = 0;
    while (((uiQueueEnd + 1) % 8192) == (uiQueueStart % 8192)) {
        if (sleeper < 10000) {
            ++sleeper;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    QueueA[uiQueueEnd] = element;
    _mm_mfence();
    uiQueueEnd = (uiQueueEnd + 1) % 8192;
}

} // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_PtrSingleProdCons_BSSystemFileStreamer_Entry_8192_Add

// @f4 0x141b4ac20  bscore/bstlocklessqueue.h:112
namespace ns_BSTLocklessQueue_PtrSingleProdCons_Add_BSSystemFileStreamer {
// src: PC_PDB_2019 0x141b4ac20
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
class PhysicalRequest;
class BSTLocklessQueue_PtrSingleProdCons {
public:
    PhysicalRequest* QueueA[8];
    char pad0[0x40];
    volatile unsigned int uiQueueStart;
    char pad1[0x7c];
    volatile unsigned int uiQueueEnd;
};
void BSTLocklessQueue_PtrSingleProdCons_Add_BSSystemFileStreamer(BSTLocklessQueue_PtrSingleProdCons* q, PhysicalRequest* element) {
    unsigned int sleeper = 0;
    while (((q->uiQueueEnd + 1) & 7) == (q->uiQueueStart & 7)) {
        if (sleeper < 10000) { ++sleeper; Sleep(0); }
        else Sleep(1);
    }
    q->QueueA[q->uiQueueEnd] = element;
    _mm_mfence();
    q->uiQueueEnd = (q->uiQueueEnd + 1) & 7;
}
}   // namespace ns_BSTLocklessQueue_PtrSingleProdCons_Add_BSSystemFileStreamer

// @f4 0x141b4ad10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSSystemFileStreamer {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSSystemFileStreamer(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSSystemFileStreamer

// @f4 0x141b4add0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemFileStreamer {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemFileStreamer: clears the object's 0x20000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct BSTLocklessQueue_PtrMultiProdCons {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemFileStreamer();

    uint64_t       QueueA[0x4000];  // 0
    Bucket buckets[4];    // 20000
};

void BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemFileStreamer()
{
    memset(QueueA, 0, sizeof(QueueA));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemFileStreamer

// @f4 0x141b4ae10  bscore/bstlocklessqueue.h:101
// src: REASONED clears the ring storage and resets its indices.
void ClearRingStorage10000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x10000);
    fields[16384] = 0;
    fields[16416] = 0;
}

// @f4 0x141b4ae90  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_uint {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint32_t Value;
    uint32_t pad0c;
    void* pNext;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_uint(BSFixedString* apEntry, void* apNext, const void* aKey, uint32_t* aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(apEntry, aKey);
    uint32_t value = *aValue;
    apEntry->pNext = apNext;
    apEntry->Value = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_uint

// @f4 0x141b4af20  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_uint

// @f4 0x141b4b560  bssystem/BSSystemFileStreamer.cpp:1303
namespace ns_BSSystemFileStreamer_Streamer_FindBestRequest {
namespace BSSystemFileStreamer {

struct ControlRequest;

namespace ControlRequestTree {
    // src: PC_PDB_2019 (class key)
    struct Node {
        ControlRequest* pChildren[3];
        unsigned __int64 uiColor;
    };

    // The file tree's key: an offset within a file.  src: PC_PDB_2019 (class key; field order from the code)
    struct FileKey {
        unsigned __int64 Offset;    // 0x00
        unsigned int FileID;            // 0x08
    };
}

// src: PC_PDB_2019 (layout)
struct ControlRequest {
    ControlRequestTree::Node TRPrio;  // 0x00
    ControlRequestTree::Node TRFile;  // 0x20
    void* pEventFlag;                 // 0x40
    unsigned __int64 uiSize;          // 0x48
    unsigned __int64 uiOffset;        // 0x50
    ControlRequest* pLeft;            // 0x58
    ControlRequest* pRight;           // 0x60
    const void* pFile;                // 0x68
    volatile unsigned int* puiSignal; // 0x70
    unsigned __int64* puiRead;        // 0x78
    void* pDest;                      // 0x80
    unsigned int uiID;                // 0x88
    unsigned int uiPriority;          // 0x8c
    unsigned int ArrivalID;           // 0x90
    bool bCache;                      // 0x94
    bool bFileTreeNode;               // 0x95
};

// BSTIntrusiveRBTree<ControlRequest, ControlRequestTree::FileKey, ControlRequestTree::FileAccess>::Search
ControlRequest* BSTIntrusiveRBTree_Search_BSSystemFileStreamer(ControlRequest* apRoot, const ControlRequestTree::FileKey& arKey);

// src: PC_PDB_2019 (layout of the fields this function uses)
class Streamer {
public:
    ControlRequest* FindBestRequest(unsigned int aLastID, unsigned __int64 aLastFileOffset);

    char acUnknown[0x248];                // 0x000 (fields not needed here)
    ControlRequest* pActiveControl;       // 0x248
    ControlRequest* pPrioTree;            // 0x250
    ControlRequest* pLowestPrio;          // 0x258
    ControlRequest* pFileTree;            // 0x260
};

// The request to serve next: keep reading the same file near the last offset when that request is as urgent as the
// most urgent one, else start that one's file from the beginning.
// src: PC_PDB_2019 0x141b4b560
ControlRequest* Streamer::FindBestRequest(unsigned int aLastID, unsigned __int64 aLastFileOffset)
{
    ControlRequest* presult = pLowestPrio;
    if (presult) {
        ControlRequestTree::FileKey key;
        key.FileID = aLastID;
        key.Offset = aLastFileOffset;
        ControlRequest* pNext = BSTIntrusiveRBTree_Search_BSSystemFileStreamer(pFileTree, key);
        if (pNext && pNext->uiID == aLastID
            && (pNext->uiPriority == presult->uiPriority || pNext->uiOffset - aLastFileOffset < 0x10000)) {
            presult = pNext;
        } else {
            aLastID = presult->uiID;   // Q14: the parameter is reused for the second search, as the game's register use shows
            key.FileID = aLastID;
            key.Offset = 0;
            ControlRequest* pFirst = BSTIntrusiveRBTree_Search_BSSystemFileStreamer(pFileTree, key);
            if (pFirst->uiID == aLastID && pFirst->uiPriority == presult->uiPriority)
                presult = pFirst;
        }
    }
    pActiveControl = presult;
    return presult;
}

} // namespace BSSystemFileStreamer
}   // namespace ns_BSSystemFileStreamer_Streamer_FindBestRequest

// @f4 0x141b4b640  bssystem/BSSystemFileStreamer.cpp:1489
namespace ns_BSSystemFileStreamer_Streamer_FindSlot {
// Cache entry of the system file streamer. // src: PDB 1.10.155
struct Entry
{
    void* pLeft;            // 0x00
    void* pRight;           // 0x08
    uint64_t uiPageNo;      // 0x10
    uint64_t uiTotalBytes;  // 0x18
    void** ppTableSlot;     // 0x20
    void* pBuffer;          // 0x28
    void* pWaiting;         // 0x30
    uint64_t uiFileVersion; // 0x38
    void* pReloadRight;     // 0x40
    uint32_t uiID;          // 0x48
    uint32_t uiBusy;        // 0x4C
    uint32_t PinCtrl;       // 0x50
    uint32_t Referenced;    // 0x54
    uint32_t IsHot;         // 0x58
};

// Streamer state used by the cache lookup. // src: PDB 1.10.155
struct Streamer
{
    char Reserved[0x1F8];
    Entry** CacheTable;      // 0x1F8
    Entry* pAlloc;           // 0x200
    Entry* pAllocEnd;        // 0x208
    Entry* pTombstone;       // 0x210
    Entry** ppTombstoneSlot; // 0x218
    Entry** FindSlot(unsigned int auiID, uint64_t auiPageNo);
};

// Finds the cache slot for a file/page pair, reusing a free slot if present. // src: PDB 1.10.155
Entry**Streamer::FindSlot(unsigned int auiID, uint64_t auiPageNo)
{
    Entry** result = nullptr;
    if (auiID == 0xFFFFFFFFu)
        return ppTombstoneSlot;

    char found = 0;
    uint64_t index = auiPageNo & 0x3FFF;
    uint64_t count = 0x4000;
    do
    {
        if (found)
            return result;

        Entry* entry = CacheTable[index];
        if (entry == nullptr)
        {
            if (result == nullptr)
                result = &CacheTable[index];
            found = true;
        }
        else if (entry == pTombstone)
        {
            if (result == nullptr)
                result = &CacheTable[index];
        }
        else if (entry->uiID == auiID && entry->uiPageNo == auiPageNo)
        {
            result = &CacheTable[index];
            found = true;
        }
        index = (5 * index + 1) & 0x3FFF;
    } while (--count);

    return result;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_FindSlot

// @f4 0x141b4b710  bssystem/BSSystemFileStreamer.cpp:1340
namespace ns_BSSystemFileStreamer_Streamer_GetEntry {
extern "C" __declspec(dllimport) void *__stdcall
VirtualAlloc(void *, size_t, unsigned long, unsigned long);
extern BSFixedString AllocNameC_BSSystemFileStreamer;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
template <class T> class BSTAtomicValue {
public:
  T Value;
  long *interlocked() { return reinterpret_cast<long *>(&Value); }
};
namespace BSSystemFileStreamer {
struct ControlRequest;
struct Entry {
  Entry *pLeft, *pRight;
  unsigned __int64 uiPageNo;
  unsigned __int64 uiTotalBytes;
  Entry **ppTableSlot;
  void *pBuffer;
  ControlRequest *pWaiting;
  unsigned __int64 uiFileVersion;
  Entry *pReloadRight;
  unsigned uiID;
  volatile unsigned uiBusy;
  BSTAtomicValue<unsigned> PinCtrl;
  BSTAtomicValue<unsigned> Referenced;
  unsigned IsHot;
  void unlock() {
    long observed = PinCtrl.Value, old;
    do {
      old = observed;
      observed = _InterlockedCompareExchange(PinCtrl.interlocked(),
                                             old + 0x80000000U, old);
    } while (observed != old);
  }
  Entry *acquire(Entry *const &pTombstone) {
    Entry *result = 0;
    if (_InterlockedCompareExchange(PinCtrl.interlocked(), 0x80000000U, 0) ==
        0) {
      if (!uiTotalBytes ||
          _InterlockedIncrement(Referenced.interlocked()) == 1) {
        *ppTableSlot = pTombstone;
        result = this;
      } else
        unlock();
    }
    return result;
  }
};
struct Streamer {
  static const size_t pageSize = 64 * 1024;
  void *vtable;
  char RegisteredPaths[0x30];
  BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;
  BSReadWriteLock FileVersionProtect;
  char Control[0x60], PhysicalRead[0x60];
  char threadState[0x1f0 - 0x118];
  Entry *Entries;
  Entry **CacheTable;
  Entry *pAlloc, *pAllocEnd, *pTombstone;
  Entry **ppTombstoneSlot;
  Entry *pOldestEntry, *pOldestHot;
  void *pPageMemAddr;
  char *pPageMemAlloc;
  char *pPageMemEnd;
  ControlRequest *pActiveControl, *pPrioTree, *pLowestPrio, *pFileTree;
  unsigned uiCurrentID, ThreadEventTls;
  unsigned HotEntryCount;

private:
  void MakeHot(Entry *);

public:
  static void append(Entry *&head, Entry *p) {
    if (head) {
      p->pRight = head;
      p->pLeft = head->pLeft;
      head->pLeft->pRight = p;
      head->pLeft = p;
    } else {
      p->pRight = p;
      p->pLeft = p;
      head = p;
    }
  }
  static void unlink(Entry *&head, Entry *p) {
    Entry *pRight = p->pRight;
    if (pRight == p)
      head = 0;
    else {
      if (p == head)
        head = pRight;
      pRight->pLeft = p->pLeft;
      p->pLeft->pRight = pRight;
    }
  }

private:
  Entry *GetEntry(unsigned, unsigned __int64, Entry **);
};
// src: PC_PDB_2019 0x141b4b710
Entry *Streamer::GetEntry(unsigned aID, unsigned __int64 aPageNo,
                          Entry **appTableSlot) {
  Entry *page = 0;
  if (aID != ~0U) {
    if (pAlloc < pAllocEnd) {
      AllocNameC_BSSystemFileStreamer.QString();
      if (VirtualAlloc(pPageMemAlloc, pageSize, 0x1000, 4)) {
        page = pAlloc++;
        void **buffer = &page->pBuffer;
        *buffer = pPageMemAlloc;
        page->PinCtrl.Value = 0x80000000U;
        page->pLeft = page->pRight = 0;
        pPageMemAlloc += pageSize;
      }
    }
    if (!page) {
      Entry *scan = pOldestEntry;
      do {
        if (HotEntryCount > 2048) {
          Entry *old = pOldestHot;
          unlink(pOldestHot, old);
          page = old->acquire(pTombstone);
          --HotEntryCount;
          old->IsHot = 0;
          if (page)
            break;
          _InterlockedExchange(old->Referenced.interlocked(), 0);
          if (scan) {
            old->pRight = scan;
            old->pLeft = scan->pLeft;
            scan->pLeft->pRight = old;
            scan->pLeft = old;
          } else {
            old->IsHot = 0;
            if (!old->uiTotalBytes)
              MakeHot(old);
            else
              append(pOldestEntry, old);
          }
        }
        if (scan) {
          page = scan->acquire(pTombstone);
          if (page) {
            unlink(pOldestEntry, page);
            pOldestEntry = page->pRight;
            break;
          }
          _InterlockedExchange(scan->Referenced.interlocked(), 0);
          scan = scan->pRight;
        }
      } while (scan != pOldestEntry);
      if (page) {
        page->pRight = 0;
        page->pLeft = 0;
      }
    }
    if (page) {
      page->uiPageNo = aPageNo;
      page->ppTableSlot = appTableSlot;
      page->uiID = aID;
      page->pWaiting = 0;
      page->uiTotalBytes = 0;
      page->uiBusy = 1;
      BSReadWriteLock *lock = &FileVersionProtect;
      BSReadWriteLock_LockForRead(lock);
      unsigned __int64 version =
          static_cast<unsigned __int64 *>(FileVersionA.data)[aID];
      if (lock)
        BSReadWriteLock_UnlockRead(lock);
      page->uiFileVersion = version;
      page->Referenced.Value = page->IsHot = 0;
      _mm_mfence();
      *appTableSlot = page;
      page->unlock();
    }
  }
  return page;
}
} // namespace BSSystemFileStreamer
}   // namespace ns_BSSystemFileStreamer_Streamer_GetEntry

// @f4 0x141b4ba50  bssystem/BSSystemFileStreamer.cpp:623
namespace ns_BSSystemFileStreamer_Streamer_GetFileVersion {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedReadLock
{
    ScopedReadLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedReadLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct LookupTable
{
    char pad00[0x38];
    void** entries;
};

struct Streamer
{
    char pad00[0x38];
    void** FileVersionA_pBuffer;
    char pad40[0x10];
    void* FileVersionProtect;
    void* GetFileVersion(uint32_t index);
};

void* Streamer::GetFileVersion(uint32_t auiID)
{
    ScopedReadLock guard(&FileVersionProtect);

    return FileVersionA_pBuffer[auiID];
}
}   // namespace ns_BSSystemFileStreamer_Streamer_GetFileVersion

// @f4 0x141b4baa0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, uint>: one slot of the hash table.
struct BSFixedStringUintEntry {
    void* Key;
    uint32_t Value;
    BSFixedStringUintEntry* pNext;
};

// BSTScatterTableKernel for keys BSFixedString and values uint: the counts of a hash table.
struct BSFixedStringUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringUintEntry* GetNewEntry(BSFixedStringUintEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringUintEntry* BSFixedStringUintEntryKernel::GetNewEntry(BSFixedStringUintEntry* apTable)
{
    BSFixedStringUintEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = capacity - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}

// @f4 0x141b4bb10  bscore/bstintrusiverbtree.h:381
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt18(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[1]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[0]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[0]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[3] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[0] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[3] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x141b4bb80  bssystem/BSSystemFileStreamer.cpp:799
namespace ns_BSSystemFileStreamer_Streamer_GetThreadEventFlag {
class BSEventFlag;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: reasoned layout: a TLS slot index at +0x26c
struct Streamer {
    char unk000[0x26c];
    unsigned long ThreadEventTls;  // 26c
    void* GetThreadEventFlag() const;
};

// src: Windows import (TlsGetValue); this thread value for the context TLS slot. Name unknown.
void* Streamer::GetThreadEventFlag() const
{
    return TlsGetValue(ThreadEventTls);
}
}   // namespace ns_BSSystemFileStreamer_Streamer_GetThreadEventFlag

// @f4 0x141b4bb90  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSFixedString_BSTScatterTableHeapAllocator(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x141b4bbb0  bscore/bscoremath.h:144
// src: reasoned; atomically increments the 64-bit counter and returns the new value. Name unknown.
long long BSTAtomicValue_unsigned_int64_Increment(volatile long long* counter)
{
    return _InterlockedIncrement64(counter);
}

// @f4 0x141b4bbc0  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t uiSize;
};

void BSTScatterTableKernel_InitializeTable_BSFixedString_uint(ArrayObject* obj, void** apTable)
{
    if (!apTable)
        return;
    if (obj->uiSize == 0)
        return;

    void** p = (void**)((uint8_t*)apTable + 0x10);
    unsigned int uisize = obj->uiSize;
    while (uisize--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x141b4bbe0  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_FileKey {

// src: PC_PDB_2019 0x141b4bbe0
struct BSEventFlag;
struct BSSystemFile;

namespace BSSystemFileStreamer
{
    struct ControlRequest;
    namespace ControlRequestTree
    {
        struct FileKey
        {
            uint64_t uiOffset;
            unsigned int uiID;
        };
        struct FileAccess;
        // src: reasoned from the two child links, root reference, and tagged parent.
        struct Node
        {
            ControlRequest* pLeft;
            ControlRequest* pRight;
            ControlRequest** ppRoot;
            uintptr_t ParentAndBlack;
        };
    }

    struct ControlRequest
    {
        ControlRequestTree::Node TRPrio;
        ControlRequestTree::Node TRFile;
        BSEventFlag* pEventFlag;
        uint64_t uiSize;
        uint64_t uiOffset;
        ControlRequest* pLeft;
        ControlRequest* pRight;
        const BSSystemFile* pFile;
        volatile unsigned int* puiSignal;
        uint64_t* puiRead;
        void* pDest;
        unsigned int uiID;
        unsigned int uiPriority;
        unsigned int ArrivalID;
        bool bCache;
        bool bFileTreeNode;
    };
}

template<class T, class Key, class Access>
class BSTIntrusiveRBTree
{
public:
    static void Insert(T*& arpTreeRoot, T* apInsertNode, T*& arpCurrent);

private:
    struct LeftRight;
    struct RightLeft;

    template<class Direction>
    static bool ResolveInsertUpwards(T*&, T*&, T*&, T*);
};

using BSSystemFileStreamer::ControlRequest;
namespace ControlRequestTree = BSSystemFileStreamer::ControlRequestTree;

// A duplicate sets arpCurrent. Otherwise retain the parent for linking and rebalancing.
static __forceinline bool FindParent(ControlRequest*& parent, ControlRequest*& rebalanceParent,
    ControlRequest*& arpCurrent, ControlRequest* pnode, ControlRequest* apInsertNode, unsigned int uiID)
{
    unsigned __int64 uiOffset = apInsertNode->uiOffset;
    bool found = false;
    while (true)
    {
        parent = pnode;
        unsigned int uiNodeID = pnode->uiID;
        unsigned __int64 uiNodeOffset = pnode->uiOffset;

        rebalanceParent = parent;

        bool isLess = ((uiID == uiNodeID) & (uiOffset < uiNodeOffset)) | (uiID < uiNodeID); // Q14: Keep both key comparisons eager.

        if (isLess)
        {
            pnode = pnode->TRFile.pLeft;
        }
        else
        {
            bool isGreater = ((uiID == uiNodeID) & (uiOffset > uiNodeOffset)) | (uiID > uiNodeID); // Q14: Keep both key comparisons eager.

            if (isGreater)
            {
                pnode = pnode->TRFile.pRight;
            }
            else
            {
                arpCurrent = pnode;
                found = true;
            }
        }

        if (!pnode)
            break;
        if (found)
            return true;
    }
    return found;
}

// src: PC_PDB_2019 0x141b4bbe0
template<>
void BSTIntrusiveRBTree<ControlRequest, ControlRequestTree::FileKey, ControlRequestTree::FileAccess>::Insert(
    ControlRequest*& arpTreeRoot, ControlRequest* apInsertNode, ControlRequest*& arpCurrent)
{
    ControlRequest* pnode = arpTreeRoot;
    ControlRequest* pparent;

    if (!arpTreeRoot)
    {
        apInsertNode->TRFile.pLeft = nullptr;
        apInsertNode->TRFile.pRight = nullptr;
        // Q14: Bind the tagged parent and root link before writing them.
        uintptr_t* taggedParent = &apInsertNode->TRFile.ParentAndBlack;
        ControlRequest*** treeLink = &apInsertNode->TRFile.ppRoot;
        *taggedParent = 1;
        *treeLink = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    unsigned int uiID = apInsertNode->uiID;
    unsigned __int64 uiOffset = apInsertNode->uiOffset;
    ControlRequest* parent;
    bool found = FindParent(parent, pparent, arpCurrent, pnode, apInsertNode, uiID);
    if (found)
        return;

    ControlRequest* pcurrent = apInsertNode;
    apInsertNode->TRFile.pLeft = nullptr;
    apInsertNode->TRFile.pRight = nullptr;
    apInsertNode->TRFile.ParentAndBlack = reinterpret_cast<uintptr_t>(parent) & ~uintptr_t(1);
    // Q14: Use the same root link as in the empty-tree case.
    ControlRequest*** treeLink = &apInsertNode->TRFile.ppRoot;
    *treeLink = &arpTreeRoot;

    // File keys sort by ID, then offset.
    const ControlRequestTree::FileKey parentKey = {parent->uiOffset, parent->uiID}; // Q14: Preserve the final comparison order.
    bool isBefore = ((uiID == parentKey.uiID) & (uiOffset < parentKey.uiOffset)) | (uiID < parentKey.uiID); // Q14: Keep both key comparisons eager.

    if (isBefore)
    {
        parent->TRFile.pLeft = apInsertNode;
    }
    else
    {
        parent->TRFile.pRight = apInsertNode;
    }

    // The low bit of the parent word is set on black nodes.
    if (~parent->TRFile.ParentAndBlack & 1) // Q14: Complement the color word before testing its low bit.
    {
        while (true)
        {
            ControlRequest* pgrandparent = reinterpret_cast<ControlRequest*>(parent->TRFile.ParentAndBlack & ~uintptr_t(1));
            bool bdone = parent == pgrandparent->TRFile.pLeft
                ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, pcurrent, pparent, pgrandparent)
                : ResolveInsertUpwards<RightLeft>(arpTreeRoot, pcurrent, pparent, pgrandparent);
            if (bdone)
            {
                break;
            }
            parent = pparent;
        }
    }

    arpCurrent = apInsertNode;
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_FileKey

// @f4 0x141b4bd50  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_PrioAccess {
namespace BSSystemFileStreamer
{
    struct ControlRequest;
}

struct BSSystemFileStreamer_ControlRequestTree_Node
{
    BSSystemFileStreamer::ControlRequest* pLeft;
    BSSystemFileStreamer::ControlRequest* pRight;
    BSSystemFileStreamer::ControlRequest** volatile ppRoot;
    unsigned __int64 ParentAndBlack;
};

namespace BSSystemFileStreamer
{
    struct ControlRequest
    {
        BSSystemFileStreamer_ControlRequestTree_Node TRPrio;
        BSSystemFileStreamer_ControlRequestTree_Node TRFile;
        void* pEventFlag;
        unsigned __int64 uiSize;
        unsigned __int64 uiOffset;
        ControlRequest* pLeft;
        ControlRequest* pRight;
        void* pFile;
        volatile unsigned int* puiSignal;
        unsigned __int64* puiRead;
        void* pDest;
        unsigned int uiID;
        unsigned int uiPriority;
        unsigned int ArrivalID;
        bool bCache;
        bool bFileTreeNode;
    };
}

extern "C"
{
    bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer(BSSystemFileStreamer::ControlRequest*& arpTreeRoot,
                       BSSystemFileStreamer::ControlRequest*& pcurrent,
                       BSSystemFileStreamer::ControlRequest*& pparent,
                       BSSystemFileStreamer::ControlRequest* apNode);
    bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer_2(BSSystemFileStreamer::ControlRequest*& arpTreeRoot,
                       BSSystemFileStreamer::ControlRequest*& pcurrent,
                       BSSystemFileStreamer::ControlRequest*& pparent,
                       BSSystemFileStreamer::ControlRequest* apNode);
}

// src: PC_PDB_2019 0x141b4bd50
void BSTIntrusiveRBTree_Insert_PrioAccess(BSSystemFileStreamer::ControlRequest*& arpTreeRoot,
                   BSSystemFileStreamer::ControlRequest* apInsertNode,
                   BSSystemFileStreamer::ControlRequest*& arpCurrent)
{
    BSSystemFileStreamer::ControlRequest* pRight = arpTreeRoot;
    if (arpTreeRoot == nullptr)
    {
        apInsertNode->TRPrio.pLeft = nullptr;
        apInsertNode->TRPrio.pRight = nullptr;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        apInsertNode->TRPrio.ParentAndBlack = 1;
        apInsertNode->TRPrio.ppRoot = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    unsigned __int64 k = ((unsigned __int64)apInsertNode->uiPriority << 32) | apInsertNode->ArrivalID;
    bool found = false;
    BSSystemFileStreamer::ControlRequest* pparent;
    BSSystemFileStreamer::ControlRequest* parent;
    while (true)
    {
        unsigned __int64 kn = ((unsigned __int64)pRight->uiPriority << 32) | pRight->ArrivalID;
        pparent = pRight;
        if (k < kn)
            pRight = pRight->TRPrio.pLeft;
        else if (k > kn)
            pRight = pRight->TRPrio.pRight;
        else
        {
            arpCurrent = pRight;
            found = true;
        }
        if (pRight == nullptr)
            break;
        if (found)
            return;
    }

    parent = pparent;
    if (!found)
    {
        BSSystemFileStreamer::ControlRequest* pcurrent = apInsertNode;
        apInsertNode->TRPrio.pLeft = nullptr;
        apInsertNode->TRPrio.pRight = nullptr;
        apInsertNode->TRPrio.ParentAndBlack = (unsigned __int64)parent & 0xFFFFFFFFFFFFFFFEuLL;
        apInsertNode->TRPrio.ppRoot = &arpTreeRoot;
        unsigned __int64 parentKey = ((unsigned __int64)parent->uiPriority << 32) | parent->ArrivalID;
        if (k < parentKey)
            parent->TRPrio.pLeft = apInsertNode;
        else
            parent->TRPrio.pRight = apInsertNode;

        bool isBlack = !(parent->TRPrio.ParentAndBlack & 1);
        if (isBlack)
        {
            while (true)
            {
                BSSystemFileStreamer::ControlRequest* pgrandparent =
                    (BSSystemFileStreamer::ControlRequest*)(parent->TRPrio.ParentAndBlack & 0xFFFFFFFFFFFFFFFEuLL);
                bool bdone = (parent == pgrandparent->TRPrio.pLeft)
                    ? BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer(arpTreeRoot, pcurrent, pparent, pgrandparent)
                    : BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer_2(arpTreeRoot, pcurrent, pparent, pgrandparent);
                if (bdone)
                    break;
                parent = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_PrioAccess

// @f4 0x141b4bf60  bssystem/BSSystemFileStreamer.cpp:1828
namespace ns_BSSystemFileStreamer_Streamer_MakeHot {
// BSSystemFileStreamer::Entry layout.
struct Entry
{
	Entry* pLeft;
	Entry* pRight;
	char gap10[8];
	uint64_t uiTotalBytes;
	char gap20[0x38];
	int IsHot;
};

// BSSystemFileStreamer::Streamer layout.
struct Streamer
{
	char gap0[0x228];
	Entry* pOldestHot;
	char gap230[0x40];
	int HotEntryCount;
    void MakeHot(Entry* apEntry);
};

// src: PDB 1.10.155 BSSystemFileStreamer::Streamer::MakeHot
void Streamer::MakeHot(Entry* apEntry)
{
	Entry* pOldestHot = this->pOldestHot;
	++HotEntryCount;
	if (pOldestHot != nullptr)
	{
		apEntry->pRight = pOldestHot;
		apEntry->pLeft = this->pOldestHot->pLeft;
		this->pOldestHot->pLeft->pRight = apEntry;
		this->pOldestHot->pLeft = apEntry;
		if (apEntry->uiTotalBytes == 0)
			this->pOldestHot = apEntry;
		apEntry->IsHot = 1;
	}
	else
	{
		apEntry->pRight = apEntry;
		apEntry->pLeft = apEntry;
		this->pOldestHot = apEntry;
		apEntry->IsHot = 1;
	}
}
}   // namespace ns_BSSystemFileStreamer_Streamer_MakeHot

// @f4 0x141b4bfd0  bscore/bstlocklessqueue.h:289
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* QueueA[16384];
    volatile long uiQueueStart;
    char pad1[124];
    volatile long uiQueueFetched;
    char pad2[124];
    volatile long uiQueueEnd;
};

void* RingQueuePop(RingQueue* q)
{
    unsigned int i = q->uiQueueStart;
    long tail = q->uiQueueEnd;
    for (;;) {
        if (i == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->uiQueueStart, i + 1, i) == i)
            break;
        i = q->uiQueueStart;
        tail = q->uiQueueEnd;
    }

    void** slot = q->QueueA + ((unsigned long)i & 0x3fff);
    void* pelement = *slot;
    *slot = nullptr;

    unsigned int j = q->uiQueueFetched;
    for (;;) {
        if (q->QueueA[q->uiQueueFetched & 0x3fff] != nullptr)
            break;
        if (q->uiQueueFetched == q->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&q->uiQueueFetched, j + 1, j) != j)
            break;
        j = q->uiQueueFetched;
    }
    return pelement;
}

// @f4 0x141b4c090  bscore/bstlocklessqueue.h:144
struct QueueItem;

struct QueueCursor
{
    volatile uint32_t index;
    uint8_t cacheSeparation[124];
};

struct ItemQueue
{
    QueueItem* QueueA[8192];
    QueueCursor read;
    QueueCursor write;
};

QueueItem* BSTLocklessQueue_PtrSingleProdCons_BSSystemFileStreamer_Entry_8192_Next(ItemQueue* queue)
{
    if (queue->read.index == queue->write.index)
        return 0;

    QueueItem* pelement = queue->QueueA[queue->read.index];
    queue->read.index = (queue->read.index + 1) & 8191;
    _mm_mfence();
    return pelement;
}

// @f4 0x141b4c0d0  bscore/bstlocklessqueue.h:144
// src: reasoned; an eight-entry single-consumer ring (items, then read and write positions)
struct Ring {
    void* QueueA[8];                // 00
    char unk40[0x40];
    volatile unsigned int uiQueueStart;    // 80
    char unk84[0x7c];
    volatile unsigned int uiQueueEnd;   // 100
};

// src: reasoned; pops the next item, or null when the ring is empty. Name unknown.
void* BSTLocklessQueue_PtrSingleProdCons_Next_BSSystemFileStreamer(Ring* ring)
{
    if (ring->uiQueueStart == ring->uiQueueEnd) {
        return 0;
    }
    void* pelement = ring->QueueA[ring->uiQueueStart];
    ring->uiQueueStart = (ring->uiQueueStart + 1) & 7;
    _mm_mfence();
    return pelement;
}

// @f4 0x141b4c110  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint

// @f4 0x141b4c120  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_ControlRequest {
struct Object;

struct Object
{
    uint8_t pad0[0x130000];
    unsigned char m130000; // +0x130000
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer(void*, BSSystemFileStreamer::ControlRequest*);

void BSTLocklessQueue_ObjQueueBase_Produce_ControlRequest(Object* apArg1, BSSystemFileStreamer::ControlRequest* apObj)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer(&apArg1->m130000, apObj);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_ControlRequest

// @f4 0x141b4c130  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_PtrSingleProdCons {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSTLocklessQueue_PtrSingleProdCons_Add_BSSystemFileStreamer(void*, BSSystemFileStreamer::PhysicalRequest*);

void BSTLocklessQueue_ObjQueueBase_Produce_PtrSingleProdCons(Object* apArg1, BSSystemFileStreamer::PhysicalRequest* apObj)
{
    BSTLocklessQueue_PtrSingleProdCons_Add_BSSystemFileStreamer(&apArg1->m100, apObj);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_PtrSingleProdCons

// @f4 0x141b4c140  bssystem/BSSystemFileStreamer.h:98
struct UnkObject {
    uint64_t pEventFlag;
    void* uiRead;
};

void* BSSystemFileStreamer_AsyncParams_QBytesRead(UnkObject* self) {
    return self->uiRead;
}

// @f4 0x141b4c150  bssystem/BSSystemFileStreamer.h:96
// src: reasoned layout: two 32-bit positions
struct Queue {
    char unk00[0x10];
    volatile unsigned int uiSignal;   // 10
    unsigned int uiPriority;  // 14
    volatile unsigned int uiSignalsToWait;   // 18
};

// src: reasoned; true when the two positions are equal (empty). Name unknown.
bool BSSystemFileStreamer_AsyncParams_QCompleted(const Queue* queue)
{
    return queue->uiSignal == queue->uiSignalsToWait;
}

// @f4 0x141b4c160  bssystem/BSSystemFileStreamer.cpp:689
// movzx eax, byte ptr [rcx + 0x275]. // src: reasoned name

unsigned char BSSystemFileStreamer_Streamer_QEnabled(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x275);
}

// @f4 0x141b4c170  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance {
struct LS { volatile long v; };
extern LS BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_initBarrier;
extern "C" {
    extern int BSTSingletonImplicit_local_static_guard_BSSystemFileStreamer;
    extern char BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_instance;
    extern char atexit_BSTSingletonImplicit_instance_BSSystemFileStreamer;
    void BSSystemFileStreamer_Streamer_ctor(void*);
    void atexit_atonexit(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
};

void* Factory::BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance()
{
    long state = BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_initBarrier.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_initBarrier.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_initBarrier.v;
                if (state != 1) break;
            }
        }
    }
    int flags = BSTSingletonImplicit_local_static_guard_BSSystemFileStreamer;
    void* obj = &BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_instance;
    if (!(flags & 1)) {
        flags |= 1;
        BSTSingletonImplicit_local_static_guard_BSSystemFileStreamer = flags;
        BSSystemFileStreamer_Streamer_ctor(obj);
        atexit_atonexit(&atexit_BSTSingletonImplicit_instance_BSSystemFileStreamer);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_initBarrier.v = 2;
    }
    return obj;
}
}   // namespace ns_BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance

// @f4 0x141b4c460  bssystem/BSSystemFile.h:127
namespace ns_BSSystemFile_ReadAt {
struct BSSystemFile;

struct BSSystemFile
{
	unsigned int uiFlags;
    void ReadAt(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4);
};

unsigned __int64 BSSystemFile_DoReadAt(BSSystemFile*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSSystemFile::ReadAt(unsigned __int64 apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 auiRead)
{
	unsigned __int64 doReadAt = BSSystemFile_DoReadAt(this, apvBuffer, auiBytes, auiPos, auiRead);
	unsigned __int64 v0 = doReadAt;
	uiFlags = uiFlags & 0x80000000;
	uiFlags = uiFlags | (unsigned int)v0;
}
}   // namespace ns_BSSystemFile_ReadAt

// @f4 0x141b4c490  bssystem/BSSystemFileStreamer.cpp:1193
namespace ns_BSSystemFileStreamer_Streamer_ReadAt {
class BSSystemFile;
struct AsyncParams;

struct AsyncParams
{
    void* pEventFlag;
    uint8_t unknown008[0x8];
    uint8_t unknown010[0x4];
    uint32_t uiPriority;
    uint32_t uiSignalsToWait;
    bool bCache;
};

bool BSSystemFileStreamer_Streamer_Request_uint_bool_BSEventFlag(void*, void*, void*, void*, uint64_t, uint64_t, uint32_t, uint8_t*, uint32_t*, uint8_t*, bool, void*);  // BSSystemFileStreamer::Streamer::Request (src: PDB 1.10.155)
void BSSystemFileStreamer_Streamer_WaitOnSignalCount(void*, uint8_t*, uint32_t, bool, void*);  // BSSystemFileStreamer::Streamer::WaitOnSignalCount (src: PDB 1.10.155)

bool BSSystemFileStreamer_Streamer_ReadAt(void* object, void* apFile, void* arID, void* apBuffer, uint64_t aSize, uint64_t aOffset, AsyncParams* arParams)
{
    bool bresult;

    bresult = BSSystemFileStreamer_Streamer_Request_uint_bool_BSEventFlag(object, apFile, arID, apBuffer, aSize, aOffset, arParams->uiPriority, arParams->unknown010, &arParams->uiSignalsToWait, arParams->unknown008, arParams->bCache, arParams->pEventFlag);
    if (bresult)
    {
        BSSystemFileStreamer_Streamer_WaitOnSignalCount(object, arParams->unknown010, arParams->uiSignalsToWait, arParams->bCache, arParams->pEventFlag);
    }
    return bresult;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_ReadAt

// @f4 0x141b4c540  bssystem/BSSystemFileStreamer.cpp:1153
namespace ns_BSSystemFileStreamer_Streamer_ReadAtAsync_AsyncParams {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);


// src: PC_PDB_2019 (class name).  A Win32 event.
class BSEventFlag {
public:
    void Set() { SetEvent(hEvent); }

    void* hEvent;
};

// src: PC_PDB_2019 (namespace, class and member names).  Reasoned layouts.
namespace BSSystemFileStreamer {

    struct ID {
        unsigned int uiID;
    };

    // How an asynchronous read reports back.
    struct AsyncParams {
        BSEventFlag* pEventFlag;               // +0x00
        unsigned __int64 uiRead;          // +0x08
        volatile unsigned int uiSignal;     // +0x10
        unsigned int uiPriority;               // +0x14
        volatile unsigned int uiSignalsToWait;        // +0x18
        bool bCache;                    // +0x1c
    };

    class Streamer {
    public:
        virtual ~Streamer();

        bool Request(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
                     unsigned __int64 aOffset, unsigned int auiPriority, volatile unsigned int* apCompleted,
                     unsigned int& aruiQueued, unsigned __int64* apBytesRead, bool abHighPriority, BSEventFlag* apDoneEvent);
        bool ReadAtAsync(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
                         unsigned __int64 aOffset, AsyncParams& arParams);

        char Unknown08[0x110];
        BSEventFlag ControlHasWork;   // +0x118
    };

    // src: PC_PDB_2019 0x141b4c540
    bool Streamer::ReadAtAsync(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
                               unsigned __int64 aOffset, AsyncParams& arParams)
    {
        const bool bresult = Request(apFile, arID, apBuffer, aSize, aOffset, arParams.uiPriority, &arParams.uiSignal,
                                     const_cast<unsigned int&>(arParams.uiSignalsToWait), &arParams.uiRead, arParams.bCache, arParams.pEventFlag);
        if (bresult && arParams.uiSignal != arParams.uiSignalsToWait) {
            ControlHasWork.Set();
        }
        return bresult;
    }

}  // namespace BSSystemFileStreamer
}   // namespace ns_BSSystemFileStreamer_Streamer_ReadAtAsync_AsyncParams

// @f4 0x141b4c5f0  bssystem/BSSystemFileStreamer.cpp:1174
namespace ns_BSSystemFileStreamer_Streamer_ReadAtAsync_uint {
class BSEventFlag {public:HANDLE hEvent;void Set(){SetEvent(hEvent);}};
namespace BSSystemFileStreamer {
struct ID {unsigned uiID;};
class Streamer { unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 RegisteredPaths_pTerminator; unsigned __int64 field028; unsigned __int64 RegisteredPaths_pTable; unsigned __int64 FileVersionA_pBuffer; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 FileVersionProtect; unsigned __int64 field058; unsigned __int64 Control_CriticalSection_CriticalSection_DebugInfo; unsigned __int64 field068; unsigned __int64 Control_CriticalSection_CriticalSection_OwningThread; unsigned __int64 Control_CriticalSection_CriticalSection_LockSemaphore; unsigned __int64 Control_CriticalSection_CriticalSection_SpinCount; unsigned __int64 Control_m_ThreadHandle; unsigned __int64 Control_m_ParentHandle; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 Control_pThis; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 PhysicalRead_CriticalSection_CriticalSection_DebugInfo; unsigned __int64 field0c8; unsigned __int64 PhysicalRead_CriticalSection_CriticalSection_OwningThread; unsigned __int64 PhysicalRead_CriticalSection_CriticalSection_LockSemaphore; unsigned __int64 PhysicalRead_CriticalSection_CriticalSection_SpinCount; unsigned __int64 PhysicalRead_m_ThreadHandle; unsigned __int64 PhysicalRead_m_ParentHandle; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 PhysicalRead_pThis; unsigned __int64 field110; public:BSEventFlag ControlHasWork;bool Request(BSSystemFile const* apFile, ID const& arID, void* apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned aPriority, volatile unsigned* apSignal, unsigned& arSignalsToWait, unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag);bool ReadAtAsync(BSSystemFile const* apFile, ID const& arID, void* apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned aPriority, volatile unsigned* apSignal, unsigned& arSignalsToWait, unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag);};
// src: PC_PDB_2019 0x141b4c5f0
bool Streamer::ReadAtAsync(BSSystemFile const* apFile, ID const& arID, void* apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned aPriority, volatile unsigned* apSignal, unsigned& arSignalsToWait, unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag){bool bresult=Request(apFile,arID,apBuffer,aSize,aOffset,aPriority,apSignal,arSignalsToWait,apRead,abCache,apEventFlag);if(bresult&&*apSignal!=arSignalsToWait)ControlHasWork.Set();return bresult;}
}
}   // namespace ns_BSSystemFileStreamer_Streamer_ReadAtAsync_uint

// @f4 0x141b4c7d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_uint {
// MemoryManager instance storage and init fence. // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Key/value storage plus overflow chain of a scatter-table entry. // src: PDB 1.10.155
struct BSTScatterTableEntry_BSFixedString_unsigned_int
{
    unsigned __int64 Key;
    unsigned int Value;
    BSTScatterTableEntry_BSFixedString_unsigned_int* pNext;
};

// Layout of the scatter table up to its table pointer. // src: PDB 1.10.155
struct BSTScatterTableBase
{
    char Reserved[4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    char Gap18[8];
    BSTScatterTableEntry_BSFixedString_unsigned_int* pTable;
};

// MemoryManager helpers. // src: PDB 1.10.155
void* MemoryManager_Allocate(void* aBuffer, size_t aSize, int aArg3, bool aArg4);
void MemoryManager_Deallocate(void* aBuffer, void* aPtr, bool aArg3);
void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

// CRC and insertion helpers. // src: PDB 1.10.155
void BSCRC32_GenerateCRC_uint64(unsigned int* aCrcOut, unsigned __int64 aKey, int aArg3);
void BSTScatterTableKernel_SetAt_BSSystemFileStreamer(void* aSelf, BSTScatterTableEntry_BSFixedString_unsigned_int* aNewTable, unsigned int aCrc, BSTScatterTableEntry_BSFixedString_unsigned_int* aEntry);

// Rehash the scatter table into a larger slot array, reinserting live entries.
// src: PDB 1.10.155
void BSTScatterTableBase_Rehash_BSFixedString_uint(BSTScatterTableBase* aTable)
{
    unsigned int uioldsize = aTable->uiSize;
    BSTScatterTableEntry_BSFixedString_unsigned_int* poldTable = aTable->pTable;
    unsigned int newSize = uioldsize ? 2 * uioldsize : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSTScatterTableEntry_BSFixedString_unsigned_int* pNewTable =
        (BSTScatterTableEntry_BSFixedString_unsigned_int*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (unsigned __int64)newSize * 24, 0, false);

    aTable->uiSize = newSize;
    aTable->uiFree = newSize;
    aTable->pTable = pNewTable;
    aTable->uiLastFree = newSize;

    if (pNewTable != nullptr && newSize != 0)
    {
        BSTScatterTableEntry_BSFixedString_unsigned_int** pNext = &pNewTable->pNext;
        do
        {
            *pNext = nullptr;
            pNext += 3;
            --newSize;
        } while (newSize != 0);
    }

    if (poldTable != nullptr)
    {
        for (BSTScatterTableEntry_BSFixedString_unsigned_int* pentry = poldTable; uioldsize != 0; pentry += 1)
        {
            --uioldsize;
            if (pentry->pNext != nullptr)
            {
                unsigned int crc;
                BSCRC32_GenerateCRC_uint64(&crc, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSSystemFileStreamer(aTable, aTable->pTable, crc, pentry);
            }
        }

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_uint

// @f4 0x141b4c8f0  bssystem/BSSystemFileStreamer.cpp:1631
namespace ns_BSSystemFileStreamer_Streamer_ReleaseRequest {
extern unsigned char imp_SetEvent[];
__int64 BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer(__int64, __int64);

__int64 BSSystemFileStreamer_Streamer_ReleaseRequest(layout::BSSystemFileStreamer_Streamer* self, __int64 apReq)
{

    __int64 v1005;
    __int64 v1006;

    __int64 v1009;
    __int64 v1014;
    unsigned int uival;
    __int64 v1024;
    __int64 v1004;
    auto t1 = reinterpret_cast<__int64>(self->pControlRequestQueue);
    v1004 = (__int64)(t1);
    v1005 = (__int64)((__int64)(apReq));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(apReq))));
    __int64 v1007;
    v1007 = (__int64)(*(__int64*)((char*)(v1006) + 112));
    {
      __int64 v1008;
    v1008 = (__int64)(*(__int64*)((char*)(v1006) + 64));
    v1009 = (__int64)(v1004 + (__int64)1376768);
    v1014 = (__int64)BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer((__int64)(v1009), (__int64)(v1006));
    if (v1007 != (__int64)0) {
        uival = (unsigned int)(*(int*)((char*)(v1007)));
        {
              __int64& v1014_in1 = v1014;
              unsigned int& v1023_in1 = uival;
              __int64& v1007_in1 = v1007;
              v1014_in1 = (unsigned int)(v1023_in1 + (unsigned int)1);
              *(int*)((char*)(v1007_in1)) = (int)((unsigned int)(v1014_in1));
          }
    }
    if (v1008 != (__int64)0) {
        v1024 = (__int64)(*(__int64*)((char*)(v1008)));
        v1014 = (__int64)((__int64 (*)(__int64))((__int64)(*(__int64*)imp_SetEvent)))((__int64)(v1024));
    }
    }
    *(__int64*)((char*)(v1005)) = (__int64)((__int64)0);
    return (__int64)(v1014);
}
}   // namespace ns_BSSystemFileStreamer_Streamer_ReleaseRequest

// @f4 0x141b4c950  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_FileKey {
struct BSSystemFileStreamer_ControlRequest {
    uint64_t TRPrio_pLeft;
    uint64_t TRPrio_pRight;
    uint64_t TRPrio_ppRoot;
    uint64_t TRPrio_ParentAndBlack;
    BSSystemFileStreamer_ControlRequest* TRFile_pLeft;
    BSSystemFileStreamer_ControlRequest* TRFile_pRight;
    BSSystemFileStreamer_ControlRequest** TRFile_ppRoot;
    uintptr_t TRFile_ParentAndBlack;

    BSSystemFileStreamer_ControlRequest* GetParent() const {
        return reinterpret_cast<BSSystemFileStreamer_ControlRequest*>(TRFile_ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSSystemFileStreamer_ControlRequest* p) {
        TRFile_ParentAndBlack &= static_cast<uintptr_t>(1);
        TRFile_ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (TRFile_ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~TRFile_ParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            TRFile_ParentAndBlack |= 1;
        } else {
            TRFile_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = TRFile_ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        TRFile_ParentAndBlack = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer(BSSystemFileStreamer_ControlRequest** rootPtr, BSSystemFileStreamer_ControlRequest*& x, BSSystemFileStreamer_ControlRequest*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_2(BSSystemFileStreamer_ControlRequest** rootPtr, BSSystemFileStreamer_ControlRequest*& x, BSSystemFileStreamer_ControlRequest*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(BSSystemFileStreamer_ControlRequest* node) {
    bool isBlack = node->IsBlack();
    BSSystemFileStreamer_ControlRequest** rootPtr = node->TRFile_ppRoot;
    BSSystemFileStreamer_ControlRequest* x;
    BSSystemFileStreamer_ControlRequest* pparent;
    BSSystemFileStreamer_ControlRequest* y = node;
    BSSystemFileStreamer_ControlRequest* cx;
    BSSystemFileStreamer_ControlRequest* cp;

    BSSystemFileStreamer_ControlRequest* pleftChild = node->TRFile_pLeft;
    BSSystemFileStreamer_ControlRequest* right = 0;
    if (pleftChild == 0) {
        cx = node->TRFile_pRight;
        x = cx;
    } else {
        right = node->TRFile_pRight;
        if (right == 0) {
            cx = pleftChild;
            x = cx;
        } else {
            y = right;
            while (y->TRFile_pLeft != 0) {
                y = y->TRFile_pLeft;
            }
            cx = y->TRFile_pRight;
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
            if (node == cp->TRFile_pLeft) {
                cp->TRFile_pLeft = cx;
            } else {
                cp->TRFile_pRight = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        pleftChild->SetParent(y);
        y->TRFile_pLeft = pleftChild;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->TRFile_pLeft = cx;
            y->TRFile_pRight = right;
            right->SetParent(y);
        }
        BSSystemFileStreamer_ControlRequest* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->TRFile_pLeft) {
                nodeParent->TRFile_pLeft = y;
            } else {
                nodeParent->TRFile_pRight = y;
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
            if (cx == cp->TRFile_pLeft) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_2(rootPtr, x, pparent);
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
}   // namespace ns_BSTIntrusiveRBTree_Remove_FileKey

// @f4 0x141b4caf0  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_PrioAccess {
struct BSSystemFileStreamer_ControlRequest {
    BSSystemFileStreamer_ControlRequest* TRPrio_pLeft;
    BSSystemFileStreamer_ControlRequest* TRPrio_pRight;
    BSSystemFileStreamer_ControlRequest** TRPrio_ppRoot;
    uintptr_t TRPrio_ParentAndBlack;

    BSSystemFileStreamer_ControlRequest* GetParent() const {
        return reinterpret_cast<BSSystemFileStreamer_ControlRequest*>(TRPrio_ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSSystemFileStreamer_ControlRequest* p) {
        TRPrio_ParentAndBlack &= static_cast<uintptr_t>(1);
        TRPrio_ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (TRPrio_ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~TRPrio_ParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            TRPrio_ParentAndBlack |= 1;
        } else {
            TRPrio_ParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = TRPrio_ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        TRPrio_ParentAndBlack = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer(BSSystemFileStreamer_ControlRequest** rootPtr, BSSystemFileStreamer_ControlRequest*& x, BSSystemFileStreamer_ControlRequest*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer_2(BSSystemFileStreamer_ControlRequest** rootPtr, BSSystemFileStreamer_ControlRequest*& x, BSSystemFileStreamer_ControlRequest*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(BSSystemFileStreamer_ControlRequest* node) {
    bool isBlack = node->IsBlack();
    BSSystemFileStreamer_ControlRequest** rootPtr = node->TRPrio_ppRoot;
    BSSystemFileStreamer_ControlRequest* x;
    BSSystemFileStreamer_ControlRequest* pparent;
    BSSystemFileStreamer_ControlRequest* y = node;
    BSSystemFileStreamer_ControlRequest* cx;
    BSSystemFileStreamer_ControlRequest* cp;

    BSSystemFileStreamer_ControlRequest* pleftChild = node->TRPrio_pLeft;
    BSSystemFileStreamer_ControlRequest* right = 0;
    if (pleftChild == 0) {
        cx = node->TRPrio_pRight;
        x = cx;
    } else {
        right = node->TRPrio_pRight;
        if (right == 0) {
            cx = pleftChild;
            x = cx;
        } else {
            y = right;
            while (y->TRPrio_pLeft != 0) {
                y = y->TRPrio_pLeft;
            }
            cx = y->TRPrio_pRight;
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
            if (node == cp->TRPrio_pLeft) {
                cp->TRPrio_pLeft = cx;
            } else {
                cp->TRPrio_pRight = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        pleftChild->SetParent(y);
        y->TRPrio_pLeft = pleftChild;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->TRPrio_pLeft = cx;
            y->TRPrio_pRight = right;
            right->SetParent(y);
        }
        BSSystemFileStreamer_ControlRequest* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->TRPrio_pLeft) {
                nodeParent->TRPrio_pLeft = y;
            } else {
                nodeParent->TRPrio_pRight = y;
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
            if (cx == cp->TRPrio_pLeft) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_ControlRequest_uint64_BSSystemFileStreamer_2(rootPtr, x, pparent);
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
}   // namespace ns_BSTIntrusiveRBTree_Remove_PrioAccess

// @f4 0x141b4ccb0  bscore/bstintrusiverbtree.h:388
namespace ns_BSTIntrusiveRBTree_ReplaceTreeNode {
struct ControlRequest {
    char pad[0x20];
    ControlRequest* TRFile_pLeft;
    ControlRequest* TRFile_pRight;
    uint64_t pad30;
    uint64_t TRFile_ParentAndBlack;

    bool IsBlack() const { return (TRFile_ParentAndBlack & 1) != 0; }
    ControlRequest* GetParent() const { return (ControlRequest*)(TRFile_ParentAndBlack & ~(uint64_t)1); }
    void SetColor(bool black) {
        uint64_t v = TRFile_ParentAndBlack;
        if (black) v |= 1; else v &= ~(uint64_t)1;
        TRFile_ParentAndBlack = v;
    }
    void SetParent(ControlRequest* p) {
        uint64_t v = TRFile_ParentAndBlack & 1;
        TRFile_ParentAndBlack = v | (uint64_t)p;
    }
};

void BSTIntrusiveRBTree_ReplaceTreeNode(ControlRequest** arpTreeRoot, ControlRequest* apOldNode, ControlRequest* apNewNode) {
    apNewNode->SetColor(apOldNode->IsBlack());
    ControlRequest* pparent = apOldNode->GetParent();
    apNewNode->SetParent(pparent);
    if (!pparent) {
        *arpTreeRoot = apNewNode;
    } else if (pparent->TRFile_pLeft == apOldNode) {
        pparent->TRFile_pLeft = apNewNode;
    } else {
        pparent->TRFile_pRight = apNewNode;
    }
    ControlRequest* pleftChild = apOldNode->TRFile_pLeft;
    apNewNode->TRFile_pLeft = pleftChild;
    if (pleftChild) pleftChild->SetParent(apNewNode);
    ControlRequest* prightChild = apOldNode->TRFile_pRight;
    apNewNode->TRFile_pRight = prightChild;
    if (prightChild) prightChild->SetParent(apNewNode);
    apNewNode->pad30 = (uint64_t)arpTreeRoot;
}
}   // namespace ns_BSTIntrusiveRBTree_ReplaceTreeNode

// @f4 0x141b4cd30  bssystem/BSSystemFileStreamer.cpp:1139
namespace ns_BSSystemFileStreamer_Streamer_Request_AsyncParams {
struct AsyncParams;

struct Member8_Arg6
{
	char data[0x8];
};

struct Member10_Arg6
{
	char data[0x4];
};

struct Member18_Arg6
{
	char data[0x4];
};

struct AsyncParams
{
	unsigned __int64 pEventFlag;
	Member8_Arg6 uiRead;
	Member10_Arg6 uiSignal;
	unsigned int uiPriority;
	Member18_Arg6 uiSignalsToWait;
	unsigned char bCache;
};

void BSSystemFileStreamer_Streamer_Request_uint_bool_BSEventFlag(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, void*, void*, void*, unsigned char, unsigned __int64);

void BSSystemFileStreamer_Streamer_Request_AsyncParams(unsigned __int64 auiArg0, unsigned __int64 apFile, unsigned __int64 arID, unsigned __int64 apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, AsyncParams* arParams)
{
	BSSystemFileStreamer_Streamer_Request_uint_bool_BSEventFlag(auiArg0, apFile, arID, apBuffer, aSize, aOffset, arParams->uiPriority, &arParams->uiSignal, &arParams->uiSignalsToWait, &arParams->uiRead, (unsigned char)arParams->bCache, arParams->pEventFlag);
}
}   // namespace ns_BSSystemFileStreamer_Streamer_Request_AsyncParams

// @f4 0x141b4cda0  bssystem/BSSystemFileStreamer.cpp:1039
namespace ns_BSSystemFileStreamer_Streamer_Request_uint_bool_BSEventFlag {

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

namespace BSSystemFileStreamer
{
    struct ID
    {
        unsigned int uiID;
    };

    struct Entry
    {
        Entry* pLeft;
        Entry* pRight;
        unsigned __int64 uiPageNo;
        unsigned __int64 uiTotalBytes;
        Entry** ppTableSlot;
        void* pBuffer;
        void* pWaiting;
        unsigned __int64 uiFileVersion;
        Entry* pReloadRight;
        unsigned int uiID;
        volatile unsigned int uiBusy;
        long PinCtrl;
        unsigned int Referenced;
        unsigned int IsHot;
        uint8_t unknown054[4];
    };

    class Streamer
    {
    public:
        virtual ~Streamer();

        Entry* AcquirePinnedEntry(const ID& arID, unsigned __int64 aOffset, unsigned __int64 aFileVersion);
        bool Request(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
            unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int* apSignal, unsigned __int64* apRead,
            bool abCache, BSEventFlag* apEventFlag);
        bool Request(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
            unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int* apSignal,
            unsigned int& arSignalsToWait, unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag);

        uint8_t unknown008[0x30];
        BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;
        BSReadWriteLock FileVersionProtect;
    };
}

using namespace BSSystemFileStreamer;

// src: PC_PDB_2019 0x141b4cda0
bool Streamer::Request(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
    unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int* apSignal, unsigned int& arSignalsToWait,
    unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag)
{
    bool bResult = true;
    if (abCache) {
        unsigned __int64 uibytesCopied = 0;
        if (aSize) {
            unsigned int uiID = arID.uiID;
            unsigned __int64 uioffset = aOffset;
            unsigned __int64 uipageOffset = static_cast<unsigned __int16>(aOffset);
            unsigned __int64 uiRemaining = aSize;
            unsigned __int64 uiChunkSize = aSize;
            if (0x10000 - uipageOffset < aSize) {
                uiChunkSize = 0x10000 - uipageOffset;
            }
            unsigned __int64 uiFileVersion;
            {
                BSAutoReadLock autoLock(&FileVersionProtect);
                uiFileVersion = FileVersionA[uiID];
            }
            char* pBufferCursor = static_cast<char*>(apBuffer);
            do {
                Entry* pEntry = AcquirePinnedEntry(arID, uioffset, uiFileVersion);
                if (pEntry) {
                    unsigned __int64 uiAvailable = uipageOffset < pEntry->uiTotalBytes ? pEntry->uiTotalBytes - uipageOffset : 0;
                    unsigned __int64 uitocopy = uiChunkSize < uiAvailable ? uiChunkSize : uiAvailable;
                    if (uitocopy) {
                        memcpy_s(pBufferCursor, uitocopy, static_cast<char*>(pEntry->pBuffer) + uipageOffset, uitocopy);
                        uibytesCopied += uitocopy;
                        uiRemaining -= uitocopy;
                        uioffset += uitocopy;
                        pBufferCursor += uitocopy;
                        uiChunkSize = uiRemaining > 0x10000 ? 0x10000 : uiRemaining;
                        uipageOffset = 0;
                    }
                    if (!uitocopy || (pEntry->uiTotalBytes < 0x10000 && uitocopy == uiAvailable)) {
                        uiRemaining = 0;
                    }
                    _InterlockedDecrement(&pEntry->PinCtrl);
                } else {
                    bResult = Request(apFile, arID, pBufferCursor, uiChunkSize, uioffset, aPriority, apSignal, apRead, abCache, apEventFlag);
                    if (bResult) {
                        uiRemaining -= uiChunkSize;
                        uioffset += uiChunkSize;
                        pBufferCursor += uiChunkSize;
                        uiChunkSize = uiRemaining;
                        if (uiRemaining > 0x10000) {
                            uiChunkSize = 0x10000;
                        }
                        uipageOffset = 0;
                        ++arSignalsToWait;
                    }
                }
            } while (uiRemaining && bResult);
        }
        if (apRead) {
            _InterlockedExchangeAdd64(reinterpret_cast<__int64*>(apRead), static_cast<__int64>(uibytesCopied));
        }
        return bResult;
    }
    bool bPhysicalResult = Request(apFile, arID, apBuffer, aSize, aOffset, aPriority, apSignal, apRead, false, apEventFlag);
    arSignalsToWait += static_cast<unsigned char>(bPhysicalResult);
    return bPhysicalResult;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_Request_uint_bool_BSEventFlag

// @f4 0x141b4d070  bssystem/BSSystemFileStreamer.cpp:884
namespace ns_BSSystemFileStreamer_Streamer_Request_uint_bool_BSEventFlag_2 {
// Real name: BSSystemFileStreamer::Streamer::Request  // src: PDB 1.10.155

struct BSSystemFile;
struct BSEventFlag;

// src: PDB 1.10.155 - request ID carried by callers.
struct ID
{
    unsigned int uiID;
};

// src: PDB 1.10.155 - BSSystemFileStreamer::ControlRequest.
struct ControlRequest
{
    char pad00[0x40];
    BSEventFlag* pEventFlag;            // 0x40
    unsigned __int64 uiSize;            // 0x48
    unsigned __int64 uiOffset;          // 0x50
    ControlRequest* pLeft;              // 0x58
    ControlRequest* pRight;             // 0x60
    const BSSystemFile* pFile;          // 0x68
    volatile unsigned int* puiSignal;   // 0x70
    unsigned __int64* puiRead;          // 0x78
    void* pDest;                        // 0x80
    unsigned int uiID;                  // 0x88
    unsigned int uiPriority;            // 0x8c
    char pad90[4];
    bool bCache;                        // 0x94
};

// The two lock-free queues live inside one allocation, far apart.
struct ControlRequestQueue
{
    char reserved[0x130000];
    char Queued[0x20200];   // 0x130000
    char freeArea[0x100];   // 0x150200
};

// src: PDB 1.10.155 - BSSystemFileStreamer::Streamer.
struct Streamer
{
    char pad00[0x118];
    void* hEvent;                       // 0x118 ControlHasWork.hEvent
    char pad01[0xb8];
    ControlRequestQueue* pControlRequestQueue;  // 0x1d8
};

extern "C" {
    __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

    // src: PDB 1.10.155 - PtrMultiProdCons<ControlRequest,16384,0>::Next / Add.
    ControlRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemFileStreamer(void* queue);
    void __fastcall BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer(void* queue, ControlRequest* request);
}

extern "C" char __fastcall BSSystemFileStreamer_Streamer_Request_uint_bool_BSEventFlag_2(Streamer* pStreamer,
                                         const BSSystemFile* apFile,
                                         const ID* arID,
                                         void* apBuffer,
                                         unsigned __int64 aSize,
                                         unsigned __int64 aOffset,
                                         unsigned int aPriority,
                                         volatile unsigned int* apSignal,
                                         unsigned __int64* apRead,
                                         bool abCache,
                                         BSEventFlag* apEventFlag)
{
    bool bcancache = arID->uiID != 0xFFFFFFFF;
    if (!bcancache && apBuffer == nullptr)
        return 0;

    unsigned int retries = 0;
    ControlRequest* preq = BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemFileStreamer(&pStreamer->pControlRequestQueue->freeArea);
    if (preq == nullptr)
    {
        SetEvent(pStreamer->hEvent);
        do
        {
            if (retries < 10000)
            {
                ++retries;
                Sleep(0);
            }
            else
                Sleep(1);
            preq = BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemFileStreamer(&pStreamer->pControlRequestQueue->freeArea);
        } while (preq == nullptr);
    }

    preq->pFile = apFile;
    preq->pEventFlag = apEventFlag;
    preq->pDest = apBuffer;
    preq->uiSize = aSize;
    preq->uiOffset = aOffset;
    preq->puiSignal = apSignal;
    preq->puiRead = apRead;
    preq->uiPriority = aPriority;
    unsigned int id = arID->uiID;
    preq->pRight = nullptr;
    preq->pLeft = nullptr;
    preq->uiID = id;
    preq->bCache = bcancache && abCache;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer(&pStreamer->pControlRequestQueue->Queued, preq);
    return 1;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_Request_uint_bool_BSEventFlag_2

// @f4 0x141b4d1c0  bssystem/BSSystemFileStreamer.cpp:942
namespace ns_BSSystemFileStreamer_Streamer_RequestAt {
class BSTDefaultScatterTable;

// Only the size (48 bytes) is known here.
template<class Key, class Value, class Table>
class BSTHashMap {
public:
    unsigned __int64 uiUnknown00;
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
};


class BSCriticalSection {
public:
    CRITICAL_SECTION Section;   // guess: wraps a Windows critical section (40 bytes)
};


namespace BSTLocklessQueue {
    // Ring of N item pointers; each index field sits on its own 128-byte line.
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        void Add(T* apItem);
        T* Next();

        T* QueueA[N];
        __declspec(align(128)) volatile unsigned int uiQueueStart;   // meaning unknown
        __declspec(align(128)) volatile unsigned int uiQueueFetched;   // meaning unknown
        __declspec(align(128)) volatile unsigned int uiQueueEnd;   // meaning unknown
        __declspec(align(128)) unsigned int uiQueueAlloced;             // meaning unknown
    };

    // N preallocated objects with a queue of used and a queue of free object pointers.
    template<class T, unsigned int N, unsigned int M> class ObjMultiProdCons {
    public:
        T ObjectA[N];
        PtrMultiProdCons<T, 2 * N, M> Queued;   // guess: filled by Add, read by the control thread
        PtrMultiProdCons<T, 2 * N, M> Free;   // guess: source of new requests
    };
}

namespace BSSystemFileStreamer {
    struct ID {
        unsigned int uiID;
    };

    struct Entry;
    struct ControlRequest;

    namespace ControlRequestTree {
        // Tree link of a request; not used here.
        struct Node {
            void* pUnknown00;          // meaning unknown
            void* pUnknown08;          // meaning unknown
            void* pUnknown10;          // meaning unknown
            unsigned __int64 uiUnknown18;   // meaning unknown
        };
    }

    struct ControlRequest {
        ControlRequestTree::Node TRPrio;
        ControlRequestTree::Node TRFile;
        BSEventFlag* pEventFlag;
        unsigned __int64 uiSize;
        unsigned __int64 uiOffset;
        ControlRequest* pLeft;
        ControlRequest* pRight;
        const BSSystemFile* pFile;
        volatile unsigned int* puiSignal;
        unsigned __int64* puiRead;
        void* pDest;
        unsigned int uiID;
        unsigned int uiPriority;
        unsigned int ArrivalID;
        bool bCache;
        bool bFileTreeNode;
    };

    class Streamer : public BSTSingletonImplicit<Streamer> {
    public:
        // Thread members: only their size (96 bytes) is known here.
        class ControlThread {
        public:
            void* pUnknown00;   // meaning unknown (likely a vtable)
            unsigned __int64 uiUnknown08;
            unsigned __int64 uiUnknown10;
            unsigned __int64 uiUnknown18;
            unsigned __int64 uiUnknown20;
            unsigned __int64 uiUnknown28;
            unsigned __int64 uiUnknown30;
            unsigned __int64 uiUnknown38;
            unsigned __int64 uiUnknown40;
            unsigned __int64 uiUnknown48;
            unsigned __int64 uiUnknown50;
            unsigned __int64 uiUnknown58;
        };

        class PhysicalReadThread {
        public:
            void* pUnknown00;   // meaning unknown (likely a vtable)
            unsigned __int64 uiUnknown08;
            unsigned __int64 uiUnknown10;
            unsigned __int64 uiUnknown18;
            unsigned __int64 uiUnknown20;
            unsigned __int64 uiUnknown28;
            unsigned __int64 uiUnknown30;
            unsigned __int64 uiUnknown38;
            unsigned __int64 uiUnknown40;
            unsigned __int64 uiUnknown48;
            unsigned __int64 uiUnknown50;
            unsigned __int64 uiUnknown58;
        };

        bool Request(const BSSystemFile* apFile, const ID& arID, void* apDest, unsigned __int64 aSize,
                     unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int* apuiSignal,
                     unsigned __int64* apuiRead, bool abCache, BSEventFlag* apEventFlag);
        bool RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize,
                       unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag);

        virtual ~Streamer();   // guess: the only virtual is not used here

        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> RegisteredPaths;
        BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;
        BSReadWriteLock FileVersionProtect;
        ControlThread Control;
        PhysicalReadThread PhysicalRead;
        BSEventFlag ControlHasWork;
        BSEventFlag PhysicalHasWork;
        BSEventFlag ControlEndPhase;
        BSCriticalSection RegisterProtect;
        BSCriticalSection EnableProtect;
        BSCriticalSection SignalWaitLock;
        unsigned __int64 ServicedFromCache;
        unsigned __int64 Misses;
        unsigned __int64 PinHits;            // BSTAtomicValue<unsigned __int64>
        unsigned __int64 PinMisses;          // BSTAtomicValue<unsigned __int64>
        volatile unsigned __int64 uiUncacheRequestID;
        volatile unsigned __int64 uiUncachedHandledID;
        BSTLocklessQueue::ObjMultiProdCons<ControlRequest, 8192, 0>* pControlRequestQueue;
        void* pPhysicalRequestQueue;         // lockless queue, not used here
        void* pCompletedPhysicalQueue;       // lockless queue, not used here
        Entry* Entries;
        Entry** CacheTable;
        Entry* pAlloc;
        Entry* pAllocEnd;
        Entry* pTombstone;
        Entry** ppTombstoneSlot;
        Entry* pOldestEntry;
        Entry* pOldestHot;
        void* pPageMemAddr;
        char* pPageMemAlloc;
        char* pPageMemEnd;
        ControlRequest* pActiveControl;
        ControlRequest* pPrioTree;
        ControlRequest* pLowestPrio;
        ControlRequest* pFileTree;
        unsigned int uiCurrentID;
        unsigned int ThreadEventTls;
        unsigned int HotEntryCount;
        volatile bool bRun;
        volatile bool bEnabled;
        volatile bool bSignaledForWait;
    };
}

// Defined earlier in the same source file, so the compiler inlines it into RequestAt.
// src: PC_PDB_2019 0x141b4d070
inline bool BSSystemFileStreamer::Streamer::Request(const BSSystemFile* apFile, const ID& arID, void* apDest,
                                                    unsigned __int64 aSize, unsigned __int64 aOffset,
                                                    unsigned int aPriority, volatile unsigned int* apuiSignal,
                                                    unsigned __int64* apuiRead, bool abCache, BSEventFlag* apEventFlag)
{
    bool bValidID = arID.uiID != (unsigned int)-1;
    if (!bValidID && !apDest)
        return false;

    unsigned int uiSpins = 0;
    ControlRequest* pRequest = pControlRequestQueue->Free.Next();
    if (!pRequest) {
        // Wake the control thread, then back off until a request frees up.
        SetEvent(ControlHasWork.hEvent);
        do {
            if (uiSpins < 10000) {
                ++uiSpins;
                Sleep(0);
            } else {
                Sleep(1);
            }
            pRequest = pControlRequestQueue->Free.Next();
        } while (!pRequest);
    }
    pRequest->pFile = apFile;
    pRequest->pEventFlag = apEventFlag;
    pRequest->uiSize = aSize;
    pRequest->uiOffset = aOffset;
    pRequest->puiSignal = apuiSignal;
    pRequest->puiRead = apuiRead;
    pRequest->pDest = apDest;
    pRequest->uiPriority = aPriority;
    pRequest->uiID = arID.uiID;
    pRequest->pRight = 0;
    pRequest->pLeft = 0;
    pRequest->bCache = bValidID && abCache;
    pControlRequestQueue->Queued.Add(pRequest);
    return true;
}

// src: PC_PDB_2019 0x141b4d1c0
bool BSSystemFileStreamer::Streamer::RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize,
                                               unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag)
{
    // Split the range into 64 KB aligned blocks and queue one cached request per block.
    unsigned __int64 uiStart = aOffset & ~0xFFFFull;
    unsigned __int64 total = ((aOffset + aSize + 0xFFFF) & ~0xFFFFull) - uiStart;
    unsigned __int64 remain = total;
    while (remain) {
        Request(apFile, arID, 0, 0x10000, uiStart, aPriority, 0, 0, true, apEventFlag);
        uiStart += 0x10000;
        remain -= 0x10000;
    }
    return remain < total;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_RequestAt

// @f4 0x141b4d330  bssystem/BSSystemFileStreamer.cpp:1204
namespace ns_BSSystemFileStreamer_Streamer_RequestUncache {
// src: PC_PDB_2019 0x141b4d330

// Private stand-in until include/ has the system file streamer's types (Q5).
class BSEventFlag
{
public:
    HANDLE m_Handle;    // 0x00
};

class BSSystemFileStreamer
{
public:
    class Streamer
    {
    public:
        void RequestUncache(bool abBlock);

        uint8_t m_Prefix[0x118];                    // 0x000: vtable, registered paths, file versions, threads
        BSEventFlag ControlHasWork;                 // 0x118
        uint8_t m_StreamState[0x1c8 - 0x120];       // 0x120: the remaining thread state up to the request ids
        volatile __int64 uiUncacheRequestID;        // 0x1c8
        volatile uint64_t uiUncachedHandledID;      // 0x1d0
        uint8_t m_CacheState[0x274 - 0x1d8];        // 0x1d8: queue pointers and cache bookkeeping
        volatile bool bRun;                         // 0x274
        volatile bool bEnabled;                     // 0x275
        volatile bool bSignaledForWait;             // 0x276
    };
};

void BSSystemFileStreamer::Streamer::RequestUncache(bool abBlock)
{
    if (!bEnabled)
        return;

    uint32_t uiSpin = 0;
    uint64_t uirequestID = (uint64_t)_InterlockedIncrement64(&uiUncacheRequestID);

    SetEvent(ControlHasWork.m_Handle);

    if (abBlock)
    {
        while (uirequestID > uiUncachedHandledID)
        {
            if (uiSpin < 10000)
            {
                ++uiSpin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
    }
}
}   // namespace ns_BSSystemFileStreamer_Streamer_RequestUncache

// @f4 0x141b4d3c0  bssystem/BSSystemFileStreamer.cpp:1896
namespace ns_BSSystemFileStreamer_Streamer_RunControl {
extern "C" {
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void *, unsigned long, int);
__declspec(dllimport) int __stdcall ResetEvent(void *);
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) int __stdcall VirtualFree(void *, size_t, unsigned long);
}
struct BSEventFlag {
  void *hEvent;
};
namespace BSSystemFileStreamer {
struct ControlRequest {
  char TRPrio[32], TRFile[32];
  BSEventFlag *pEventFlag;
  uint64_t uiSize, uiOffset;
  ControlRequest *pLeft, *pRight;
  const BSSystemFile *pFile;
  volatile unsigned *puiSignal;
  uint64_t *puiRead;
  void *pDest;
  unsigned uiID, uiPriority, ArrivalID;
  bool bCache, bFileTreeNode;
  bool isPreload() const {
    return !puiSignal && !puiRead && !pDest;
  }
};
struct Entry {
  Entry *pLeft, *pRight;
  uint64_t uiPageNo, uiTotalBytes;
  Entry **ppTableSlot;
  void *pBuffer;
  ControlRequest *pWaiting;
  uint64_t uiFileVersion;
  Entry *pReloadRight;
  unsigned uiID;
  volatile unsigned uiBusy;
  volatile long PinCtrl, Referenced;
  unsigned IsHot;
};
struct PhysicalRequest {
  uint64_t uiOffset;
  const BSSystemFile *pFile;
  Entry *pEntry;
  ControlRequest *pReq;
  unsigned uiID;
};
} // namespace BSSystemFileStreamer
namespace BSTLocklessQueue {
template <class T, unsigned Capacity> struct PtrSingleProdCons {
  T *QueueA[Capacity];
  char slotsIsolation[128 - sizeof(T *) * Capacity];
  volatile unsigned uiQueueStart;
  char startIsolation[124];
  volatile unsigned uiQueueEnd;
  char endIsolation[124];
  __forceinline T *Next() {
    if (uiQueueStart == uiQueueEnd)
      return 0;
    T *element = QueueA[uiQueueStart];
    uiQueueStart = (uiQueueStart + 1) & (Capacity - 1);
    _mm_mfence();
    return element;
  }
  __forceinline bool full() const {
    return ((uiQueueEnd + 1) & (Capacity - 1)) == (uiQueueStart & (Capacity - 1));
  }
  struct Backoff {
    unsigned spin;
    Backoff() : spin(0) {}
    __forceinline void pause() {
      if (spin < 10000) {
        ++spin;
        Sleep(0);
      } else
        Sleep(1);
    }
  };
  __forceinline void Add(T *item) {
    Backoff backoff;
    while (full()) {
      backoff.pause();
    }
    QueueA[uiQueueEnd] = item;
    _mm_mfence();
    uiQueueEnd = (uiQueueEnd + 1) & (Capacity - 1);
  }
};

template <class T, unsigned N, unsigned Flags> struct PtrMultiProdCons {
  T *QueueA[N];
  char positions[0x200];
  T *Next();
  void Add(T *);
};
} // namespace BSTLocklessQueue
namespace BSSystemFileStreamer {
typedef BSTLocklessQueue::PtrMultiProdCons<ControlRequest, 16384, 0> ControlRing;
struct ControlQueue {
  ControlRequest ObjectA[8192];
  ControlRing Queued, Free;
};
struct PhysicalQueue {
  PhysicalRequest ObjectA[4];
  char isolation[0x100 - sizeof(PhysicalRequest) * 4];
  BSTLocklessQueue::PtrSingleProdCons<PhysicalRequest, 8> Queued, Free;
};

class Streamer;

struct ReadPoll {
  Streamer *__this;
  unsigned &cachedBusyCount;
  Entry *&preloadQueueHead;
  Entry **&ppreloadQueueTail;
};
// The polling call takes the address of the captured queue state.
extern void BSSystemFileStreamer_lambda_1892d44c_operator_call(ReadPoll *);
class Streamer {
public:
  char registrationAndThreads[0x118];
  BSEventFlag ControlHasWork, PhysicalHasWork, ControlEndPhase;
  char sections[0x78];
  uint64_t ServicedFromCache, Misses, PinHits, PinMisses;
  volatile uint64_t uiUncacheRequestID, uiUncachedHandledID;
  ControlQueue *pControlRequestQueue;
  PhysicalQueue *pPhysicalRequestQueue;
  void *pCompletedPhysicalQueue;
  Entry *Entries;
  Entry **CacheTable;
  Entry *pAlloc, *pAllocEnd, *pTombstone;
  Entry **ppTombstoneSlot;
  Entry *pOldestEntry, *pOldestHot;
  void *pPageMemAddr;
  char *pPageMemAlloc, *pPageMemEnd;
  ControlRequest *pActiveControl, *pPrioTree, *pLowestPrio, *pFileTree;
  unsigned uiCurrentID, ThreadEventTls, HotEntryCount;
  volatile bool bRun, bEnabled, bSignaledForWait;

private:
  void Schedule(ControlRequest *);
  ControlRequest *FindBestRequest(unsigned, uint64_t);
  Entry **FindSlot(unsigned, uint64_t);
  ControlRequest *Unschedule(ControlRequest *);
  bool UpdateEntryFileVersion(Entry *);
  unsigned ServiceRequestsFromCache(Entry *);
  Entry *GetEntry(unsigned, uint64_t, Entry **);

public:
  void RunControl();

private:
  __forceinline void issue(PhysicalRequest *&p) {
    pPhysicalRequestQueue->Queued.Add(p);
    p = 0;
    SetEvent(PhysicalHasWork.hEvent);
  }
  __forceinline void release(ControlRequest *r) {
    pControlRequestQueue->Free.Add(r);
  }
  __forceinline void insert(Entry *&oldest, Entry *e) {
    if (oldest) {
      e->pRight = oldest;
      e->pLeft = oldest->pLeft;
      oldest->pLeft->pRight = e;
      oldest->pLeft = e;
    } else {
      e->pRight = e;
      e->pLeft = e;
      oldest = e;
    }
  }
  __forceinline void discard(Entry *e) {
    *e->ppTableSlot = pTombstone;
    _InterlockedExchange(&e->Referenced, 0);
    e->IsHot = 0;
    if (!e->uiTotalBytes) {
      ++HotEntryCount;
      if (pOldestHot) {
        e->pRight = pOldestHot;
        e->pLeft = pOldestHot->pLeft;
        pOldestHot->pLeft->pRight = e;
        pOldestHot->pLeft = e;
        if (!e->uiTotalBytes)
          pOldestHot = e;
      } else {
        e->pRight = e;
        e->pLeft = e;
        pOldestHot = e;
      }
      e->IsHot = 1;
    } else
      insert(pOldestEntry, e);
    e->Referenced = 0;
    e->uiBusy = 0;
  }
};
// src: PC_PDB_2019 0x141b4d3c0
void Streamer::RunControl() {
  Entry *preloadQueueHead = 0;
  Entry **ppreloadQueueTail = &preloadQueueHead;
  unsigned cachedBusyCount = 0;
  unsigned arrivalID = 0;
  ReadPoll pollReads = {this, cachedBusyCount, preloadQueueHead, ppreloadQueueTail};
  PhysicalRequest *pphys = 0;
  uint64_t lastOffset = ~uint64_t(0);
  unsigned lastID = ~0u, waitTimeout = ~0u;
  while (bRun || cachedBusyCount) {
    WaitForSingleObjectEx(ControlHasWork.hEvent, waitTimeout, 0);
    ResetEvent(ControlEndPhase.hEvent);
    do {
      BSSystemFileStreamer_lambda_1892d44c_operator_call(&pollReads);
      while (ControlRequest *req = pControlRequestQueue->Queued.Next()) {
        req->ArrivalID = arrivalID++;
        Schedule(req);
      }
      ControlRequest *req = FindBestRequest(lastID, lastOffset);
      if (req) {
        if (req->bCache) {
          bool bprefetchOnly = req->isPreload();
          uint64_t uipage = req->uiOffset >> 16;
          Entry **pptableSlot = FindSlot(req->uiID, uipage);
          Entry *pentry = *pptableSlot;
          if (pentry && pentry != pTombstone) {
            Unschedule(req);
            if (!bprefetchOnly) {
              req->pRight = pentry->pWaiting;
              pentry->pWaiting = req;
            }
            if (!pentry->uiBusy) {
              if (UpdateEntryFileVersion(pentry)) {
                *ppreloadQueueTail = pentry;
                ppreloadQueueTail = &pentry->pReloadRight;
                *ppreloadQueueTail = 0;
                pentry->uiBusy = 1;
              } else {
                ServiceRequestsFromCache(pentry);
                if (pentry->uiTotalBytes)
                  _InterlockedIncrement(&pentry->Referenced);
                else
                  _InterlockedExchange(&pentry->Referenced, 0);
              }
            } else if (!bprefetchOnly)
              _InterlockedIncrement(&pentry->Referenced);
            if (bprefetchOnly)
              release(req);
          } else {
            if (!pphys)
              pphys = pPhysicalRequestQueue->Free.Next();
            if (pphys && (pentry = GetEntry(req->uiID, uipage, pptableSlot)) != 0) {
              Unschedule(req);
              req->pRight = 0;
              pentry->pWaiting = bprefetchOnly ? 0 : req;
              ++cachedBusyCount;
              ++Misses;
              pphys->pFile = req->pFile;
              pphys->uiOffset = uipage << 16;
              lastOffset = pphys->uiOffset;
              pphys->pEntry = pentry;
              pphys->pReq = 0;
              pphys->uiID = req->uiID;
              lastID = pphys->uiID;
              if (bprefetchOnly)
                release(req);
              issue(pphys);
            }
          }
        } else {
          if (!pphys)
            pphys = pPhysicalRequestQueue->Free.Next();
          if (pphys) {
            Unschedule(req);
            if (req->pDest) {
              pphys->pFile = req->pFile;
              pphys->uiOffset = lastOffset = req->uiOffset;
              pphys->pEntry = 0;
              pphys->pReq = req;
              pphys->uiID = req->uiID;
              lastID = pphys->uiID;
              issue(pphys);
            } else {
              auto signal = req->puiSignal;
              BSEventFlag *event = req->pEventFlag;
              release(req);
              if (signal) {
                unsigned completed = *signal;
                *signal = completed + 1;
              }
              if (event)
                SetEvent(event->hEvent);
            }
          }
        }
      }
      if (preloadQueueHead) {
        if (!pphys)
          pphys = pPhysicalRequestQueue->Free.Next();
        if (pphys) {
          Entry *pentry = preloadQueueHead;
          ControlRequest *first = pentry->pWaiting;
          if (first) {
            pphys->pFile = first->pFile;
            pphys->uiOffset = pentry->uiPageNo << 16;
            pphys->pReq = 0;
            pphys->pEntry = pentry;
            pphys->uiID = first->uiID;
            ++cachedBusyCount;
            pPhysicalRequestQueue->Queued.Add(pphys);
            SetEvent(PhysicalHasWork.hEvent);
            pphys = 0;
          } else
            discard(pentry);
          preloadQueueHead = pentry->pReloadRight;
          pentry->pReloadRight = 0;
          if (!preloadQueueHead)
            ppreloadQueueTail = &preloadQueueHead;
        }
      }
    } while (bRun && (pLowestPrio || preloadQueueHead) && !pActiveControl);
    if (cachedBusyCount)
      BSSystemFileStreamer_lambda_1892d44c_operator_call(&pollReads);
    bSignaledForWait = false;
    if (!pLowestPrio && !cachedBusyCount) {
      SetEvent(ControlEndPhase.hEvent);
      arrivalID = 0;
      waitTimeout = ~0u;
      uint64_t handled = uiUncachedHandledID;
      if (handled < uiUncacheRequestID) {
        memset(CacheTable, 0, 0x4000 * sizeof(Entry *));
        pAlloc = Entries;
        pAllocEnd = Entries + 8192;
        pTombstone = pAllocEnd;
        pOldestEntry = 0;
        pOldestHot = 0;
        HotEntryCount = 0;
        VirtualFree(pPageMemAddr, 0x20000000, 0x4000);
        pPageMemAlloc = (char *)pPageMemAddr;
        for (uint64_t uicurr = uiUncachedHandledID + 1; uicurr <= uiUncacheRequestID; ++uicurr)
          uiUncachedHandledID = uicurr;
      }
    } else
      waitTimeout = 2;
  }
}
} // namespace BSSystemFileStreamer
}   // namespace ns_BSSystemFileStreamer_Streamer_RunControl

// @f4 0x141b4dc30  bssystem/BSSystemFileStreamer.cpp:2485
namespace ns_BSSystemFileStreamer_Streamer_RunPhysicalRead {
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(void *, unsigned long, int);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);

struct Entry {
  char header[0x18];
  unsigned __int64 uiTotalBytes;
  void *ppTableSlot;
  void *pBuffer;
  char rangeState[0x1c];
  unsigned uiBusy;
};
typedef volatile unsigned CompletionTag;
struct ControlRequest {
  char header[0x40];
  void **pEventFlag;
  unsigned __int64 uiSize;
  char readState[0x20];
  CompletionTag *puiSignal;
  volatile __int64 *puiRead;
  void *pDest;
};
struct BSSystemFile {
  unsigned uiFlags;
};
struct PhysicalRequest {
  void *uiOffset;
  BSSystemFile *pFile;
  Entry *pEntry;
  ControlRequest *pReq;
};
struct BSTLocklessQueue_PtrSingleProdCons {
  PhysicalRequest *QueueA[8];
  char producerSpace[0x40];
  volatile unsigned uiQueueStart;
  char readerSpace[0x7c];
  volatile unsigned uiQueueEnd;
  char writerSpace[0x7c];
  PhysicalRequest *pop() {
    PhysicalRequest *item;
    if (uiQueueStart == uiQueueEnd)
      item = 0;
    else {
      item = QueueA[uiQueueStart];
      uiQueueStart = (uiQueueStart + 1) & 7;
      _mm_mfence();
    }
    return item;
  }
  void push(PhysicalRequest *item) {
    unsigned spins = 0;
    while (((uiQueueEnd + 1) & 7) == (uiQueueStart & 7)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else
        Sleep(1);
    }
    QueueA[uiQueueEnd] = item;
    // Publish the slot before advancing the producer index.
    _mm_mfence();
    uiQueueEnd = (uiQueueEnd + 1) & 7;
  }
};
struct BSTLocklessQueue_ObjSingleProdCons {
  char header[0x100];
  BSTLocklessQueue_PtrSingleProdCons Queued, Free;
};
struct BSTLocklessQueue_ObjMultiProdCons {
  char poolState[0x150200];
  unsigned char Free[0x20200];
};
struct Streamer {
  char threadState[0x118];
  void *ControlHasWork;
  void *PhysicalHasWork;
  char cacheState[0xb0];
  BSTLocklessQueue_ObjMultiProdCons *pControlRequestQueue;
  BSTLocklessQueue_ObjSingleProdCons *pPhysicalRequestQueue;
  void *pCompletedPhysicalQueue;
  char workerState[0x84];
  volatile bool bRun;
    void RunPhysicalRead();
};
extern unsigned BSSystemFile_DoReadAt(BSSystemFile *, void *, unsigned __int64, void *,
                              unsigned __int64 *);
extern void BSTLocklessQueue_PtrSingleProdCons_BSSystemFileStreamer_Entry_8192_Add(void *, Entry *);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer(void *, ControlRequest *);
void Streamer::RunPhysicalRead() {
  while (bRun) {
    WaitForSingleObjectEx(PhysicalHasWork, ~0UL, 1);
    unsigned completedReads = 0;
    for (PhysicalRequest *entry = pPhysicalRequestQueue->Queued.pop(); entry;
         entry = pPhysicalRequestQueue->Queued.pop()) {
      Entry *chunk = entry->pEntry;
      void *stream = entry->uiOffset;
      ControlRequest *preadReq = entry->pReq;
      BSSystemFile *pfile = entry->pFile;
      entry->pEntry = 0;
      pPhysicalRequestQueue->Free.push(entry);
      if (chunk) {
        unsigned ec = BSSystemFile_DoReadAt(pfile, chunk->pBuffer, 0x10000, stream,
                                        &chunk->uiTotalBytes);
        pfile->uiFlags &= 0x80000000;
        pfile->uiFlags |= ec;
        chunk->uiBusy = 0;
        BSTLocklessQueue_PtrSingleProdCons_BSSystemFileStreamer_Entry_8192_Add(pCompletedPhysicalQueue, chunk);
      } else {
        unsigned __int64 uiread = 0;
        unsigned ec = BSSystemFile_DoReadAt(pfile, preadReq->pDest, preadReq->uiSize,
                                        stream, &uiread);
        pfile->uiFlags &= 0x80000000;
        pfile->uiFlags |= ec;
        if (preadReq->puiRead)
          _InterlockedExchangeAdd64(preadReq->puiRead, uiread);
        CompletionTag *count = preadReq->puiSignal;
        void **event = preadReq->pEventFlag;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer(pControlRequestQueue->Free, preadReq);
        if (count) {
          const unsigned nextTag = *count + 1;
          *count = nextTag;
        }
        if (event)
          SetEvent(*event);
      }
      if (++completedReads >= 16) {
        SetEvent(ControlHasWork);
        completedReads = 0;
      }
    }
    if (completedReads)
      SetEvent(ControlHasWork);
  }
}
}   // namespace ns_BSSystemFileStreamer_Streamer_RunPhysicalRead

// @f4 0x141b4def0  bssystem/BSSystemFileStreamer.cpp:1537
namespace ns_BSSystemFileStreamer_Streamer_Schedule {
namespace BSSystemFileStreamer {

struct ControlRequest // src: PDB 1.10.155
{
    char pad00[0x58];
    ControlRequest* pLeft;   // 0x58
    ControlRequest* pRight;  // 0x60
    char pad68[0x24];
    unsigned int uiPriority; // 0x8c
    unsigned int ArrivalID;  // 0x90
    char pad94[1];
    bool bFileTreeNode;      // 0x95
    char pad96[2];
};

struct Streamer // src: PDB 1.10.155
{
    char pad00[0x250];
    ControlRequest* pPrioTree;   // 0x250
    ControlRequest* pLowestPrio; // 0x258
    ControlRequest* pFileTree;   // 0x260
    char pad268[0x10];

    void Schedule(ControlRequest* apReq); // src: PC_PDB_2019 0x141b4def0
};

} // namespace BSSystemFileStreamer

extern "C" {
void BSTIntrusiveRBTree_Insert_FileKey(BSSystemFileStreamer::ControlRequest*& root,
                   BSSystemFileStreamer::ControlRequest* node,
                   BSSystemFileStreamer::ControlRequest*& out);
void BSTIntrusiveRBTree_Insert_PrioAccess(BSSystemFileStreamer::ControlRequest*& root,
                   BSSystemFileStreamer::ControlRequest* node,
                   BSSystemFileStreamer::ControlRequest*& out);
void BSTIntrusiveRBTree_ReplaceTreeNode(BSSystemFileStreamer::ControlRequest*& root,
                   BSSystemFileStreamer::ControlRequest* oldNode,
                   BSSystemFileStreamer::ControlRequest* newNode);
}

void BSSystemFileStreamer::Streamer::Schedule(ControlRequest* apReq)
{
    ControlRequest* pcurr = apReq;
    BSTIntrusiveRBTree_Insert_FileKey(pFileTree, apReq, pcurr);

    ControlRequest* pNeighbor = pcurr;
    if (pcurr == apReq)
    {
        apReq->pRight = apReq;
        apReq->pLeft = apReq;
        apReq->bFileTreeNode = true;
    }
    else
    {
        apReq->pRight = pNeighbor;
        apReq->pLeft = pNeighbor->pLeft;
        pNeighbor->pLeft->pRight = apReq;
        pNeighbor->pLeft = apReq;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        if (apReq->uiPriority < pNeighbor->uiPriority)
        {
            BSTIntrusiveRBTree_ReplaceTreeNode(pFileTree, pNeighbor, apReq);
            pNeighbor->bFileTreeNode = false;
            apReq->bFileTreeNode = true;
        }
        else
        {
            apReq->bFileTreeNode = false;
            apReq->uiPriority = pNeighbor->uiPriority;
        }
    }

    BSTIntrusiveRBTree_Insert_PrioAccess(pPrioTree, apReq, pcurr);

    ControlRequest* pLowestPrio = this->pLowestPrio;
    if (pLowestPrio == nullptr ||
        (((unsigned __int64)apReq->uiPriority << 32) | apReq->ArrivalID) <
            (((unsigned __int64)pLowestPrio->uiPriority << 32) | pLowestPrio->ArrivalID))
    {
        this->pLowestPrio = apReq;
    }
}
}   // namespace ns_BSSystemFileStreamer_Streamer_Schedule

// @f4 0x141b4e000  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_BSSystemFileStreamer {
// src: PC_PDB_2019 0x141b4e000 (BSSystem/BSSystemFileStreamer.cpp)
// BSTIntrusiveRBTree<ControlRequest, FileKey, FileAccess>::Search: walks the file-ordered request tree and returns the
// request with the smallest (file, offset) key that is not below the given key, stopping early on an exact hit.

namespace BSSystemFileStreamer
{
    struct ControlRequest;

    namespace ControlRequestTree
    {
        // src: PC_PDB_2019 (ControlRequestTree::Node: the links of one tree)
        struct Node
        {
            ControlRequest* pLeft;     // 00
            ControlRequest* pRight;    // 08
            ControlRequest* ppRoot;   // 10
            unsigned int uiColor;      // 18
        };

        // src: PC_PDB_2019 (ControlRequestTree::FileKey): ordered by file, then offset
        struct FileKey
        {
            FileKey& operator=(const FileKey& arKey) { Offset = arKey.Offset; FileID = arKey.FileID; return *this; }
            bool operator==(const FileKey& arKey) const { return (Offset == arKey.Offset) & (FileID == arKey.FileID); }
            bool operator<(const FileKey& arKey) const
            {
                return (Offset < arKey.Offset) & (FileID == arKey.FileID) | (FileID < arKey.FileID);
            }
            bool operator>(const FileKey& arKey) const
            {
                return (Offset > arKey.Offset) & (FileID == arKey.FileID) | (FileID > arKey.FileID);
            }

            unsigned __int64 Offset;   // 00
            unsigned int FileID;       // 08
        };

        struct FileAccess;
    }

    // src: PC_PDB_2019 (BSSystemFileStreamer::ControlRequest, the fields the file tree uses)
    struct ControlRequest
    {
        ControlRequestTree::Node TRPrio;   // 00
        ControlRequestTree::Node TRFile;   // 20
        void* pEventFlag;                  // 40
        unsigned __int64 uiSize;           // 48
        unsigned __int64 uiOffset;         // 50
        ControlRequest* pLeft;             // 58
        ControlRequest* pRight;            // 60
        const void* pFile;                 // 68
        volatile unsigned int* puiSignal;  // 70
        unsigned __int64* puiRead;         // 78
        void* pDest;                       // 80
        unsigned int uiID;                 // 88
    };

    namespace ControlRequestTree
    {
        // src: PC_PDB_2019 (ControlRequestTree::FileAccess): the file tree's links and key of a request
        struct FileAccess
        {
            static ControlRequest* GetLeft(const ControlRequest* apNode) { return apNode->TRFile.pLeft; }
            static ControlRequest* GetRight(const ControlRequest* apNode) { return apNode->TRFile.pRight; }
            static FileKey GetKey(const ControlRequest* apNode)
            {
                FileKey kKey;
                kKey.Offset = apNode->uiOffset;
                kKey.FileID = apNode->uiID;
                return kKey;
            }
        };
    }
}

// src: PC_PDB_2019 (BSTIntrusiveRBTree<T, Key, Access>)
template <class T, class Key, class Access>
class BSTIntrusiveRBTree : public Access
{
public:
    static T* Search(T* apTreeRoot, const Key& arKey);
};

// src: PC_PDB_2019 0x141b4e000
template <class T, class Key, class Access>
T* BSTIntrusiveRBTree<T, Key, Access>::Search(T* apTreeRoot, const Key& arKey)
{
    T* pbestNode = 0;
    Key kbest;
    kbest.Offset = (unsigned __int64)-1;
    kbest.FileID = (unsigned int)-1;
    T* pcurrNode = apTreeRoot;
    while (pcurrNode && !(kbest == arKey))
    {
        Key kn = Access::GetKey(pcurrNode);
        if (!(kn < arKey) && kn < kbest)
        {
            pbestNode = pcurrNode;
            kbest = kn;
        }
        if (arKey < kn)
            pcurrNode = Access::GetLeft(pcurrNode);
        else if (arKey > kn)
            pcurrNode = Access::GetRight(pcurrNode);
    }
    return pbestNode;
}

template class BSTIntrusiveRBTree<BSSystemFileStreamer::ControlRequest, BSSystemFileStreamer::ControlRequestTree::FileKey,
    BSSystemFileStreamer::ControlRequestTree::FileAccess>;
}   // namespace ns_BSTIntrusiveRBTree_Search_BSSystemFileStreamer

// @f4 0x141b4e0f0  bssystem/BSSystemFileStreamer.cpp:1653
namespace ns_BSSystemFileStreamer_Streamer_ServiceRequestFromCache {
// src: PC_PDB_2019 0x141b4e0f0

namespace BSSystemFileStreamer
{
    struct ControlRequest
    {
        unsigned char pad0[0x40];              // +0x00
        HANDLE*       pEventFlag;              // +0x40
        unsigned __int64 uiSize;               // +0x48
        unsigned __int64 uiOffset;             // +0x50
        unsigned char pad1[0x18];              // +0x58
        volatile unsigned int* puiSignal;      // +0x70
        __int64*      puiRead;                 // +0x78
        char*         pDest;                   // +0x80
        unsigned char pad2[0x10];              // +0x88
    };

    struct Entry
    {
        Entry*        pLeft;                   // +0x00
        Entry*        pRight;                  // +0x08
        unsigned __int64 uiPageNo;             // +0x10
        unsigned __int64 uiTotalBytes;         // +0x18
        Entry**       ppTableSlot;             // +0x20
        void*         pBuffer;                 // +0x28
        unsigned char pad0[0x38];              // +0x30
    };

    class Streamer
    {
    public:
        bool ServiceRequestFromCache(ControlRequest*& apReq, Entry* apEntry);

        unsigned char pad0[0x1a8];             // +0x000
        unsigned __int64 ServicedFromCache;    // +0x1a8
        unsigned char pad1[0x28];              // +0x1b0
        void*         pControlRequestQueue;    // +0x1d8
    };
}

typedef volatile unsigned int* SignalPtr;

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer(void* queue, BSSystemFileStreamer::ControlRequest* req);

bool BSSystemFileStreamer::Streamer::ServiceRequestFromCache(
    BSSystemFileStreamer::ControlRequest*& apReq,
    BSSystemFileStreamer::Entry* apEntry)
{
    unsigned __int64 uiavail = apEntry->uiTotalBytes;
    unsigned __int16 off = (unsigned __int16)apReq->uiOffset;

    if (uiavail >= off)
        uiavail -= off;
    else
        uiavail = 0;

    unsigned __int64 uiSize = apReq->uiSize;
    unsigned __int64 uitocopy = uiavail >= uiSize ? uiSize : uiavail;

    if (uitocopy != 0)
    {
        apReq->uiSize = uiSize - uitocopy;
        apReq->uiOffset += uitocopy;

        __int64* puiRead = apReq->puiRead;
        if (puiRead)
            _InterlockedExchangeAdd64(puiRead, (__int64)uitocopy);

        char* pDest = apReq->pDest;
        if (pDest)
        {
            memcpy_s(pDest, (size_t)uitocopy, (char*)apEntry->pBuffer + off, (size_t)uitocopy);
            apReq->pDest += uitocopy;
        }
    }
    else
        apReq->uiSize = 0;

    ++ServicedFromCache;

    if (apReq->uiSize != 0 && (apEntry->uiTotalBytes >= 0x10000 || uitocopy != uiavail))
        return false;

    SignalPtr signal = apReq->puiSignal;
    HANDLE* event = apReq->pEventFlag;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer((char*)pControlRequestQueue + 0x150200, apReq);

    if (signal)
    {
        unsigned int v = *signal;
        *signal = v + 1;
    }
    if (event)
        SetEvent(*event);

    apReq = 0;
    return true;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_ServiceRequestFromCache

// @f4 0x141b4e220  bssystem/BSSystemFileStreamer.cpp:1714
namespace ns_BSSystemFileStreamer_Streamer_ServiceRequestsFromCache {
struct ControlRequest
{
    char pad00[0x20];
    ControlRequest* TRFile_pLeft;          // 0x20
    ControlRequest* TRFile_pRight;         // 0x28
    char pad30[8];
    uint64_t TRFile_ParentAndBlack;// 0x38
    char pad40[0x10];
    uint64_t uiOffset;      // 0x50
    char pad58[8];
    ControlRequest* pRight;   // 0x60
    char pad68[0x20];
    uint32_t uiID;          // 0x88
};

struct Entry
{
    char pad00[0x10];
    uint64_t uiPageNo;      // 0x10
    char pad18[0x18];
    ControlRequest* pWaiting;      // 0x30
    char pad38[0x10];
    uint32_t uiID;          // 0x48
};

struct Streamer
{
    char pad00[0x260];
    ControlRequest* pFileTree;     // 0x260
    unsigned int ServiceRequestsFromCache(Entry* apEntry);
};

struct FileKey
{
    uint64_t Offset;
    uint32_t FileID;
};

bool BSSystemFileStreamer_Streamer_ServiceRequestFromCache(Streamer* streamer, ControlRequest** request, Entry* entry);
void BSSystemFileStreamer_Streamer_Schedule(Streamer* streamer, ControlRequest* request);
ControlRequest* BSTIntrusiveRBTree_Search_BSSystemFileStreamer(ControlRequest* fileTree, const FileKey* key);
ControlRequest* BSSystemFileStreamer_Streamer_Unschedule(Streamer* streamer, ControlRequest* request);

unsigned int Streamer::ServiceRequestsFromCache(Entry* apEntry)
{
    unsigned int result = 0;
    ControlRequest* pWaiting = apEntry->pWaiting;
    ControlRequest* found;
    ControlRequest* preq = pWaiting;

    for (; pWaiting != nullptr; preq = pWaiting)
    {
        pWaiting = pWaiting->pRight;
        if (!BSSystemFileStreamer_Streamer_ServiceRequestFromCache(this, &preq, apEntry))
            BSSystemFileStreamer_Streamer_Schedule(this, preq);
        ++result;
    }

    uint64_t pageKey = apEntry->uiPageNo << 16;
    uint32_t fileID = apEntry->uiID;
    apEntry->pWaiting = nullptr;

    FileKey key;
    key.Offset = pageKey;
    key.FileID = fileID;
    found = BSTIntrusiveRBTree_Search_BSSystemFileStreamer(pFileTree, &key);
    preq = found;

    while (found != nullptr)
    {
        if (found->uiID != fileID || (found->uiOffset & 0xffffffffffff0000ull) != pageKey)
            break;

        ControlRequest* successor = nullptr;
        ControlRequest* node = found;
        ControlRequest* right = found->TRFile_pRight;
        if (right != nullptr)
        {
            successor = right;
            for (ControlRequest* i = right->TRFile_pLeft; i != nullptr; i = i->TRFile_pLeft)
                successor = i;
        }
        else
        {
            uint64_t parentBits = found->TRFile_ParentAndBlack & ~1ull;
            while (parentBits != 0)
            {
                if (successor != nullptr)
                    break;
                ControlRequest* parent = (ControlRequest*)parentBits;
                if (parent->TRFile_pLeft == node)
                    successor = parent;
                else
                {
                    node = parent;
                    parentBits = parent->TRFile_ParentAndBlack & ~1ull;
                }
            }
        }

        do
        {
            found = BSSystemFileStreamer_Streamer_Unschedule(this, found);
            if (!BSSystemFileStreamer_Streamer_ServiceRequestFromCache(this, &preq, apEntry))
                BSSystemFileStreamer_Streamer_Schedule(this, preq);
            ++result;
            preq = found;
        } while (found != nullptr);

        if ((int)successor & 1)
        {
            found = successor;
            preq = successor;
        }
        else
        {
            found = successor;
            preq = successor;
        }
    }
    return result;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_ServiceRequestsFromCache

// @f4 0x141b4e3b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSSystemFileStreamer {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_uint(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSSystemFileStreamer(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSFixedString_uint(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSSystemFileStreamer

// @f4 0x141b4e680  bscore/BSTArray.inl:380
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_unsigned_int64_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool bres = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        bres = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = count;
    }
    return bres;
}

// @f4 0x141b4e770  bssystem/BSSystemFileStreamer.cpp:804
namespace ns_BSSystemFileStreamer_Streamer_SetThreadEventFlag {
class BSEventFlag;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(uint32_t dwTlsIndex, void* lpTlsValue);

struct Streamer {
    uint8_t unk00[0x26c];
    uint32_t ThreadEventTls;
};

extern "C" void* BSSystemFileStreamer_Streamer_SetThreadEventFlag(Streamer* self, BSEventFlag* apEventFlag)
{
    void* presult = TlsGetValue(self->ThreadEventTls);
    TlsSetValue(self->ThreadEventTls, apEventFlag);
    return presult;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_SetThreadEventFlag

// @f4 0x141b4e800  bssystem/BSSystemFileStreamer.cpp:1583
namespace ns_BSSystemFileStreamer_Streamer_Unschedule {
class BSEventFlag;
class BSSystemFile;

namespace BSSystemFileStreamer
{
    struct ControlRequest;

    namespace ControlRequestTree
    {
        // A request's links in one intrusive red-black tree.  src: PC_PDB_2019 (Node, 0x20 bytes); fields reasoned from use
        struct Node
        {
            // The parent pointer keeps the node's colour in bit 0.
            bool IsRed() const { return (ParentAndBlack & 1) != 0; }
            void SetRed(bool abRed) { ParentAndBlack = abRed ? (ParentAndBlack | 1) : (ParentAndBlack & ~1ULL); }
            ControlRequest* GetParent() const { return reinterpret_cast<ControlRequest*>(ParentAndBlack & ~1ULL); }
            void SetParent(ControlRequest* apParent) { ParentAndBlack = (ParentAndBlack & 1) | reinterpret_cast<unsigned __int64>(apParent); }

            ControlRequest* pLeft;                // 0x00
            ControlRequest* pRight;               // 0x08
            ControlRequest** ppRoot;              // 0x10 the tree's root slot
            unsigned __int64 ParentAndBlack;    // 0x18
        };

        struct FileKey;
        struct FileAccess;
        struct PrioAccess;
    }

    // src: PC_PDB_2019 (ControlRequest, 0x98 bytes)
    struct ControlRequest
    {
        ControlRequestTree::Node TRPrio;     // 0x00
        ControlRequestTree::Node TRFile;     // 0x20
        BSEventFlag* pEventFlag;             // 0x40
        unsigned __int64 uiSize;             // 0x48
        unsigned __int64 uiOffset;           // 0x50
        ControlRequest* pLeft;               // 0x58 requests for the same file key, in a ring
        ControlRequest* pRight;              // 0x60
        const BSSystemFile* pFile;           // 0x68
        volatile unsigned int* puiSignal;    // 0x70
        unsigned __int64* puiRead;           // 0x78
        void* pDest;                         // 0x80
        unsigned int uiID;                   // 0x88
        unsigned int uiPriority;             // 0x8c
        unsigned int ArrivalID;              // 0x90
        bool bCache;                         // 0x94
        bool bFileTreeNode;                  // 0x95
    };
}

// src: PC_PDB_2019 (BSTIntrusiveRBTree<T,Key,Access>)
template <class T, class Key, class Access>
class BSTIntrusiveRBTree
{
public:
    static void Remove(T* apNode);
    static T* GetSuccessor(T* apNode);
};

namespace BSSystemFileStreamer
{
    typedef BSTIntrusiveRBTree<ControlRequest, ControlRequestTree::FileKey, ControlRequestTree::FileAccess> FileTree;   // src: reasoned name
    typedef BSTIntrusiveRBTree<ControlRequest, unsigned __int64, ControlRequestTree::PrioAccess> PrioTree;               // src: reasoned name

    // src: PC_PDB_2019 (Streamer, 0x278 bytes); only the request trees are modelled
    class Streamer
    {
    public:
        ControlRequest* Unschedule(ControlRequest* apReq);

        char cUnk000[0x248];
        ControlRequest* pActiveControl;   // 0x248
        ControlRequest* pPrioTree;        // 0x250
        ControlRequest* pLowestPrio;      // 0x258
        ControlRequest* pFileTree;        // 0x260
    };
}

// src: PC_PDB_2019 0x141b4e800
// Takes a request out of the streamer's trees. A request in the file tree with others queued for the same key hands its
// place in the tree to the next one in the ring; that next request is returned.
BSSystemFileStreamer::ControlRequest* BSSystemFileStreamer::Streamer::Unschedule(ControlRequest* apReq)
{
    ControlRequest* pResult = 0;
    ControlRequest* pNext = apReq->pRight;

    if (apReq->bFileTreeNode)
    {
        if (pNext != apReq)
        {
            // The next request takes the old one's place, colour and children in the file tree.
            ControlRequest** ppRoot = &pFileTree;
            pNext->TRFile.SetRed(apReq->TRFile.IsRed());
            ControlRequest* pParent = apReq->TRFile.GetParent();
            pNext->TRFile.SetParent(pParent);
            if (!pParent)
                *ppRoot = pNext;
            else if (pParent->TRFile.pLeft == apReq)
                pParent->TRFile.pLeft = pNext;
            else
                pParent->TRFile.pRight = pNext;

            ControlRequest* pChild = apReq->TRFile.pLeft;
            pNext->TRFile.pLeft = pChild;
            if (pChild)
                pChild->TRFile.SetParent(pNext);

            pChild = apReq->TRFile.pRight;
            pNext->TRFile.pRight = pChild;
            if (pChild)
                pChild->TRFile.SetParent(pNext);

            pNext->TRFile.ppRoot = ppRoot;
            pNext->bFileTreeNode = true;

            pNext->pLeft = apReq->pLeft;
            pResult = pNext;
            apReq->pLeft->pRight = pNext;
        }
        else
        {
            FileTree::Remove(apReq);
        }
        apReq->bFileTreeNode = false;
    }
    else
    {
        pNext->pLeft = apReq->pLeft;
        pResult = pNext;
        apReq->pLeft->pRight = pNext;
    }

    if (apReq == pLowestPrio)
        pLowestPrio = PrioTree::GetSuccessor(apReq);
    PrioTree::Remove(apReq);
    apReq->pLeft = 0;
    apReq->pRight = 0;
    if (apReq == pActiveControl)
        pActiveControl = 0;
    return pResult;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_Unschedule

// @f4 0x141b4e950  bssystem/BSSystemFileStreamer.cpp:1786
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
}

struct ReadLockGuard {
    void* lock;
    ReadLockGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct CacheNode {
    CacheNode* pLeft; // here a list link: prev
    CacheNode* pRight; // here a list link: next
    uint64_t pad10;
    void* uiTotalBytes;
    uint8_t pad20[0x18];
    void* uiFileVersion;
    uint64_t pad40;
    uint32_t uiID;
    uint32_t uiBusy;
    volatile long PinCtrl;
    volatile long Referenced;
    uint32_t IsHot;
};

struct CacheManager {
    uint8_t pad0[0x38];
    void** FileVersionA_pBuffer;
    uint8_t pad40[0x10];
    uint64_t FileVersionProtect;
    uint8_t pad58[0x1c8];
    CacheNode* pOldestEntry;
    CacheNode* pOldestHot;
    uint8_t pad230[0x40];
    int32_t HotEntryCount;
};

extern "C" bool BSSystemFileStreamer_Streamer_UpdateEntryFileVersion(CacheManager* self, CacheNode* node) {
    uint32_t idx = node->uiID;
    void* entry;
    {
        ReadLockGuard guard(&self->FileVersionProtect);
        entry = self->FileVersionA_pBuffer[idx];
    }

    bool changed = (entry != node->uiFileVersion);
    if (changed) {
        uint32_t spin = 0;
        while (_InterlockedCompareExchange(&node->PinCtrl, 0x80000000L, 0) == 0) {
            if (spin < 10000) {
                ++spin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }

        CacheNode* next = node->pRight;
        if (next) {
            if (node->IsHot != 0) {
                CacheNode*& head = self->pOldestHot;
                if (next == node) {
                    head = 0;
                    self->HotEntryCount--;
                } else {
                    if (node == head) {
                        head = next;
                    }
                    next->pLeft = node->pLeft;
                    node->pLeft->pRight = next;
                    self->HotEntryCount--;
                }
            } else {
                if (next == node) {
                    self->pOldestEntry = 0;
                } else {
                    if (node == self->pOldestEntry) {
                        self->pOldestEntry = next;
                    }
                    next->pLeft = node->pLeft;
                    node->pLeft->pRight = next;
                }
            }
            node->pRight = 0;
            node->pLeft = 0;
        }

        _InterlockedIncrement(&node->Referenced);
        node->uiFileVersion = entry;
        node->uiTotalBytes = 0;
        node->uiBusy = 1;
        _mm_mfence();
        long cur = node->PinCtrl;
        long prev;
        do {
            prev = cur;
            cur = _InterlockedCompareExchange(&node->PinCtrl, cur - 0x80000000L, cur);
        } while (cur != prev);
    }
    return changed;
}

// @f4 0x141b4eab0  bssystem/BSSystemFileStreamer.cpp:2561
namespace ns_BSSystemFileStreamer_Streamer_UpdateFileVersion {
struct ID { unsigned int uiID; };   // the members used here

extern void BSReadWriteLock_LockForRead(uint64_t);
extern void BSReadWriteLock_UnlockRead(uint64_t);

void BSSystemFileStreamer_Streamer_UpdateFileVersion(layout::BSSystemFileStreamer_Streamer* self,ID* arFileID)
{
  int64_t value1;
  int64_t *value2;

  if (arFileID->uiID != 0xffffffff) {
    value1 = reinterpret_cast<int64_t>(&self->FileVersionProtect);
    BSReadWriteLock_LockForRead((uint64_t)(value1));
    value2 = (int64_t *)(reinterpret_cast<int64_t>(self->FileVersionA.pBuffer) + (uint64_t)arFileID->uiID * 8);
_InterlockedIncrement64((__int64 *)(value2));
    if (value1 != 0) {
      BSReadWriteLock_UnlockRead((uint64_t)(value1));
    }
  }
  return;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_UpdateFileVersion

// @f4 0x141b4eb00  bssystem/BSSystemFileStreamer.cpp:1222
namespace ns_BSSystemFileStreamer_Streamer_WaitInactive {
// The Win32 functions used here (kernel32), declared by hand: the build has no Windows SDK headers.
struct BSCriticalSection
{
    uint8_t CriticalSection[0x28];
};
typedef void*         HANDLE;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(BSCriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(BSCriticalSection* section);
extern "C" __declspec(dllimport) int __stdcall SetEvent(HANDLE event);
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObjectEx(HANDLE handle, DWORD milliseconds, int alertable);

// Holds a critical section for its scope.
struct CriticalSectionLock
{
    CriticalSectionLock(BSCriticalSection* cs) : section(cs) { EnterCriticalSection(section); }
    ~CriticalSectionLock()
    {
        if (section)
            LeaveCriticalSection(section);
    }

    BSCriticalSection* section;
};

// src: reasoned (a worker thread controller)
struct Streamer
{
    void BSSystemFileStreamer_Streamer_WaitInactive(DWORD timeout);

    uint8_t          unk000[0x118];
    HANDLE           ControlHasWork; // 0x118
    uint8_t          unk120[8];
    HANDLE           ControlEndPhase; // 0x128
    uint8_t          unk130[0x50];
    BSCriticalSection SignalWaitLock;      // 0x180
};

// Wakes the worker and waits (up to the timeout) for it to finish, holding the lock.
void Streamer::BSSystemFileStreamer_Streamer_WaitInactive(DWORD aWaitTimeMS)
{
    CriticalSectionLock locker(&SignalWaitLock);
    SetEvent(ControlHasWork);
    WaitForSingleObjectEx(ControlEndPhase, aWaitTimeMS, 0);
}
}   // namespace ns_BSSystemFileStreamer_Streamer_WaitInactive

// @f4 0x141b4eb70  bssystem/BSSystemFileStreamer.cpp:1233
namespace ns_BSSystemFileStreamer_Streamer_WaitOnSignalCount {
extern uint32_t BSSystemFileStreamer_SignalCountWaitMS;

struct CriticalSectionLocker
{
	CRITICAL_SECTION* section;
	explicit CriticalSectionLocker(CRITICAL_SECTION* a_section) : section(a_section) { EnterCriticalSection(section); }
	~CriticalSectionLocker()
	{
		if (section) {
			LeaveCriticalSection(section);
		}
	}
};

struct Streamer
{
	uint8_t unk000[0x118];
	HANDLE ControlHasWork;
	uint64_t PhysicalHasWork;
	HANDLE ControlEndPhase;
	uint8_t unk130[0x50];
	CRITICAL_SECTION SignalWaitLock;
	uint8_t unk1a8[0xce];
	volatile bool bSignaledForWait;

	void BSSystemFileStreamer_Streamer_WaitOnSignalCount(volatile uint32_t* a_counter, uint32_t a_target, bool a_useLock, HANDLE* a_event);
};

// Waits until *a_counter reaches a_target, by event, locked condition wait, or spinning sleep.
void Streamer::BSSystemFileStreamer_Streamer_WaitOnSignalCount(volatile uint32_t* apSignal, uint32_t aSignalCount, bool abCached, HANDLE* apEventFlag)
{
	if (apEventFlag) {
		if (*apSignal < aSignalCount) {
			SetEvent(ControlHasWork);
			while (*apSignal < aSignalCount) {
				WaitForSingleObjectEx(*apEventFlag, INFINITE, FALSE);
			}
		}
	} else if (abCached) {
		while (*apSignal < aSignalCount) {
			CriticalSectionLocker locker(&SignalWaitLock);
			if (*apSignal < aSignalCount) {
				if (!bSignaledForWait) {
					bSignaledForWait = true;
					SetEvent(ControlHasWork);
				}
				WaitForSingleObjectEx(ControlEndPhase, BSSystemFileStreamer_SignalCountWaitMS, FALSE);
			}
		}
	} else {
		uint32_t spins = 0;
		while (*apSignal < aSignalCount) {
			if (spins < 10000) {
				++spins;
				Sleep(0);
			} else {
				Sleep(1);
			}
		}
	}
}
}   // namespace ns_BSSystemFileStreamer_Streamer_WaitOnSignalCount

// @f4 0x142aee080  bssystem/BSSystemFileStreamer.cpp:101
namespace ns_init_BSSystemFileStreamer_AllocNameC {
class BSFixedString;

extern BSFixedString AllocNameC_BSSystemFileStreamer;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSSystemFileStreamer_AllocNameC();

// src: The initializer's string literal supplies the name.
void InitializeSystemFileStreamerFixedString()
{
    BSFixedString_ctor_char(&AllocNameC_BSSystemFileStreamer, "SystemFileStreamer");
    atexit_atonexit(atexit_BSSystemFileStreamer_AllocNameC);
}
}   // namespace ns_init_BSSystemFileStreamer_AllocNameC

// @f4 0x142bfdd60
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllocNameC_BSSystemFileStreamer;
void BSFixedString_dtor(void *object);

void atexit_BSSystemFileStreamer_AllocNameC() { BSFixedString_dtor(&AllocNameC_BSSystemFileStreamer); }

// @f4 0x142bfdd70
namespace ns_atexit_BSTSingletonImplicit_instance_BSSystemFileStreamer {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_instance;
void BSSystemFileStreamer_Streamer_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BSSystemFileStreamer() { BSSystemFileStreamer_Streamer_dtor(&BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSSystemFileStreamer
