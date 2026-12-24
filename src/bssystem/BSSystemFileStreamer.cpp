// Functions of bssystem/BSSystemFileStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <new>

// @f4 0x141b48000
namespace ns_BSSystemFileStreamer_Enable {
void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
void BSSystemFileStreamer_Streamer_Enable(void* context, bool flag);

// src: reasoned; BSSystemFileStreamer_Streamer_Enable on the current context (BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance) with the flag. Name unknown.
void BSSystemFileStreamer_Enable(bool flag)
{
    BSSystemFileStreamer_Streamer_Enable(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(), flag);
}
}   // namespace ns_BSSystemFileStreamer_Enable

// @f4 0x141b48030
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

// @f4 0x141b48050
namespace ns_BSSystemFileStreamer_Signal {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();

struct Context {
    char unk000[0x118];
    void* event;        // 118
    char unk120[0x155];
    volatile bool waiting;  // 275
};

// src: Windows import (SetEvent); signals the current context event when it is waiting. Name unknown.
void BSSystemFileStreamer_Signal()
{
    Context* context = static_cast<Context*>(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance());
    if (context->waiting) {
        SetEvent(context->event);
    }
}
}   // namespace ns_BSSystemFileStreamer_Signal

// @f4 0x141b48090
namespace ns_BSSystemFileStreamer_UncacheAll {
class BSSystemFileStreamerManager;

BSSystemFileStreamerManager* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
void BSSystemFileStreamer_Streamer_RequestUncache(BSSystemFileStreamerManager* streamer, bool block);

namespace BSSystemFileStreamer {

// Drops everything the file streamer has cached, waiting for it when asked to block.  src: modding community (CommonLibF4 + Address Library)
void UncacheAll(bool block)
{
    BSSystemFileStreamer_Streamer_RequestUncache(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(), block);
}

}
}   // namespace ns_BSSystemFileStreamer_UncacheAll

// @f4 0x141b480c0
namespace ns_BSSystemFileStreamer_GetIDForPath_BSSystemFileStreamer_ID_BSFixedString {
extern "C" {
    void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(void* param_rcx);
    void BSSystemFileStreamer_Streamer_RegisterPath(void* param_rcx, void* param_rdx, void* param_r8);
}

void BSSystemFileStreamer_GetIDForPath_BSSystemFileStreamer_ID_BSFixedString(void* param_rcx, void* param_rdx) {
    void* result_rax = BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(param_rcx);
    void* arg_r8 = param_rdx;
    void* arg_rdx = param_rcx;
    void* arg_rcx = result_rax;

    BSSystemFileStreamer_Streamer_RegisterPath(arg_rcx, arg_rdx, arg_r8);
}
}   // namespace ns_BSSystemFileStreamer_GetIDForPath_BSSystemFileStreamer_ID_BSFixedString

// @f4 0x141b48100
namespace ns_BSSystemFileStreamer_GetIDForPath_BSSystemFileStreamer_ID_char {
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

void BSSystemFileStreamer_GetIDForPath_BSSystemFileStreamer_ID_char(const char* name, const char* key)
{
    BSSystemFileStreamer_Streamer_RegisterPath(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(), name, BSFixedString(key));
}
}   // namespace ns_BSSystemFileStreamer_GetIDForPath_BSSystemFileStreamer_ID_char

// @f4 0x141b48150
namespace ns_BSSystemFileStreamer_RequestAt {
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

class BSSystemFile;
class BSEventFlag;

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
    Streamer& streamer = BSTSingletonImplicit<Streamer>::QInstance();
    if (streamer.bRunning && streamer.RequestAt(apFile, arID, aSize, aOffset, aPriority, apEventFlag))
        return true;
    return false;
}
}   // namespace ns_BSSystemFileStreamer_RequestAt

// @f4 0x141b481e0
namespace ns_BSSystemFileStreamer_ReadAt {
class BSEventFlag
{
public:
    void* hEvent;
};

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


class BSFixedString;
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

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// Only the size (8 bytes) is known here.
class BSReadWriteLock
{
public:
    unsigned int uiUnknown00;
    unsigned int uiUnknown04;
};

class BSCriticalSection
{
public:
    CRITICAL_SECTION Section;   // guess: wraps a Windows critical section (40 bytes)
};

template<class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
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
        unsigned int uiSignalCount;
        bool bCache;

        AsyncParams(BSEventFlag* apEventFlag, unsigned int aPriority, bool abCache)
            : pEventFlag(apEventFlag), uiRead(0), uiSignal(0), uiPriority(aPriority), uiSignalCount(0), bCache(abCache)
        {
        }

        void Wait() const volatile
        {
            Streamer::QInstance().WaitOnSignalCount(&uiSignal, uiSignalCount, bCache, pEventFlag);
        }
    };

    inline bool Streamer::ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
        unsigned __int64 aOffset, AsyncParams& arParams)
    {
        bool bResult = Request(apFile, arID, apBuffer, aSize, aOffset, arParams.uiPriority, &arParams.uiSignal,
            arParams.uiSignalCount, &arParams.uiRead, arParams.bCache, arParams.pEventFlag);
        if (bResult)
        {
            WaitOnSignalCount(&arParams.uiSignal, arParams.uiSignalCount, arParams.bCache, arParams.pEventFlag);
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

// @f4 0x141b48350
namespace ns_BSSystemFileStreamer_ReadAtAsync_BSSystemFileStreamer {
// src: PC_PDB_2019 0x141b48350

extern "C" void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
extern "C" bool BSSystemFileStreamer_Streamer_ReadAtAsync(void* streamer, const void* file, const uint64_t& id, void* buffer, uint64_t size, uint64_t a5, uint64_t a6);

struct Streamer { uint8_t pad[0x275]; volatile uint8_t flag; };

int32_t ReadAtAsync(const void* file, const uint64_t& id, void* buffer, uint64_t size, uint64_t a5, uint64_t a6) {
    Streamer* s = (Streamer*)BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
    int32_t result = 6;
    if (s->flag) {
        if (BSSystemFileStreamer_Streamer_ReadAtAsync(s, file, id, buffer, size, a5, a6)) result = 0;
    }
    return result;
}
}   // namespace ns_BSSystemFileStreamer_ReadAtAsync_BSSystemFileStreamer

// @f4 0x141b483f0
namespace ns_BSSystemFileStreamer_ReadAtAsync_BSSystemFileStreamer_2 {
// src: PC_PDB_2019 (layout)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSF_ERROR_NONE = 0,
        BSSF_ERROR_GENERIC = 6
    };

    uint32_t uiFlags;
    void* hFile;
};

// src: PC_PDB_2019 (layout)
class BSEventFlag
{
public:
    void* hEvent;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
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
        Streamer& streamer = BSTSingletonImplicit<Streamer>::QInstance();
        BSSystemFile::ErrorCode result = BSSystemFile::BSSF_ERROR_GENERIC;
        if (streamer.bEnabled)
        {
            if (streamer.ReadAtAsync(apFile, arID, apBuffer, aSize, aOffset, aPriority, apSignal, arSignalCount, apRead,
                                     abCache, apEventFlag))
                result = BSSystemFile::BSSF_ERROR_NONE;
        }
        return result;
    }
}
}   // namespace ns_BSSystemFileStreamer_ReadAtAsync_BSSystemFileStreamer_2

// @f4 0x141b484d0
namespace ns_BSSystemFileStreamer_WaitOnSignalCount {
extern "C" void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
extern "C" void BSSystemFileStreamer_Streamer_WaitOnSignalCount(void* self, void* a, uint32_t b, uint8_t c, void* d);

extern "C" void BSSystemFileStreamer_WaitOnSignalCount(void* a, uint32_t b, uint8_t c, void* d)
{
    void* p = BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
    BSSystemFileStreamer_Streamer_WaitOnSignalCount(p, a, b, c, d);
}
}   // namespace ns_BSSystemFileStreamer_WaitOnSignalCount

// @f4 0x141b48530
namespace ns_BSSystemFileStreamer_WaitInactive {
// src: PC_PDB_2019 0x141b48530

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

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

// @f4 0x141b485a0
namespace ns_BSSystemFileStreamer_QueryHitMissStats {
uint64_t BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();

uint64_t BSSystemFileStreamer_QueryHitMissStats(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1a8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1b0);
    *reinterpret_cast<uint64_t*>(arg1) = (value2 - value3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1b0);
    *reinterpret_cast<uint64_t*>(arg2) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1b8);
    *reinterpret_cast<uint64_t*>(arg3) = value7;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1c0);
    *reinterpret_cast<uint64_t*>(arg4) = value9;
    return value9;
}
}   // namespace ns_BSSystemFileStreamer_QueryHitMissStats

// @f4 0x141b48620
namespace ns_BSSystemFileStreamer_UpdateFileVersion {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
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

struct Stats
{
    char pad00[0x38];
    volatile int64_t* counters;             // 0x38
    char pad40[0x10];
    BSReadWriteLock lock;         // 0x50
};

struct Counter
{
    uint32_t index;

    void BSSystemFileStreamer_UpdateFileVersion();
};

Stats* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();

void Counter::BSSystemFileStreamer_UpdateFileVersion()
{
    Stats* stats = BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
    if (index != 0xffffffff)
    {
        BSAutoWriteLock guard(&stats->lock);
        _InterlockedIncrement64(&stats->counters[index]);
    }
}
}   // namespace ns_BSSystemFileStreamer_UpdateFileVersion

// @f4 0x141b48680
namespace ns_BSSystemFileStreamer_SetThreadEventFlag {
extern "C" void* BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(void* self);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(uint32_t index, void* value);

struct Cls {
    uint8_t unk00[0x26c];
    uint32_t tlsIndex;
};

extern "C" void* BSSystemFileStreamer_SetThreadEventFlag(Cls* self)
{
    Cls* obj = static_cast<Cls*>(BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance(self));
    void* old = TlsGetValue(obj->tlsIndex);
    TlsSetValue(obj->tlsIndex, self);
    return old;
}
}   // namespace ns_BSSystemFileStreamer_SetThreadEventFlag

// @f4 0x141b486e0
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

// @f4 0x141b48700
namespace ns_BSSystemFileStreamer_SetThreadAffinityEnabled {
void BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();

void BSSystemFileStreamer_SetThreadAffinityEnabled(void)
{
    BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance();
    return;
}
}   // namespace ns_BSSystemFileStreamer_SetThreadAffinityEnabled

// @f4 0x141b48710
namespace ns_BSSystemFileStreamer_EnableBulkLoading {
// Does nothing (an empty override or callback).
void BSSystemFileStreamer_EnableBulkLoading()
{
}
}   // namespace ns_BSSystemFileStreamer_EnableBulkLoading

// @f4 0x141b48720
namespace ns_BSSystemFileStreamer_AsyncParams_dtor {
class BSEventFlag;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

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

// @f4 0x141b48760
namespace ns_BSSystemFileStreamer_AsyncParams_Wait {
class BSEventFlag;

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

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

void BSSystemFileStreamer::AsyncParams::Wait() const volatile
{
    BSTSingletonImplicit<Streamer>::QInstance().WaitOnSignalCount(&uiSignal, uiSignalsToWait, bCache, pEventFlag);
}
}   // namespace ns_BSSystemFileStreamer_AsyncParams_Wait

// @f4 0x141b487a0
namespace ns_BSSystemFileStreamer_AsyncParams_Reset {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);

struct Cls {
    void* unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" Cls* BSSystemFileStreamer_AsyncParams_Reset(Cls* self, uint32_t a2, uint8_t a3)
{
    void* p = self->unk00;
    if (p != nullptr) {
        ResetEvent(*reinterpret_cast<void**>(p));
    }
    self->unk14 = a2;
    self->unk08 = 0;
    self->unk18 = 0;
    self->unk10 = 0;
    self->unk1c = a3;
    return self;
}
}   // namespace ns_BSSystemFileStreamer_AsyncParams_Reset

// @f4 0x141b48800
namespace ns_BSSystemFileStreamer_ID_dtor {
// Does nothing (an empty override or callback).
void BSSystemFileStreamer_ID_dtor()
{
}
}   // namespace ns_BSSystemFileStreamer_ID_dtor

// @f4 0x141b48810
namespace ns_BSSystemFileStreamer_Streamer_ControlThread_ThreadProc {
void BSSystemFileStreamer_Streamer_RunControl(void* streamer);

struct Thread {
    char unk00[0x50];
    void* streamer;  // 50
    volatile bool running;  // 58
};

// src: reasoned; runs BSSystemFileStreamer_Streamer_RunControl on the streamer with the running flag set; returns 0 (a thread body). Name unknown.
unsigned int BSSystemFileStreamer_Streamer_ControlThread_ThreadProc(Thread* thread)
{
    if (thread->streamer) {
        thread->running = true;
        BSSystemFileStreamer_Streamer_RunControl(thread->streamer);
        thread->running = false;
    }
    return 0;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_ControlThread_ThreadProc

// @f4 0x141b48840
namespace ns_BSSystemFileStreamer_Streamer_PhysicalReadThread_ThreadProc {
void BSSystemFileStreamer_Streamer_RunPhysicalRead(void* streamer);

struct Thread {
    char unk00[0x50];
    void* streamer;  // 50
    volatile bool running;  // 58
};

// src: reasoned; runs BSSystemFileStreamer_Streamer_RunPhysicalRead on the streamer with the running flag set; returns 0 (a thread body). Name unknown.
unsigned int BSSystemFileStreamer_Streamer_PhysicalReadThread_ThreadProc(Thread* thread)
{
    if (thread->streamer) {
        thread->running = true;
        BSSystemFileStreamer_Streamer_RunPhysicalRead(thread->streamer);
        thread->running = false;
    }
    return 0;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_PhysicalReadThread_ThreadProc

// @f4 0x141b48900
namespace ns_lambda_1892d44c_operator_call {
struct DrainTask;
void lambda_1892d44c_operator_call(DrainTask* self);

struct BSSystemFileStreamer {
    struct Entry {
        Entry* next;
        Entry* prev;
        uint64_t unk10;
        void* unk18;
        uint64_t unk20[4];
        Entry* link;
        uint32_t unk48;
        int32_t state;
        uint64_t unk50;
        int32_t queued;
    };

    struct RequestQueue {
        Entry* slots[0x2000];
        volatile uint32_t readIndex;
        uint8_t pad[0x7c];
        volatile uint32_t writeIndex;
    };

    struct Streamer {
        uint8_t unk[0x1e8];
        RequestQueue* queue;
        uint8_t unk1f0[0x38];
        Entry* head;
        uint8_t unk230[0x40];
        int32_t waiting;
    private:
        friend void lambda_1892d44c_operator_call(DrainTask* self);
        bool UpdateEntryFileVersion(Entry* entry);
        unsigned int ServiceRequestsFromCache(Entry* entry);
    };
};

struct DrainTask {
    BSSystemFileStreamer::Streamer* streamer;
    int* pending;
    uint64_t unk10;
    BSSystemFileStreamer::Entry*** out;
};

static BSSystemFileStreamer::Entry* PopRequest(BSSystemFileStreamer::RequestQueue* q)
{
    uint32_t writeIndex = q->writeIndex;
    if (q->readIndex == writeIndex) {
        return 0;
    }
    BSSystemFileStreamer::Entry* e = q->slots[q->readIndex];
    q->readIndex = (q->readIndex + 1) & 0x1FFF;
    _mm_mfence();
    return e;
}

// src: PC_PDB_2019 0x141b48900
void lambda_1892d44c_operator_call(DrainTask* self)
{
    BSSystemFileStreamer::Entry* entry = PopRequest(self->streamer->queue);
    while (entry) {
        --*self->pending;
        if (self->streamer->UpdateEntryFileVersion(entry)) {
            **self->out = entry;
            *self->out = &entry->link;
            entry->link = 0;
            entry->state = 1;
        } else {
            BSSystemFileStreamer::Streamer* s = self->streamer;
            BSSystemFileStreamer::Entry* head = s->head;
            s->waiting++;
            if (head) {
                entry->prev = head;
                entry->next = s->head->next;
                s->head->next->prev = entry;
                s->head->next = entry;
                if (!entry->unk18) {
                    s->head = entry;
                }
            } else {
                entry->prev = entry;
                entry->next = entry;
                s->head = entry;
            }
            entry->queued = 1;
            self->streamer->ServiceRequestsFromCache(entry);
        }
        entry = PopRequest(self->streamer->queue);
    }
}
}   // namespace ns_lambda_1892d44c_operator_call

// @f4 0x141b48a80
namespace ns_BSTIntrusiveRBTree_Iterate_BSSystemFileStreamer {
// Node in the linked hierarchy walked by this routine. Field offsets are taken
// from the accesses performed here; the untouched bytes are named stand-ins.
struct FunNode {
    int unk00, unk04, unk08, unk0C;
    int unk10, unk14, unk18, unk1C;
    FunNode* parent;        // 0x20
    FunNode* firstChild;    // 0x28
    int unk30, unk34;
    FunNode* nextTagged;    // 0x38, low bit is a tag
};

// Returns the deepest child below this node's first child, or, when there is
// no first child, the node in the tagged sibling chain whose back-pointer
// matches the node ahead of it.
FunNode* BSTIntrusiveRBTree_Iterate_BSSystemFileStreamer(FunNode* a) {
    FunNode* result = 0;
    if (a) {
        if (a->firstChild) {
            FunNode* p = a->firstChild;
            FunNode* n = p->parent;
            if (n) {
                FunNode* prev;
                do {
                    prev = n;
                    n = n->parent;
                } while (n);
                return prev;
            }
            return p;
        }

        FunNode* n = reinterpret_cast<FunNode*>(reinterpret_cast<uintptr_t>(a->nextTagged) & ~static_cast<uintptr_t>(1));
        if (n) {
            FunNode* cur = a;
            do {
                if (result) break;
                if (n->parent == cur) {
                    result = n;
                } else {
                    cur = n;
                    n = reinterpret_cast<FunNode*>(reinterpret_cast<uintptr_t>(n->nextTagged) & ~static_cast<uintptr_t>(1));
                }
            } while (n);
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BSSystemFileStreamer

// @f4 0x141b48af0
namespace ns_BSTIntrusiveRBTree_Iterate_BSSystemFileStreamer_2 {
// Tree node layout as used by this function: left child, right child, an unused slot, and the parent
// pointer with the color flag packed into its low bit.
struct BSTreeNode {
    BSTreeNode* left;
    BSTreeNode* right;
    uintptr_t reserved10;
    uintptr_t parentAndColor;
};

BSTreeNode* BSTIntrusiveRBTree_Iterate_BSSystemFileStreamer_2(BSTreeNode* node) {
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
        BSTreeNode* parent = reinterpret_cast<BSTreeNode*>(node->parentAndColor & ~static_cast<uintptr_t>(1));
        while (parent && !found) {
            if (parent->left == child) {
                found = parent;
            } else {
                child = parent;
                parent = reinterpret_cast<BSTreeNode*>(parent->parentAndColor & ~static_cast<uintptr_t>(1));
            }
        }
    }
    return found;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BSSystemFileStreamer_2

// @f4 0x141b48b60
namespace ns_BSTScatterTableBase_KillTable_BSSystemFileStreamer {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSSystemFileStreamer(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSSystemFileStreamer

// @f4 0x141b48c20
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer {
struct TaggedRBNode {
    TaggedRBNode** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_3(TaggedRBNode*& root, TaggedRBNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->right;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(TaggedRBNode*& root, TaggedRBNode*& x, TaggedRBNode*& xParent) {
    TaggedRBNode* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode* wl = w->left;
    TaggedRBNode* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_3(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer

// @f4 0x141b48d60
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_2 {
struct TaggedRBNode {
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_4(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->right;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(TaggedRBNode*& root, TaggedRBNode*& x, TaggedRBNode*& xParent) {
    TaggedRBNode* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode* wl = w->left;
    TaggedRBNode* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_4(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        RotateInline(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_2

// @f4 0x141b48f10
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_3 {
struct TaggedRBNode {
    TaggedRBNode** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer(TaggedRBNode*& root, TaggedRBNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_3(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->left;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight(TaggedRBNode*& root, TaggedRBNode*& x, TaggedRBNode*& xParent) {
    TaggedRBNode* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode* wl = w->right;
    TaggedRBNode* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_3(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_3

// @f4 0x141b4d070
namespace ns_BSSystemFileStreamer_Streamer_Request_BSSystemFileStreamer_3 {
// Real name: BSSystemFileStreamer::Streamer::Request  // src: PDB 1.10.155

struct BSSystemFile;
struct BSEventFlag;

// src: PDB 1.10.155 - request ID carried by callers.
struct StreamerID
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
    char queued[0x20200];   // 0x130000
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
    void __fastcall BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer_ControlRequest(void* queue, ControlRequest* request);
}

extern "C" char __fastcall BSSystemFileStreamer_Streamer_Request_BSSystemFileStreamer_3(Streamer* pStreamer,
                                         const BSSystemFile* apFile,
                                         const StreamerID* arID,
                                         void* apBuffer,
                                         unsigned __int64 aSize,
                                         unsigned __int64 aOffset,
                                         unsigned int aPriority,
                                         volatile unsigned int* apSignal,
                                         unsigned __int64* apRead,
                                         bool abCache,
                                         BSEventFlag* apEventFlag)
{
    bool idValid = arID->uiID != 0xFFFFFFFF;
    if (!idValid && apBuffer == nullptr)
        return 0;

    unsigned int retries = 0;
    ControlRequest* request = BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemFileStreamer(&pStreamer->pControlRequestQueue->freeArea);
    if (request == nullptr)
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
            request = BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemFileStreamer(&pStreamer->pControlRequestQueue->freeArea);
        } while (request == nullptr);
    }

    request->pFile = apFile;
    request->pEventFlag = apEventFlag;
    request->pDest = apBuffer;
    request->uiSize = aSize;
    request->uiOffset = aOffset;
    request->puiSignal = apSignal;
    request->puiRead = apRead;
    request->uiPriority = aPriority;
    unsigned int id = arID->uiID;
    request->pRight = nullptr;
    request->pLeft = nullptr;
    request->uiID = id;
    request->bCache = idValid && abCache;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer_ControlRequest(&pStreamer->pControlRequestQueue->queued, request);
    return 1;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_Request_BSSystemFileStreamer_3

// @f4 0x141b4d1c0
namespace ns_BSSystemFileStreamer_Streamer_RequestAt {
class BSSystemFile {
public:
    unsigned int uiFlags;
    void* hFile;
};

class BSEventFlag {
public:
    void* hEvent;
};

class BSFixedString;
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

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

// Only the size (8 bytes) is known here.
class BSReadWriteLock {
public:
    unsigned int uiUnknown00;
    unsigned int uiUnknown04;
};

class BSCriticalSection {
public:
    CRITICAL_SECTION Section;   // guess: wraps a Windows critical section (40 bytes)
};

template<class T>
class BSTSingletonImplicit {
};

namespace BSTLocklessQueue {
    // Ring of N item pointers; each index field sits on its own 128-byte line.
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        void Add(T* apItem);
        T* Next();

        T* aBuffer[N];
        __declspec(align(128)) volatile unsigned int uiUnknownIndex0;   // meaning unknown
        __declspec(align(128)) volatile unsigned int uiUnknownIndex1;   // meaning unknown
        __declspec(align(128)) volatile unsigned int uiUnknownIndex2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknownLine3;             // meaning unknown
    };

    // N preallocated objects with a queue of used and a queue of free object pointers.
    template<class T, unsigned int N, unsigned int M> class ObjMultiProdCons {
    public:
        T aObjects[N];
        PtrMultiProdCons<T, 2 * N, M> used;   // guess: filled by Add, read by the control thread
        PtrMultiProdCons<T, 2 * N, M> free;   // guess: source of new requests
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
    ControlRequest* pRequest = pControlRequestQueue->free.Next();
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
            pRequest = pControlRequestQueue->free.Next();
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
    pControlRequestQueue->used.Add(pRequest);
    return true;
}

// src: PC_PDB_2019 0x141b4d1c0
bool BSSystemFileStreamer::Streamer::RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize,
                                               unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag)
{
    // Split the range into 64 KB aligned blocks and queue one cached request per block.
    unsigned __int64 uiStart = aOffset & ~0xFFFFull;
    unsigned __int64 uiTotal = ((aOffset + aSize + 0xFFFF) & ~0xFFFFull) - uiStart;
    unsigned __int64 uiLeft = uiTotal;
    while (uiLeft) {
        Request(apFile, arID, 0, 0x10000, uiStart, aPriority, 0, 0, true, apEventFlag);
        uiStart += 0x10000;
        uiLeft -= 0x10000;
    }
    return uiLeft < uiTotal;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_RequestAt

// @f4 0x141b4d330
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
    uint64_t uiRequestID = (uint64_t)_InterlockedIncrement64(&uiUncacheRequestID);

    SetEvent(ControlHasWork.m_Handle);

    if (abBlock)
    {
        while (uiRequestID > uiUncachedHandledID)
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

// @f4 0x141b4d3c0
namespace ns_BSSystemFileStreamer_Streamer_RunControl {
extern "C" {
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void *, unsigned long, int);
__declspec(dllimport) int __stdcall ResetEvent(void *);
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) int __stdcall VirtualFree(void *, size_t, unsigned long);
}
struct BSEventFlag {
  void *handle;
};
struct BSSystemFile;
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
  Streamer *owner;
  unsigned &busy;
  Entry *&head;
  Entry **&tail;
};
// The polling call takes the address of the captured queue state.
extern void lambda_1892d44c_operator_call(ReadPoll *);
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
    SetEvent(PhysicalHasWork.handle);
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
  unsigned arrival = 0;
  ReadPoll pollReads = {this, cachedBusyCount, preloadQueueHead, ppreloadQueueTail};
  PhysicalRequest *physical = 0;
  uint64_t lastOffset = ~uint64_t(0);
  unsigned lastID = ~0u, wait = ~0u;
  while (bRun || cachedBusyCount) {
    WaitForSingleObjectEx(ControlHasWork.handle, wait, 0);
    ResetEvent(ControlEndPhase.handle);
    do {
      lambda_1892d44c_operator_call(&pollReads);
      while (ControlRequest *req = pControlRequestQueue->Queued.Next()) {
        req->ArrivalID = arrival++;
        Schedule(req);
      }
      ControlRequest *req = FindBestRequest(lastID, lastOffset);
      if (req) {
        if (req->bCache) {
          bool preload = req->isPreload();
          uint64_t page = req->uiOffset >> 16;
          Entry **slot = FindSlot(req->uiID, page);
          Entry *entry = *slot;
          if (entry && entry != pTombstone) {
            Unschedule(req);
            if (!preload) {
              req->pRight = entry->pWaiting;
              entry->pWaiting = req;
            }
            if (!entry->uiBusy) {
              if (UpdateEntryFileVersion(entry)) {
                *ppreloadQueueTail = entry;
                ppreloadQueueTail = &entry->pReloadRight;
                *ppreloadQueueTail = 0;
                entry->uiBusy = 1;
              } else {
                ServiceRequestsFromCache(entry);
                if (entry->uiTotalBytes)
                  _InterlockedIncrement(&entry->Referenced);
                else
                  _InterlockedExchange(&entry->Referenced, 0);
              }
            } else if (!preload)
              _InterlockedIncrement(&entry->Referenced);
            if (preload)
              release(req);
          } else {
            if (!physical)
              physical = pPhysicalRequestQueue->Free.Next();
            if (physical && (entry = GetEntry(req->uiID, page, slot)) != 0) {
              Unschedule(req);
              req->pRight = 0;
              entry->pWaiting = preload ? 0 : req;
              ++cachedBusyCount;
              ++Misses;
              physical->pFile = req->pFile;
              physical->uiOffset = page << 16;
              lastOffset = physical->uiOffset;
              physical->pEntry = entry;
              physical->pReq = 0;
              physical->uiID = req->uiID;
              lastID = physical->uiID;
              if (preload)
                release(req);
              issue(physical);
            }
          }
        } else {
          if (!physical)
            physical = pPhysicalRequestQueue->Free.Next();
          if (physical) {
            Unschedule(req);
            if (req->pDest) {
              physical->pFile = req->pFile;
              physical->uiOffset = lastOffset = req->uiOffset;
              physical->pEntry = 0;
              physical->pReq = req;
              physical->uiID = req->uiID;
              lastID = physical->uiID;
              issue(physical);
            } else {
              auto signal = req->puiSignal;
              BSEventFlag *event = req->pEventFlag;
              release(req);
              if (signal) {
                unsigned completed = *signal;
                *signal = completed + 1;
              }
              if (event)
                SetEvent(event->handle);
            }
          }
        }
      }
      if (preloadQueueHead) {
        if (!physical)
          physical = pPhysicalRequestQueue->Free.Next();
        if (physical) {
          Entry *entry = preloadQueueHead;
          ControlRequest *first = entry->pWaiting;
          if (first) {
            physical->pFile = first->pFile;
            physical->uiOffset = entry->uiPageNo << 16;
            physical->pReq = 0;
            physical->pEntry = entry;
            physical->uiID = first->uiID;
            ++cachedBusyCount;
            pPhysicalRequestQueue->Queued.Add(physical);
            SetEvent(PhysicalHasWork.handle);
            physical = 0;
          } else
            discard(entry);
          preloadQueueHead = entry->pReloadRight;
          entry->pReloadRight = 0;
          if (!preloadQueueHead)
            ppreloadQueueTail = &preloadQueueHead;
        }
      }
    } while (bRun && (pLowestPrio || preloadQueueHead) && !pActiveControl);
    if (cachedBusyCount)
      lambda_1892d44c_operator_call(&pollReads);
    bSignaledForWait = false;
    if (!pLowestPrio && !cachedBusyCount) {
      SetEvent(ControlEndPhase.handle);
      arrival = 0;
      wait = ~0u;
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
        for (uint64_t id = uiUncachedHandledID + 1; id <= uiUncacheRequestID; ++id)
          uiUncachedHandledID = id;
      }
    } else
      wait = 2;
  }
}
} // namespace BSSystemFileStreamer
}   // namespace ns_BSSystemFileStreamer_Streamer_RunControl

// @f4 0x141b4dc30
namespace ns_BSSystemFileStreamer_Streamer_RunPhysicalRead {
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(void *, unsigned long, int);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);

struct ChunkRequest {
  char header[0x18];
  unsigned __int64 transferred;
  void *context;
  void *buffer;
  char rangeState[0x1c];
  unsigned state;
};
typedef volatile unsigned CompletionTag;
struct ReadRequest {
  char header[0x40];
  void **event;
  unsigned __int64 size;
  char readState[0x20];
  CompletionTag *completionCount;
  volatile __int64 *totalBytes;
  void *buffer;
};
struct ReadResult {
  unsigned status;
};
struct QueueEntry {
  void *stream;
  ReadResult *result;
  ChunkRequest *chunk;
  ReadRequest *read;
};
struct EntryRing {
  QueueEntry *slots[8];
  char producerSpace[0x40];
  volatile unsigned readIndex;
  char readerSpace[0x7c];
  volatile unsigned writeIndex;
  char writerSpace[0x7c];
  QueueEntry *pop() {
    QueueEntry *item;
    if (readIndex == writeIndex)
      item = 0;
    else {
      item = slots[readIndex];
      readIndex = (readIndex + 1) & 7;
      _mm_mfence();
    }
    return item;
  }
  void push(QueueEntry *item) {
    unsigned spins = 0;
    while (((writeIndex + 1) & 7) == (readIndex & 7)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else
        Sleep(1);
    }
    slots[writeIndex] = item;
    // Publish the slot before advancing the producer index.
    _mm_mfence();
    writeIndex = (writeIndex + 1) & 7;
  }
};
struct ReadQueues {
  char header[0x100];
  EntryRing pending, recycled;
};
struct ReadStorage {
  char poolState[0x150200];
  char completed;
};
struct ReadThread {
  char threadState[0x118];
  void *progressEvent;
  void *wakeEvent;
  char cacheState[0xb0];
  ReadStorage *storage;
  ReadQueues *queues;
  void *chunks;
  char workerState[0x84];
  volatile bool running;
};
extern unsigned BSSystemFile_DoReadAt(ReadResult *, void *, unsigned __int64, void *,
                              unsigned __int64 *);
extern void BSTLocklessQueue_PtrSingleProdCons_BSSystemFileStreamer_Entry_8192_Add(void *, ChunkRequest *);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer_ControlRequest(void *, ReadRequest *);
void BSSystemFileStreamer_Streamer_RunPhysicalRead(ReadThread *worker) {
  while (worker->running) {
    WaitForSingleObjectEx(worker->wakeEvent, ~0UL, 1);
    unsigned completed = 0;
    for (QueueEntry *entry = worker->queues->pending.pop(); entry;
         entry = worker->queues->pending.pop()) {
      ChunkRequest *chunk = entry->chunk;
      void *stream = entry->stream;
      ReadRequest *read = entry->read;
      ReadResult *result = entry->result;
      entry->chunk = 0;
      worker->queues->recycled.push(entry);
      if (chunk) {
        unsigned status = BSSystemFile_DoReadAt(result, chunk->buffer, 0x10000, stream,
                                        &chunk->transferred);
        result->status &= 0x80000000;
        result->status |= status;
        chunk->state = 0;
        BSTLocklessQueue_PtrSingleProdCons_BSSystemFileStreamer_Entry_8192_Add(worker->chunks, chunk);
      } else {
        unsigned __int64 transferred = 0;
        unsigned status = BSSystemFile_DoReadAt(result, read->buffer, read->size,
                                        stream, &transferred);
        result->status &= 0x80000000;
        result->status |= status;
        if (read->totalBytes)
          _InterlockedExchangeAdd64(read->totalBytes, transferred);
        CompletionTag *count = read->completionCount;
        void **event = read->event;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer_ControlRequest(&worker->storage->completed, read);
        if (count) {
          const unsigned nextTag = *count + 1;
          *count = nextTag;
        }
        if (event)
          SetEvent(*event);
      }
      if (++completed >= 16) {
        SetEvent(worker->progressEvent);
        completed = 0;
      }
    }
    if (completed)
      SetEvent(worker->progressEvent);
  }
}
}   // namespace ns_BSSystemFileStreamer_Streamer_RunPhysicalRead

// @f4 0x141b4def0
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
void BSTIntrusiveRBTree_Insert_BSSystemFileStreamer(BSSystemFileStreamer::ControlRequest*& root,
                   BSSystemFileStreamer::ControlRequest* node,
                   BSSystemFileStreamer::ControlRequest*& out);
void BSTIntrusiveRBTree_Insert_BSSystemFileStreamer_2(BSSystemFileStreamer::ControlRequest*& root,
                   BSSystemFileStreamer::ControlRequest* node,
                   BSSystemFileStreamer::ControlRequest*& out);
void BSTIntrusiveRBTree_ReplaceTreeNode(BSSystemFileStreamer::ControlRequest*& root,
                   BSSystemFileStreamer::ControlRequest* oldNode,
                   BSSystemFileStreamer::ControlRequest* newNode);
}

void BSSystemFileStreamer::Streamer::Schedule(ControlRequest* apReq)
{
    ControlRequest* pcurr = apReq;
    BSTIntrusiveRBTree_Insert_BSSystemFileStreamer(pFileTree, apReq, pcurr);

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

    BSTIntrusiveRBTree_Insert_BSSystemFileStreamer_2(pPrioTree, apReq, pcurr);

    ControlRequest* pLowestPrio = this->pLowestPrio;
    if (pLowestPrio == nullptr ||
        (((unsigned __int64)apReq->uiPriority << 32) | apReq->ArrivalID) <
            (((unsigned __int64)pLowestPrio->uiPriority << 32) | pLowestPrio->ArrivalID))
    {
        this->pLowestPrio = apReq;
    }
}
}   // namespace ns_BSSystemFileStreamer_Streamer_Schedule

// @f4 0x141b4e000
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
            ControlRequest* pParent;   // 10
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
    T* pBest = 0;
    Key kBestKey;
    kBestKey.Offset = (unsigned __int64)-1;
    kBestKey.FileID = (unsigned int)-1;
    T* pNode = apTreeRoot;
    while (pNode && !(kBestKey == arKey))
    {
        Key kNodeKey = Access::GetKey(pNode);
        if (!(kNodeKey < arKey) && kNodeKey < kBestKey)
        {
            pBest = pNode;
            kBestKey = kNodeKey;
        }
        if (arKey < kNodeKey)
            pNode = Access::GetLeft(pNode);
        else if (arKey > kNodeKey)
            pNode = Access::GetRight(pNode);
    }
    return pBest;
}

template class BSTIntrusiveRBTree<BSSystemFileStreamer::ControlRequest, BSSystemFileStreamer::ControlRequestTree::FileKey,
    BSSystemFileStreamer::ControlRequestTree::FileAccess>;
}   // namespace ns_BSTIntrusiveRBTree_Search_BSSystemFileStreamer

// @f4 0x141b4e0f0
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

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer_ControlRequest(void* queue, BSSystemFileStreamer::ControlRequest* req);

bool BSSystemFileStreamer::Streamer::ServiceRequestFromCache(
    BSSystemFileStreamer::ControlRequest*& apReq,
    BSSystemFileStreamer::Entry* apEntry)
{
    unsigned __int64 remaining = apEntry->uiTotalBytes;
    unsigned __int16 off = (unsigned __int16)apReq->uiOffset;

    if (remaining >= off)
        remaining -= off;
    else
        remaining = 0;

    unsigned __int64 uiSize = apReq->uiSize;
    unsigned __int64 count = remaining >= uiSize ? uiSize : remaining;

    if (count != 0)
    {
        apReq->uiSize = uiSize - count;
        apReq->uiOffset += count;

        __int64* puiRead = apReq->puiRead;
        if (puiRead)
            _InterlockedExchangeAdd64(puiRead, (__int64)count);

        char* pDest = apReq->pDest;
        if (pDest)
        {
            memcpy_s(pDest, (size_t)count, (char*)apEntry->pBuffer + off, (size_t)count);
            apReq->pDest += count;
        }
    }
    else
        apReq->uiSize = 0;

    ++ServicedFromCache;

    if (apReq->uiSize != 0 && (apEntry->uiTotalBytes >= 0x10000 || count != remaining))
        return false;

    SignalPtr signal = apReq->puiSignal;
    HANDLE* event = apReq->pEventFlag;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemFileStreamer_ControlRequest((char*)pControlRequestQueue + 0x150200, apReq);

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

// @f4 0x141b4e220
namespace ns_BSSystemFileStreamer_Streamer_ServiceRequestsFromCache {
struct ReqNode
{
    char pad00[0x20];
    ReqNode* left;          // 0x20
    ReqNode* right;         // 0x28
    char pad30[8];
    uint64_t parentAndBlack;// 0x38
    char pad40[0x10];
    uint64_t uiOffset;      // 0x50
    char pad58[8];
    ReqNode* nextWaiting;   // 0x60
    char pad68[0x20];
    uint32_t uiID;          // 0x88
};

struct CacheEntry
{
    char pad00[0x10];
    uint64_t uiPageNo;      // 0x10
    char pad18[0x18];
    ReqNode* pWaiting;      // 0x30
    char pad38[0x10];
    uint32_t uiID;          // 0x48
};

struct FileStreamer
{
    char pad00[0x260];
    ReqNode* pFileTree;     // 0x260
};

struct FileKey
{
    uint64_t offset;
    uint32_t fileID;
};

bool BSSystemFileStreamer_Streamer_ServiceRequestFromCache(FileStreamer* streamer, ReqNode** request, CacheEntry* entry);
void BSSystemFileStreamer_Streamer_Schedule(FileStreamer* streamer, ReqNode* request);
ReqNode* BSTIntrusiveRBTree_Search_BSSystemFileStreamer(ReqNode* fileTree, const FileKey* key);
ReqNode* BSSystemFileStreamer_Streamer_Unschedule(FileStreamer* streamer, ReqNode* request);

unsigned int BSSystemFileStreamer_Streamer_ServiceRequestsFromCache(FileStreamer* self, CacheEntry* apEntry)
{
    unsigned int count = 0;
    ReqNode* pWaiting = apEntry->pWaiting;
    ReqNode* found;
    ReqNode* preq = pWaiting;

    for (; pWaiting != nullptr; preq = pWaiting)
    {
        pWaiting = pWaiting->nextWaiting;
        if (!BSSystemFileStreamer_Streamer_ServiceRequestFromCache(self, &preq, apEntry))
            BSSystemFileStreamer_Streamer_Schedule(self, preq);
        ++count;
    }

    uint64_t pageKey = apEntry->uiPageNo << 16;
    uint32_t fileID = apEntry->uiID;
    apEntry->pWaiting = nullptr;

    FileKey key;
    key.offset = pageKey;
    key.fileID = fileID;
    found = BSTIntrusiveRBTree_Search_BSSystemFileStreamer(self->pFileTree, &key);
    preq = found;

    while (found != nullptr)
    {
        if (found->uiID != fileID || (found->uiOffset & 0xffffffffffff0000ull) != pageKey)
            break;

        ReqNode* successor = nullptr;
        ReqNode* node = found;
        ReqNode* right = found->right;
        if (right != nullptr)
        {
            successor = right;
            for (ReqNode* i = right->left; i != nullptr; i = i->left)
                successor = i;
        }
        else
        {
            uint64_t parentBits = found->parentAndBlack & ~1ull;
            while (parentBits != 0)
            {
                if (successor != nullptr)
                    break;
                ReqNode* parent = (ReqNode*)parentBits;
                if (parent->left == node)
                    successor = parent;
                else
                {
                    node = parent;
                    parentBits = parent->parentAndBlack & ~1ull;
                }
            }
        }

        do
        {
            found = BSSystemFileStreamer_Streamer_Unschedule(self, found);
            if (!BSSystemFileStreamer_Streamer_ServiceRequestFromCache(self, &preq, apEntry))
                BSSystemFileStreamer_Streamer_Schedule(self, preq);
            ++count;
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
    return count;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_ServiceRequestsFromCache

// @f4 0x141b4e3b0
namespace ns_BSTScatterTableKernel_SetAt_BSSystemFileStreamer {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSSystemFileStreamer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSSystemFileStreamer(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSSystemFileStreamer(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSSystemFileStreamer

// @f4 0x141b4e680
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_SetSize {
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
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_SetSize

// @f4 0x141b4e770
namespace ns_BSSystemFileStreamer_Streamer_SetThreadEventFlag {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(uint32_t dwTlsIndex, void* lpTlsValue);

struct BSSystemFileStreamer_Streamer_SetThreadEventFlag_Struct {
    uint8_t unk00[0x26c];
    uint32_t tlsIndex;
};

extern "C" void* BSSystemFileStreamer_Streamer_SetThreadEventFlag(BSSystemFileStreamer_Streamer_SetThreadEventFlag_Struct* self, void* value)
{
    void* old = TlsGetValue(self->tlsIndex);
    TlsSetValue(self->tlsIndex, value);
    return old;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_SetThreadEventFlag

// @f4 0x141b4e800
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
            bool IsRed() const { return (uiParentAndColor & 1) != 0; }
            void SetRed(bool abRed) { uiParentAndColor = abRed ? (uiParentAndColor | 1) : (uiParentAndColor & ~1ULL); }
            ControlRequest* GetParent() const { return reinterpret_cast<ControlRequest*>(uiParentAndColor & ~1ULL); }
            void SetParent(ControlRequest* apParent) { uiParentAndColor = (uiParentAndColor & 1) | reinterpret_cast<unsigned __int64>(apParent); }

            ControlRequest* pLeft;                // 0x00
            ControlRequest* pRight;               // 0x08
            ControlRequest** ppRoot;              // 0x10 the tree's root slot
            unsigned __int64 uiParentAndColor;    // 0x18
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

// @f4 0x141b4e950
namespace ns_BSSystemFileStreamer_Streamer_UpdateEntryFileVersion {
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
    CacheNode* prev;
    CacheNode* next;
    uint64_t pad10;
    void* field18;
    uint8_t pad20[0x18];
    void* field38;
    uint64_t pad40;
    uint32_t index;
    uint32_t field4c;
    volatile long lockWord;
    volatile long counter54;
    uint32_t listKind;
};

struct CacheManager {
    uint8_t pad0[0x38];
    void** table;
    uint8_t pad40[0x10];
    uint64_t rwLock;
    uint8_t pad58[0x1c8];
    CacheNode* list0;
    CacheNode* list1;
    uint8_t pad230[0x40];
    int32_t list1Count;
};

extern "C" bool BSSystemFileStreamer_Streamer_UpdateEntryFileVersion(CacheManager* self, CacheNode* node) {
    uint32_t idx = node->index;
    void* entry;
    {
        ReadLockGuard guard(&self->rwLock);
        entry = self->table[idx];
    }

    bool changed = (entry != node->field38);
    if (changed) {
        uint32_t spin = 0;
        while (_InterlockedCompareExchange(&node->lockWord, 0x80000000L, 0) == 0) {
            if (spin < 10000) {
                ++spin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }

        CacheNode* next = node->next;
        if (next) {
            if (node->listKind != 0) {
                CacheNode*& head = self->list1;
                if (next == node) {
                    head = 0;
                    self->list1Count--;
                } else {
                    if (node == head) {
                        head = next;
                    }
                    next->prev = node->prev;
                    node->prev->next = next;
                    self->list1Count--;
                }
            } else {
                if (next == node) {
                    self->list0 = 0;
                } else {
                    if (node == self->list0) {
                        self->list0 = next;
                    }
                    next->prev = node->prev;
                    node->prev->next = next;
                }
            }
            node->next = 0;
            node->prev = 0;
        }

        _InterlockedIncrement(&node->counter54);
        node->field38 = entry;
        node->field18 = 0;
        node->field4c = 1;
        _mm_mfence();
        long cur = node->lockWord;
        long prev;
        do {
            prev = cur;
            cur = _InterlockedCompareExchange(&node->lockWord, cur - 0x80000000L, cur);
        } while (cur != prev);
    }
    return changed;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_UpdateEntryFileVersion

// @f4 0x141b4eab0
namespace ns_BSSystemFileStreamer_Streamer_UpdateFileVersion {
extern void BSReadWriteLock_LockForRead(uint64_t);
extern void BSReadWriteLock_UnlockRead(uint64_t);

void BSSystemFileStreamer_Streamer_UpdateFileVersion(int64_t argument1,uint32_t *argument2)
{
  int64_t value1;
  int64_t *value2;

  if (*argument2 != 0xffffffff) {
    value1 = argument1 + 0x50;
    BSReadWriteLock_LockForRead((uint64_t)(value1));
    value2 = (int64_t *)(*(int64_t *)(argument1 + 0x38) + (uint64_t)*argument2 * 8);
_InterlockedIncrement64((__int64 *)(value2));
    if (value1 != 0) {
      BSReadWriteLock_UnlockRead((uint64_t)(value1));
    }
  }
  return;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_UpdateFileVersion

// @f4 0x141b4eb00
namespace ns_BSSystemFileStreamer_Streamer_WaitInactive {
// The Win32 functions used here (kernel32), declared by hand: the build has no Windows SDK headers.
struct CRITICAL_SECTION
{
    uint8_t opaque[0x28];
};
typedef void*         HANDLE;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) int __stdcall SetEvent(HANDLE event);
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObjectEx(HANDLE handle, DWORD milliseconds, int alertable);

// Holds a critical section for its scope.
struct CriticalSectionLock
{
    CriticalSectionLock(CRITICAL_SECTION* cs) : section(cs) { EnterCriticalSection(section); }
    ~CriticalSectionLock()
    {
        if (section)
            LeaveCriticalSection(section);
    }

    CRITICAL_SECTION* section;
};

// src: reasoned (a worker thread controller)
struct Worker
{
    void BSSystemFileStreamer_Streamer_WaitInactive(DWORD timeout);

    uint8_t          unk000[0x118];
    HANDLE           wakeEvent; // 0x118
    uint8_t          unk120[8];
    HANDLE           doneEvent; // 0x128
    uint8_t          unk130[0x50];
    CRITICAL_SECTION lock;      // 0x180
};

// Wakes the worker and waits (up to the timeout) for it to finish, holding the lock.
void Worker::BSSystemFileStreamer_Streamer_WaitInactive(DWORD timeout)
{
    CriticalSectionLock locker(&lock);
    SetEvent(wakeEvent);
    WaitForSingleObjectEx(doneEvent, timeout, 0);
}
}   // namespace ns_BSSystemFileStreamer_Streamer_WaitInactive

// @f4 0x141b4eb70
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

struct WaitOwner
{
	uint8_t unk000[0x118];
	HANDLE unk118;
	uint64_t unk120;
	HANDLE unk128;
	uint8_t unk130[0x50];
	CRITICAL_SECTION unk180;
	uint8_t unk1a8[0xce];
	volatile bool unk276;

	void BSSystemFileStreamer_Streamer_WaitOnSignalCount(volatile uint32_t* a_counter, uint32_t a_target, bool a_useLock, HANDLE* a_event);
};

// Waits until *a_counter reaches a_target, by event, locked condition wait, or spinning sleep.
void WaitOwner::BSSystemFileStreamer_Streamer_WaitOnSignalCount(volatile uint32_t* a_counter, uint32_t a_target, bool a_useLock, HANDLE* a_event)
{
	if (a_event) {
		if (*a_counter < a_target) {
			SetEvent(unk118);
			while (*a_counter < a_target) {
				WaitForSingleObjectEx(*a_event, INFINITE, FALSE);
			}
		}
	} else if (a_useLock) {
		while (*a_counter < a_target) {
			CriticalSectionLocker locker(&unk180);
			if (*a_counter < a_target) {
				if (!unk276) {
					unk276 = true;
					SetEvent(unk118);
				}
				WaitForSingleObjectEx(unk128, BSSystemFileStreamer_SignalCountWaitMS, FALSE);
			}
		}
	} else {
		uint32_t spins = 0;
		while (*a_counter < a_target) {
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

// @f4 0x142aee080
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
