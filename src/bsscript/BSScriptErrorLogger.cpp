// Functions of bsscript/BSScriptErrorLogger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x14270a120
namespace ns_BSScript_ICachedErrorMessage_ctor {
struct DispatchObject { const void* dispatch; };
extern const char BSScript_ICachedErrorMessage_vftable[];

DispatchObject* BSScript_ICachedErrorMessage_ctor(DispatchObject* self)
{
    self->dispatch = BSScript_ICachedErrorMessage_vftable;
    return self;
}
}   // namespace ns_BSScript_ICachedErrorMessage_ctor

// @f4 0x14270a140
namespace ns_BSScript_ICachedErrorMessage_dtor {
extern char BSScript_ICachedErrorMessage_vftable;

void BSScript_ICachedErrorMessage_dtor(void *object) {
  *reinterpret_cast<char **>(object) = &BSScript_ICachedErrorMessage_vftable;
}
}   // namespace ns_BSScript_ICachedErrorMessage_dtor

// @f4 0x14270a160
namespace ns_BSScript_ErrorLogger_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const char* text);

    const char* data;
};

// The end mark of a hash map's chains.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef_402;

// A hash map with open chains in one block.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_402), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

namespace BSScript {
// A script log line.  src: modding community (Buffout 4 PDB, name)
struct LogEvent;

// Writes script errors to a log and tells listeners about them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ErrorLogger : public BSTEventSource<LogEvent> {
public:
    ErrorLogger(const char* logName);
    virtual ~ErrorLogger();

    BSFixedString logName;
    BSReadWriteLock dataLock;
    BSTHashMap errorCounts;
};

// src: modding community (Buffout 4 PDB)
ErrorLogger::ErrorLogger(const char* logName) : logName(logName)
{
}
}
}   // namespace ns_BSScript_ErrorLogger_ctor

// @f4 0x14270a220
namespace ns_BSScript_ErrorLogger_dtor {
uint64_t BSTScatterTableBase_dtor_BSScriptErrorLogger(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTEventSource_BSScript_LogEvent_dtor(uint64_t);

extern unsigned char BSScript_ErrorLogger_vftable[];

uint64_t BSScript_ErrorLogger_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x78) - 0x78) = reinterpret_cast<uintptr_t>(BSScript_ErrorLogger_vftable);
    BSTScatterTableBase_dtor_BSScriptErrorLogger((arg1 + 0x78));
    BSFixedString_dtor(arg1 + 0x60);
    return BSTEventSource_BSScript_LogEvent_dtor(arg1 + 0x8);
}
}   // namespace ns_BSScript_ErrorLogger_dtor

// @f4 0x14270a260
namespace ns_BSScript_ErrorLogger_GetThreadFatalCount {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

namespace BSCRC32
{
    void GenerateCRC(uint32_t& out, uint32_t data, uint32_t seed) throw();
}

struct PerThreadErrorCounts
{
    uint32_t fatalCount;
    volatile uint32_t m4;
    volatile uint32_t m8;
};

struct Entry
{
    uint32_t key;
    PerThreadErrorCounts value;
    Entry* next;
};

struct AutoLock
{
    explicit AutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(0); }
    ~AutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }
    BSSpinLock* lock;
};

struct HashTable
{
    char pad00[0x0c];
    uint32_t capacity;
    char pad10[8];
    Entry* sentinel;
    char pad20[8];
    Entry* entries;

    bool Find(uint32_t key, PerThreadErrorCounts& out) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Entry* tbl = entries;
        Entry* found = 0;
        if (tbl)
        {
            Entry* e = tbl + (uint64_t)((capacity - 1) & hash);
            if (e && e->next)
            {
                do
                {
                    if (e->key == key)
                        break;
                    e = e->next;
                    if (e && e == sentinel)
                        e = 0;
                } while (e);
                found = e;
            }
        }
        if (found)
        {
            out = found->value;
            return true;
        }
        return false;
    }
};

struct ErrorLogger
{
    char pad00[0x68];
    BSSpinLock DataLock;
    HashTable ThreadErrors;

    unsigned int GetThreadFatalCount() const;
};

unsigned int ErrorLogger::GetThreadFatalCount() const
{
    AutoLock lock((BSSpinLock*)&DataLock);
    PerThreadErrorCounts errorCounts;
    errorCounts.fatalCount = 0;
    uint32_t threadId = GetCurrentThreadId();
    ThreadErrors.Find(threadId, errorCounts);
    return errorCounts.fatalCount;
}
}   // namespace ns_BSScript_ErrorLogger_GetThreadFatalCount

// @f4 0x14270a340
namespace ns_BSScript_ErrorLogger_GetThreadErrorCount {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed) throw();

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct ThreadData
{
    ThreadData() throw() : first(0), second(0), third(0) {}

    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct Entry
{
    uint32_t key;                       // 0x00: thread id
    ThreadData value;         // 0x04
    Entry* next;              // 0x10: null when the slot is empty
};

// Finds the entry for the key in the hashed bucket chain, or null.
static Entry* Find(Entry* entries, uint32_t capacity, Entry* sentinel,
                                       uint32_t hash, uint32_t key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}

struct Owner
{
    uint32_t BSScript_ErrorLogger_GetThreadErrorCount();

    char pad00[0x68];
    BSSpinLock lock;                    // 0x68
    char pad70[0xc];
    uint32_t capacity;                  // 0x7c
    char pad80[8];
    Entry* sentinel;          // 0x88
    char pad90[8];
    Entry* entries;           // 0x98
};

// Under the lock, looks up the current thread's data and returns its second field (0 when absent).
uint32_t Owner::BSScript_ErrorLogger_GetThreadErrorCount()
{
    BSAutoLock guard(&lock);
    ThreadData data;
    uint32_t threadId = GetCurrentThreadId();
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, threadId, 0);
    Entry* found = Find(entries, capacity, sentinel, hash, threadId);
    if (found)
        data = found->value;
    return data.second;
}
}   // namespace ns_BSScript_ErrorLogger_GetThreadErrorCount

// @f4 0x14270a510
namespace ns_BSScript_ErrorLogger_GetGlobalFatalCount {
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
    {
        return apEntry < apEntryEnd && !apEntry->pNext;
    }

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEntryEnd;

        ConstIterator() : pEntry(0), pEntryEnd(0) {}
        ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEntryEnd && !pEntry->pNext);
            return *this;
        }
        const Entry& operator*() const { return *pEntry; }
        bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        for (ConstIterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
            arFunctor(*iter);
    }

    ConstIterator begin() const
    {
        ConstIterator iter;
        if (pEntries)
        {
            iter.pEntryEnd = pEntries + uiCapacity;
            iter.pEntry = pEntries;
            while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
                ++iter.pEntry;
        }
        return iter;
    }
    ConstIterator end() const
    {
        if (pEntries)
            return ConstIterator(pEntries + uiCapacity, pEntries + uiCapacity);
        return ConstIterator();
    }

    uint64_t uiHashPolicy;
    uint32_t uiSize;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pEndOfList;
    uint64_t uiAllocator;
    Entry* pEntries;
};

namespace BSScript
{
    struct LogEvent;

    template <class Event>
    class BSTEventSource
    {
    public:
        uint64_t SinkStorage[11];
    };

    class ErrorLogger : public BSTEventSource<LogEvent>
    {
    public:
        struct PerThreadErrorCounts
        {
            uint32_t uiFatalCount;
            uint32_t uiErrorCount;
            uint32_t uiWarningCount;
        };

        virtual ~ErrorLogger();

        unsigned int GetGlobalFatalCount() const;

        struct FatalCountFunctor
        {
            unsigned int uiFatalCount;
            FatalCountFunctor() : uiFatalCount(0) {}
            void operator()(const BSTHashMap<unsigned int, PerThreadErrorCounts>::Entry& arEntry) { uiFatalCount += arEntry.value.uiFatalCount; }
        };

        const BSFixedString sLogName;
        mutable BSSpinLock DataLock;
        BSTHashMap<unsigned int, PerThreadErrorCounts> ThreadErrors;
    };

    // src: PC_PDB_2019 0x14270a510
    unsigned int ErrorLogger::GetGlobalFatalCount() const
    {
        BSAutoLock<BSSpinLock> DataLocker(DataLock);
        FatalCountFunctor kCounter;
        ThreadErrors.ForEach(kCounter);
        return kCounter.uiFatalCount;
    }
}
}   // namespace ns_BSScript_ErrorLogger_GetGlobalFatalCount

// @f4 0x14270a5e0
namespace ns_BSScript_ErrorLogger_GetGlobalErrorCount {
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
    {
        return apEntry < apEntryEnd && !apEntry->pNext;
    }

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEntryEnd;

        ConstIterator() : pEntry(0), pEntryEnd(0) {}
        ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEntryEnd && !pEntry->pNext);
            return *this;
        }
        const Entry& operator*() const { return *pEntry; }
        bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        for (ConstIterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
            arFunctor(*iter);
    }

    ConstIterator begin() const
    {
        ConstIterator iter;
        if (pEntries)
        {
            iter.pEntryEnd = pEntries + uiCapacity;
            iter.pEntry = pEntries;
            while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
                ++iter.pEntry;
        }
        return iter;
    }
    ConstIterator end() const
    {
        if (pEntries)
            return ConstIterator(pEntries + uiCapacity, pEntries + uiCapacity);
        return ConstIterator();
    }

    uint64_t uiHashPolicy;
    uint32_t uiSize;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pEndOfList;
    uint64_t uiAllocator;
    Entry* pEntries;
};

namespace BSScript
{
    struct LogEvent;

    template <class Event>
    class BSTEventSource
    {
    public:
        uint64_t SinkStorage[11];
    };

    class ErrorLogger : public BSTEventSource<LogEvent>
    {
    public:
        struct PerThreadErrorCounts
        {
            uint32_t uiWarningCount;
            uint32_t uiErrorCount;
        };

        virtual ~ErrorLogger();

        unsigned int GetGlobalErrorCount() const;

        struct ErrorCountFunctor
        {
            unsigned int uiErrorCount;
            ErrorCountFunctor() : uiErrorCount(0) {}
            void operator()(const BSTHashMap<unsigned int, PerThreadErrorCounts>::Entry& arEntry) { uiErrorCount += arEntry.value.uiErrorCount; }
        };

        const BSFixedString sLogName;
        mutable BSSpinLock DataLock;
        BSTHashMap<unsigned int, PerThreadErrorCounts> ThreadErrors;
    };

    // src: PC_PDB_2019 0x14270a5e0
    unsigned int ErrorLogger::GetGlobalErrorCount() const
    {
        BSAutoLock<BSSpinLock> DataLocker(DataLock);
        ErrorCountFunctor kCounter;
        ThreadErrors.ForEach(kCounter);
        return kCounter.uiErrorCount;
    }
}
}   // namespace ns_BSScript_ErrorLogger_GetGlobalErrorCount

// @f4 0x14270a6b0
namespace ns_BSScript_ErrorLogger_GetGlobalWarningCount {
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
    {
        return apEntry < apEntryEnd && !apEntry->pNext;
    }

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEntryEnd;

        ConstIterator() : pEntry(0), pEntryEnd(0) {}
        ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEntryEnd && !pEntry->pNext);
            return *this;
        }
        const Entry& operator*() const { return *pEntry; }
        bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        for (ConstIterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
            arFunctor(*iter);
    }

    ConstIterator begin() const
    {
        ConstIterator iter;
        if (pEntries)
        {
            iter.pEntryEnd = pEntries + uiCapacity;
            iter.pEntry = pEntries;
            while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
                ++iter.pEntry;
        }
        return iter;
    }
    ConstIterator end() const
    {
        if (pEntries)
            return ConstIterator(pEntries + uiCapacity, pEntries + uiCapacity);
        return ConstIterator();
    }

    uint64_t uiHashPolicy;
    uint32_t uiSize;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pEndOfList;
    uint64_t uiAllocator;
    Entry* pEntries;
};

namespace BSScript
{
    struct LogEvent;

    template <class Event>
    class BSTEventSource
    {
    public:
        uint64_t SinkStorage[11];
    };

    class ErrorLogger : public BSTEventSource<LogEvent>
    {
    public:
        struct PerThreadErrorCounts
        {
            uint32_t uiFatalCount;
            uint32_t uiErrorCount;
            uint32_t uiWarningCount;
        };

        virtual ~ErrorLogger();

        unsigned int GetGlobalWarningCount() const;

        struct WarningCountFunctor
        {
            unsigned int uiWarningCount;
            WarningCountFunctor() : uiWarningCount(0) {}
            void operator()(const BSTHashMap<unsigned int, PerThreadErrorCounts>::Entry& arEntry) { uiWarningCount += arEntry.value.uiWarningCount; }
        };

        const BSFixedString sLogName;
        mutable BSSpinLock DataLock;
        BSTHashMap<unsigned int, PerThreadErrorCounts> ThreadErrors;
    };

    // src: PC_PDB_2019 0x14270a6b0
    unsigned int ErrorLogger::GetGlobalWarningCount() const
    {
        BSAutoLock<BSSpinLock> DataLocker(DataLock);
        WarningCountFunctor kCounter;
        ThreadErrors.ForEach(kCounter);
        return kCounter.uiWarningCount;
    }
}
}   // namespace ns_BSScript_ErrorLogger_GetGlobalWarningCount

// @f4 0x14270ab20
namespace ns_BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger {
struct CachedString {
    const char* data;
};

// Values the error text is built from when the message is first read.
struct ErrorCapture {
    const void* object;
    const void* name;
    uint32_t severity;
};

// Stack copy of a cached error message: vtable, the captured values, the cached text.
struct CachedErrorMessage {
    const void* const* vtable;
    const ErrorCapture* capture;
    CachedString message;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_vftable[];

void BSFixedString_ctor_void(CachedString* text);
void BSFixedString_dtor(CachedString* text);

struct ErrorLogger {
    void PostCachedError(CachedErrorMessage* message, uint32_t severity);
    void PostCachedError(const void* name, const void* object, uint32_t severity);
};

// Builds a cached error message for the object and logs it with the given severity.
void ErrorLogger::PostCachedError(const void* name, const void* object, uint32_t severity) {
    ErrorCapture capture = {object, name, severity};
    CachedErrorMessage message;
    message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_vftable;
    message.capture = &capture;
    BSFixedString_ctor_void(&message.message);
    PostCachedError(&message, severity);
    BSFixedString_dtor(&message.message);
}
}   // namespace ns_BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger

// @f4 0x14270ab90
namespace ns_BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger_2 {
// src: PC_PDB_2019 0x14270ab90

extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_vftable[];

class BSFixedString {
public:
    void* m_data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

namespace BSScript {
    class ICachedErrorMessage;

    class ErrorLogger {
    public:
        enum Severity : unsigned int {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

    private:
        void PostCachedError(ICachedErrorMessage const& aErrorFunctor, Severity aSeverity) throw();

        void PostCachedError(
            ICachedErrorMessage const& aErrorFunctor,
            char const* aFilename,
            unsigned int aLineNumber,
            Severity aSeverity) throw();
    };
}

struct LambdaClosure {
    char const* aFilename;
    unsigned int aLineNumber;
    BSScript::ICachedErrorMessage const* aErrorFunctor;
    BSScript::ErrorLogger::Severity aSeverity;

    LambdaClosure(
        char const* fn,
        unsigned int ln,
        BSScript::ICachedErrorMessage const& ef,
        BSScript::ErrorLogger::Severity sev) :
        aFilename(fn),
        aLineNumber(ln),
        aErrorFunctor(&ef),
        aSeverity(sev)
    {}
};

struct CachedErrorMessageWrapper {
    void const* vtable;
    LambdaClosure const* m_functor;
    BSFixedString m_msg;

    CachedErrorMessageWrapper(LambdaClosure const& c) :
        vtable(BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_vftable),
        m_functor(&c),
        m_msg()
    {}
};

// src: PC_PDB_2019 0x14270ab90
void BSScript::ErrorLogger::PostCachedError(
    ICachedErrorMessage const& aErrorFunctor,
    char const* aFilename,
    unsigned int aLineNumber,
    Severity aSeverity) throw()
{
    LambdaClosure closure(aFilename, aLineNumber, aErrorFunctor, aSeverity);
    CachedErrorMessageWrapper wrapper(closure);
    PostCachedError(*(BSScript::ICachedErrorMessage const*)&wrapper, aSeverity);
}
}   // namespace ns_BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger_2

// @f4 0x14270b5d0
namespace ns_lambda_c7936a9e_operator_call {
// src: PC_PDB_2019 0x14270b5d0

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(BSFixedString const&);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString const&);
    BSFixedString& operator=(char const*);
    const char* QString() const;

    void* data;
};

struct MessageSink
{
    void** vtable;
};

struct ErrorLogger
{
    const char* fileName;
    unsigned int lineNumber;
    char pad0c[4];
    MessageSink* sink;
    unsigned int severity;
};

extern "C"
{
    int BSsprintf_char_u_int64_char(char*, size_t, char const*, ...);
    extern BSFixedString sInfoSeverityC_BSScriptErrorLogger;
    extern BSFixedString sErrorSeverityC_BSScriptErrorLogger;
    extern BSFixedString sWarningSeverityC_BSScriptErrorLogger;
    extern BSFixedString sFatalSeverityC_BSScriptErrorLogger;
    extern BSFixedString sInvalidSeverityC_BSScriptErrorLogger;
}

void lambda_c7936a9e_operator_call(ErrorLogger* logger, BSFixedString* arsMessage) throw()
{
    char messageBuffer[0x400];
    BSFixedString severityString;

    switch (logger->severity)
    {
    case 0: severityString = sInfoSeverityC_BSScriptErrorLogger; break;
    case 1: severityString = sWarningSeverityC_BSScriptErrorLogger; break;
    case 2: severityString = sErrorSeverityC_BSScriptErrorLogger; break;
    case 3: severityString = sFatalSeverityC_BSScriptErrorLogger; break;
    case 4: severityString = sInvalidSeverityC_BSScriptErrorLogger; break;
    }

    BSFixedString errMessage;
    MessageSink* sink = logger->sink;
    ((void (*)(MessageSink*, BSFixedString&))sink->vtable[1])(sink, errMessage);

    const char* errText = errMessage.QString();
    const char* severityText = severityString.QString();
    BSsprintf_char_u_int64_char(messageBuffer, 0x400, "%s(%u) : %s: %s",
                  logger->fileName, logger->lineNumber, severityText, errText);
    *arsMessage = messageBuffer;
}
}   // namespace ns_lambda_c7936a9e_operator_call

// @f4 0x14270b730
namespace ns_BSScript_CacheMessageAndCall_lambda_96ccd348_lambda_8e345439 {
// The arguments of the report: how many items and where they start.
struct MessageArgs
{
    uint32_t count;      // 0x00
    uint32_t pad;        // 0x04
    void* items;         // 0x08
};

// The error message handed to the reporter: its vtable and the object it belongs to.
struct CachedErrorMessage
{
    const void* vtable;  // 0x00
    void* owner;         // 0x08
};

// A scratch object that lives for the duration of the report.
struct Scratch
{
    uint64_t first;
    uint64_t second;
};

extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_vftable;

void BSFixedString_ctor_void(Scratch* scratch);
void BSFixedString_dtor(Scratch* scratch);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* items, CachedErrorMessage* message, uint32_t count);

// Reports the message list through a cached error message object.
void BSScript_CacheMessageAndCall_lambda_96ccd348_lambda_8e345439(void* owner, MessageArgs* args)
{
    CachedErrorMessage message;
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_vftable;
    message.owner = owner;
    Scratch scratch;
    BSFixedString_ctor_void(&scratch);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(args->items, &message, args->count);
    BSFixedString_dtor(&scratch);
}
}   // namespace ns_BSScript_CacheMessageAndCall_lambda_96ccd348_lambda_8e345439

// @f4 0x14270b780
namespace ns_BSScript_CacheMessageAndCall_lambda_c7936a9e_lambda_fc1d8fe8 {
// The dispatch-table pointer of the cached-error-message helper for the lambda in this unit.
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_vftable;

// The argument record: a size dword and the receiving object.
struct Args {
    unsigned int field00;    // +0x00
    void* field08;           // +0x08
};

// The cached-error-message wrapper: dispatch table plus the entry it reports on.
struct CachedErrorMessageImpl {
    void* vfptr;             // +0x00
    void* owner;             // +0x08
};

// The message-queue member constructed and destroyed by the helpers.
struct Local2 {
    void* field00;           // +0x00
    void* field08;           // +0x08
};

void BSFixedString_ctor_void(void* dst);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* receiver, CachedErrorMessageImpl* message, unsigned int size);
void BSFixedString_dtor(void* dst);

// Prepares the cached-error-message wrapper for this entry, hands it to the message
// dispatcher together with the argument record's payload, and tears the queue member down.
void BSScript_CacheMessageAndCall_lambda_c7936a9e_lambda_fc1d8fe8(void* self, Args* arg2) {
    CachedErrorMessageImpl cemi;
    cemi.vfptr = &BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_vftable;
    cemi.owner = self;
    Local2 local2;
    BSFixedString_ctor_void(&local2);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(arg2->field08, &cemi, arg2->field00);
    BSFixedString_dtor(&local2);
}
}   // namespace ns_BSScript_CacheMessageAndCall_lambda_c7936a9e_lambda_fc1d8fe8

// @f4 0x14270b800
namespace ns_Find_BSScriptErrorLogger {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSScriptErrorLogger(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSScriptErrorLogger

// @f4 0x14270b850
namespace ns_Find_BSScriptErrorLogger_2 {
struct BSTEventSinkBSScript_LogEvent;  // BSTEventSink<BSScript::LogEvent>

// BSTArray<BSTEventSink<BSScript::LogEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_LogEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSScript_LogEventPtrArray& array, BSTEventSinkBSScript_LogEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSScript_LogEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSScriptErrorLogger_2

// @f4 0x14270b8d0
namespace ns_BSTScatterTableBase_ForEachImpl_BSScript_ErrorLogger_TotalErrorFunctor {
// BSTScatterTableBase<..uint, ErrorLogger::PerThreadErrorCounts..>::ForEachImpl<BSScript::ErrorLogger::TotalErrorFunctor>
// src: PC_PDB_2019 0x14270b8d0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
	typedef typename Traits::EntryType Entry;

	static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
	{
		return apEntry < apEntryEnd && !apEntry->pNext;
	}

	struct ConstIterator
	{
		const Entry* pEntry;
		const Entry* pEntryEnd;

		ConstIterator() : pEntry(0), pEntryEnd(0) {}
		ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
		ConstIterator& operator++()
		{
			do
			{
				++pEntry;
			} while (pEntry < pEntryEnd && !pEntry->pNext);
			return *this;
		}
		const Entry& operator*() const { return *pEntry; }
		bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
	};

	ConstIterator begin() const
	{
		ConstIterator iter;
		if (kAllocator.pEntries)
		{
			iter.pEntryEnd = kAllocator.pEntries + uiCapacity;
			iter.pEntry = kAllocator.pEntries;
			while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
				++iter.pEntry;
		}
		return iter;
	}
	ConstIterator end() const
	{
		if (kAllocator.pEntries)
			return ConstIterator(kAllocator.pEntries + uiCapacity, kAllocator.pEntries + uiCapacity);
		return ConstIterator();
	}

protected:
	template <class Functor>
	void ForEachImpl(Functor& aFunctor) const;

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

namespace BSScript
{
	class ErrorLogger
	{
	public:
		struct PerThreadErrorCounts
		{
			unsigned int uiFatalCount;
			unsigned int uiErrorCount;
			unsigned int uiWarningCount;
		};

		class TotalErrorFunctor
		{
		public:
			template <class Entry>
			BSContainer::ForEachResult operator()(const Entry& arEntry)
			{
				uiTotal += arEntry.value.uiErrorCount;
				return BSContainer::kContinue;
			}

			unsigned int uiTotal;
		};
	};
}

typedef BSTScatterTableEntry<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage> ErrorEntry;
typedef BSTScatterTableTraits<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ErrorEntry>, 8> ErrorTraits;

// Iterator begin()/end() as in the matched ErrorLogger::GetGlobalErrorCount 0x14270a5e0. The game keeps the functor
// total in a register (load once, add, store each pass); the inlined functor body is written with the total in a local.
// No compiler hints used.
template <>
template <>
void BSTScatterTableBase<ErrorTraits>::ForEachImpl<BSScript::ErrorLogger::TotalErrorFunctor>(
	BSScript::ErrorLogger::TotalErrorFunctor& aFunctor) const
{
	ConstIterator iter = begin();
	ConstIterator iterEnd = end();
	if (iter != iterEnd)
	{
		unsigned int uiTotal = aFunctor.uiTotal;
		for (; iter != iterEnd; ++iter)
		{
			uiTotal += (*iter).value.uiErrorCount;
			aFunctor.uiTotal = uiTotal;
		}
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSScript_ErrorLogger_TotalErrorFunctor

// @f4 0x14270b940
namespace ns_BSTScatterTableBase_ForEachImpl_BSScript_ErrorLogger_TotalFatalFunctor {
namespace BSScript
{
namespace ErrorLogger
{
// src: PC_PDB_2019 0x14270b940
struct PerThreadErrorCounts
{
	unsigned int uiFatalCount;
	unsigned int uiErrorCount;
	unsigned int uiWarningCount;
};

// src: PC_PDB_2019 0x14270b940
struct TotalFatalFunctor
{
	unsigned int uiTotal;
};
} // namespace ErrorLogger
} // namespace BSScript

// src: PDB 1.10.155
struct BSTScatterTableEntry
{
	unsigned int key;
	BSScript::ErrorLogger::PerThreadErrorCounts value;
	BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableKernel
{
	char gap0;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	BSTScatterTableEntry* pTerminator;
};

// src: PDB 1.10.155
struct BSTScatterTableBase : BSTScatterTableKernel
{
	char gap18;
	BSTScatterTableEntry* pTable;
};

// Walks the occupied slots of a scatter table.  src: reasoned
struct ScatterIterator
{
	BSTScatterTableEntry* entry;
	BSTScatterTableEntry* stop;

	ScatterIterator() :
		entry(nullptr), stop(nullptr)
	{
	}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

// src: reasoned
static ScatterIterator tableBegin(BSTScatterTableEntry* entries, unsigned int uiSize)
{
	ScatterIterator it;
	if (entries != nullptr)
	{
		it.stop = entries + uiSize;
		it.entry = entries;
		it.seek();
	}
	return it;
}

// src: reasoned
static ScatterIterator tableEnd(BSTScatterTableEntry* entries, unsigned int uiSize)
{
	ScatterIterator it;
	if (entries != nullptr)
	{
		it.entry = entries + uiSize;
	}
	return it;
}

// Adds the fatal count of every occupied entry to the functor's running total.
void BSTScatterTableBase_ForEachImpl_BSScript_ErrorLogger_TotalFatalFunctor(const BSTScatterTableBase* table, BSScript::ErrorLogger::TotalFatalFunctor* functor)
{
	BSTScatterTableEntry* pTable = table->pTable;
	ScatterIterator current = tableBegin(pTable, table->uiSize);
	ScatterIterator last = tableEnd(pTable, table->uiSize);

	if (current.entry != last.entry)
	{
		unsigned int uiTotal = functor->uiTotal;
		do
		{
			uiTotal += current.entry->value.uiFatalCount;
			functor->uiTotal = uiTotal;
			do
			{
				++current.entry;
			} while (current.entry < current.stop && current.entry->pNext == nullptr);
		} while (current.entry != last.entry);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSScript_ErrorLogger_TotalFatalFunctor

// @f4 0x14270b9b0
namespace ns_BSTScatterTableBase_ForEachImpl_BSScript_ErrorLogger_TotalWarningFunctor {
// BSTScatterTableBase<..uint, ErrorLogger::PerThreadErrorCounts..>::ForEachImpl<BSScript::ErrorLogger::TotalWarningFunctor>
// src: PC_PDB_2019 0x14270b9b0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
	typedef typename Traits::EntryType Entry;

	static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
	{
		return apEntry < apEntryEnd && !apEntry->pNext;
	}

	struct ConstIterator
	{
		const Entry* pEntry;
		const Entry* pEntryEnd;

		ConstIterator() : pEntry(0), pEntryEnd(0) {}
		ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
		ConstIterator& operator++()
		{
			do
			{
				++pEntry;
			} while (pEntry < pEntryEnd && !pEntry->pNext);
			return *this;
		}
		const Entry& operator*() const { return *pEntry; }
		bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
	};

	ConstIterator begin() const
	{
		ConstIterator iter;
		if (kAllocator.pEntries)
		{
			iter.pEntryEnd = kAllocator.pEntries + uiCapacity;
			iter.pEntry = kAllocator.pEntries;
			while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
				++iter.pEntry;
		}
		return iter;
	}
	ConstIterator end() const
	{
		if (kAllocator.pEntries)
			return ConstIterator(kAllocator.pEntries + uiCapacity, kAllocator.pEntries + uiCapacity);
		return ConstIterator();
	}

protected:
	template <class Functor>
	void ForEachImpl(Functor& aFunctor) const;

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

namespace BSScript
{
	class ErrorLogger
	{
	public:
		struct PerThreadErrorCounts
		{
			unsigned int uiFatalCount;
			unsigned int uiErrorCount;
			unsigned int uiWarningCount;
		};

		class TotalWarningFunctor
		{
		public:
			template <class Entry>
			BSContainer::ForEachResult operator()(const Entry& arEntry)
			{
				uiTotal += arEntry.value.uiWarningCount;
				return BSContainer::kContinue;
			}

			unsigned int uiTotal;
		};
	};
}

typedef BSTScatterTableEntry<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage> ErrorEntry;
typedef BSTScatterTableTraits<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ErrorEntry>, 8> ErrorTraits;

// Iterator begin()/end() as in the matched ErrorLogger::GetGlobalErrorCount 0x14270a5e0. The game keeps the functor
// total in a register (load once, add, store each pass); the inlined functor body is written with the total in a local.
// No compiler hints used.
template <>
template <>
void BSTScatterTableBase<ErrorTraits>::ForEachImpl<BSScript::ErrorLogger::TotalWarningFunctor>(
	BSScript::ErrorLogger::TotalWarningFunctor& aFunctor) const
{
	ConstIterator iter = begin();
	ConstIterator iterEnd = end();
	if (iter != iterEnd)
	{
		unsigned int uiTotal = aFunctor.uiTotal;
		for (; iter != iterEnd; ++iter)
		{
			uiTotal += (*iter).value.uiWarningCount;
			aFunctor.uiTotal = uiTotal;
		}
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSScript_ErrorLogger_TotalWarningFunctor

// @f4 0x14270ba20
namespace ns_BSTScatterTableKernel_GetAt_BSScriptErrorLogger {
struct PerThreadErrorCounts
{
    uint32_t uiFatalCount;
    uint32_t uiErrorCount;
    uint32_t uiWarningCount;
};

struct Entry
{
    uint32_t key;                           // 0x00
    PerThreadErrorCounts value;   // 0x04
    Entry* next;                  // 0x10: null when the slot is empty
};

struct Table
{
    uint32_t pad00;
    uint32_t uiSize;                        // 0x04
    char pad08[0x8];
    Entry* pTerminator;           // 0x10
};

// Looks up the key in its hashed bucket chain and copies the value out.
bool BSTScatterTableKernel_GetAt_BSScriptErrorLogger(const Table* table, const Entry* entries, uint32_t hash, const uint32_t* key,
    PerThreadErrorCounts* outValue)
{
    const Entry* result = 0;
    if (entries)
    {
        const Entry* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool found = result != 0;
    if (found)
        *outValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptErrorLogger

// @f4 0x14270ba90
namespace ns_IsInArray_BSScriptErrorLogger {
// BSTArray<T>  // src: modding community
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    uint64_t* Data() const {
        return static_cast<uint64_t*>(data);
    }

    uint32_t Find(const uint64_t& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    bool IsInArray_BSScriptErrorLogger(const uint64_t& value) const;
};

bool BSTArray::IsInArray_BSScriptErrorLogger(const uint64_t& value) const {
    return Find(value) != kInvalidIndex;
}
}   // namespace ns_IsInArray_BSScriptErrorLogger

// @f4 0x14270baf0
namespace ns_IsInArray_BSScriptErrorLogger_2 {
struct BSTEventSinkBSScript_LogEvent;  // BSTEventSink<BSScript::LogEvent>

// BSTArray<BSTEventSink<BSScript::LogEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_LogEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSScript_LogEventPtrArray& array, BSTEventSinkBSScript_LogEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSScript_LogEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSScriptErrorLogger_2

// @f4 0x14270bb50
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSScript_ErrorLogger_PerThreadErrorCounts_bool {
// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    uint32_t unk00;
    uint32_t value;                 // 0x04
    uint64_t unk08;
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, uint32_t* value);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

// Runs the callback on every chained entry, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable_void_u_int_BSScript_ErrorLogger_PerThreadErrorCounts_bool(HashMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSScript_ErrorLogger_PerThreadErrorCounts_bool

// @f4 0x14270bc10
namespace ns_BSTScatterTableKernel_SetAt_BSScriptErrorLogger {
struct Value {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct Entry {
    uint32_t key;
    Value value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    Entry* sentinel;
};

Entry* BSTScatterTableKernel_GetNewEntry_BSScriptErrorLogger(Table* table, Entry* entries);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, int flags);

inline void Fill(Entry* entry, Entry* next, const uint32_t* key, const Value* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline Entry* Find(Table* table, Entry* start, const uint32_t* key)
{
    Entry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->sentinel);
    return 0;
}

// Inserts or updates an entry in a chained scatter table.
bool BSTScatterTableKernel_SetAt_BSScriptErrorLogger(Table* table, Entry* entries, uint32_t hash, const uint32_t* key, const Value* value)
{
    bool inserted = false;
    if (entries) {
        Entry* slot = &entries[size_t(hash) & (table->capacity - 1)];
        if (!slot->next) {
            Fill(slot, table->sentinel, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            Entry* found = Find(table, slot, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                Entry* fresh = BSTScatterTableKernel_GetNewEntry_BSScriptErrorLogger(table, entries);
                if (fresh) {
                    uint32_t occupantHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&occupantHash, slot->key, 0);
                    Entry* home = &entries[size_t(occupantHash) & (table->capacity - 1)];
                    if (slot == home) {
                        Fill(fresh, slot->next, key, value);
                        slot->next = fresh;
                    } else {
                        while (home->next != slot) {
                            home = home->next;
                        }
                        memcpy_s(fresh, sizeof(*fresh), slot, sizeof(*slot));
                        home->next = fresh;
                        Fill(slot, table->sentinel, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptErrorLogger

// @f4 0x14270bdb0
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptErrorLogger {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSScriptErrorLogger(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSScriptErrorLogger(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptErrorLogger(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSScriptErrorLogger(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BSScriptErrorLogger(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptErrorLogger

// @f4 0x14270be40
namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_ctor

// @f4 0x14270bea0
namespace ns_BSTEventSource_BSScript_LogEvent_ctor {
// BSTEventSource_BSScript_LogEvent_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_BSScript_LogEvent_ctor();

    Lock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_BSScript_LogEvent_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_BSScript_LogEvent_ctor

// @f4 0x14270c010
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_ctor {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
};

extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_vftable[];
void BSFixedString_ctor_void(void*);

Object* BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = auiArg1;
	apThis->pVtable = BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_vftable;
	BSFixedString_ctor_void(&apThis->k10);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_ctor

// @f4 0x14270c040
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_ctor {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
};

extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_vftable[];
void BSFixedString_ctor_void(void*);

Object* BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = auiArg1;
	apThis->pVtable = BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_vftable;
	BSFixedString_ctor_void(&apThis->k10);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_ctor

// @f4 0x14270c080
namespace ns_BSScript_LogEvent_ctor {
struct Name_BSFixedString_ctor_BSFixedString
{
    const char* data;
};

void BSFixedString_ctor_BSFixedString(Name_BSFixedString_ctor_BSFixedString* self, const char* s) throw();

struct Obj
{
    void* owner;            // 0x00
    uint32_t id;            // 0x08
    uint32_t pad0c;
    Name_BSFixedString_ctor_BSFixedString name;   // 0x10
};

Obj* BSScript_LogEvent_ctor(Obj* self, void* owner, uint32_t id, const char* name)
{
    self->owner = owner;
    self->id = id;
    BSFixedString_ctor_BSFixedString(&self->name, name);
    return self;
}
}   // namespace ns_BSScript_LogEvent_ctor

// @f4 0x14270c0e0
namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSScript_LogEvent;  // BSTEventSink<BSScript::LogEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSScript::LogEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_LogEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSScript_LogEventPtrArray::BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14270c150
namespace ns_BSTEventSource_BSScript_LogEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSScript_LogEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSScript_LogEvent_dtor

// @f4 0x14270c220
namespace ns_BSTScatterTableBase_dtor_BSScriptErrorLogger {
// One chained hash-table slot.  src: reasoned name
struct HashEntry
{
    void* key;                  // 00
    void* value;                // 08
    HashEntry* next;  // 10
};

// src: reasoned name
struct HashTable
{
    int unk00;
    uint32_t count;             // 04
    uint32_t limit;             // 08
    uint32_t unk0C;             // 0C
    void* end;                  // 10
    int unk18;
    HashEntry* buckets;   // 20
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_u_int_BSScript_ErrorLogger_PerThreadErrorCounts(HashEntry* entry, uint32_t* value);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_BSScriptErrorLogger(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_u_int_BSScript_ErrorLogger_PerThreadErrorCounts(entry, (uint32_t*)&entry->key + 1);
                entry->next = 0;
            }
            ++entry;
        }
        entry = table->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScriptErrorLogger

// @f4 0x14270c310
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_dtor {
void BSFixedString_dtor(char*);
extern char BSScript_ICachedErrorMessage_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x10));
    *reinterpret_cast<char**>(arg0) = BSScript_ICachedErrorMessage_vftable;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_dtor

// @f4 0x14270c340
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_dtor {
void BSFixedString_dtor(char*);
extern char BSScript_ICachedErrorMessage_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x10));
    *reinterpret_cast<char**>(arg0) = BSScript_ICachedErrorMessage_vftable;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_dtor

// @f4 0x14270c450
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptErrorLogger {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* pool, int* initFlag);
void MemoryManager_Deallocate(MemoryManager* pool, void* block, int flags);

struct PooledObject {
    void* unk00;
    void* unk08;
    void* data;
    ~PooledObject() { data = 0; }
    PooledObject* ScalarDelete(unsigned int flags);
};

// src: reasoned name (scalar deleting destructor returning the block to the heap)
PooledObject* PooledObject::ScalarDelete(unsigned int flags)
{
    this->~PooledObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptErrorLogger

// @f4 0x14270c4a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptErrorLogger {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_96ccd348 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_96ccd348* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
extern const void* const BSScript_ICachedErrorMessage_vftable[]; // BSScript::ICachedErrorMessage vtable

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_96ccd348* CachedErrorMessageImpl_96ccd348::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    vtable = BSScript_ICachedErrorMessage_vftable; // inlined ICachedErrorMessage destructor
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptErrorLogger

// @f4 0x14270c510
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptErrorLogger_2 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c7936a9e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c7936a9e* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
extern const void* const BSScript_ICachedErrorMessage_vftable[]; // BSScript::ICachedErrorMessage vtable

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c7936a9e* CachedErrorMessageImpl_c7936a9e::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    vtable = BSScript_ICachedErrorMessage_vftable; // inlined ICachedErrorMessage destructor
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptErrorLogger_2

// @f4 0x14270c580
namespace ns_BSScript_ErrorLogger_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
    uint8_t pad61[0x17];
    unsigned char m78; // +0x78
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSScript_ErrorLogger_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSTEventSource_BSScript_LogEvent_dtor(void*);
void* BSTScatterTableBase_dtor_BSScriptErrorLogger(void*, int);

void* BSScript_ErrorLogger_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSScript_ErrorLogger_vftable;
    BSTScatterTableBase_dtor_BSScriptErrorLogger(&apArg1->m78, apArg2);
    BSFixedString_dtor(&apArg1->m60);
    BSTEventSource_BSScript_LogEvent_dtor(&apArg1->m8);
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
}   // namespace ns_BSScript_ErrorLogger_scalar_deleting_dtor

// @f4 0x14270c600
namespace ns_BSScript_ICachedErrorMessage_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_ICachedErrorMessage_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_ICachedErrorMessage_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_ICachedErrorMessage_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_ICachedErrorMessage_scalar_deleting_dtor

// @f4 0x14270c650
namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_Add

// @f4 0x14270c6b0
namespace ns_BSTArray_AddUninitialized_BSScriptErrorLogger {
struct BSTEventSinkBSScript_LogEvent;  // BSTEventSink<BSScript::LogEvent>

// BSTArray<BSTEventSink<BSScript::LogEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_LogEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSScript_LogEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSScript_LogEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptErrorLogger

// @f4 0x14270c6f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptErrorLogger {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptErrorLogger(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptErrorLogger

// @f4 0x14270c780
namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSScript_LogEvent;  // BSTEventSink<BSScript::LogEvent>

// BSTArray<BSTEventSink<BSScript::LogEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_LogEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSScript_LogEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14270c810
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptErrorLogger {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptErrorLogger(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptErrorLogger

// @f4 0x14270c8b0
namespace ns_BSTScatterTableKernel_GetAt_BSScriptErrorLogger_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptErrorLogger_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptErrorLogger_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptErrorLogger_2

// @f4 0x14270c910
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSScript_ErrorLogger_PerThreadErrorCounts {
struct Value
{
    uint32_t a, b, c;
};

struct Entry
{
    uint32_t key;               // 0x00
    Value value;      // 0x04
    Entry* next;      // 0x10
};

struct Table
{
    char pad00[4];
    uint32_t capacity;          // 0x04
    char pad08[8];
    Entry* sentinel;  // 0x10
    char pad18[8];
    Entry* entries;   // 0x20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

static inline Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint32_t* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableBase_GetAtImpl_u_int_BSScript_ErrorLogger_PerThreadErrorCounts(Table* table, const uint32_t* key, Value* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    Entry* entry = Find(table, table->entries, hash, key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSScript_ErrorLogger_PerThreadErrorCounts

// @f4 0x14270c9b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_96ccd348_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_96ccd348_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_96ccd348_GetErrorMsg

// @f4 0x14270ca30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_GetErrorMsg {
struct InternedName
{
    const char* entry;
};

struct NameSource;

extern InternedName BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(InternedName* name, const char* text);
InternedName& BSFixedString_operator_assign_BSFixedString(InternedName* name, const InternedName& source);
void lambda_c7936a9e_operator_call(NameSource* source, InternedName& name);
int atexit_atonexit(void (*cleanup)());
void atexit_BSFixedString_QEmptyString_empty();

struct NamedObject
{
    const void* vtable;
    NameSource* source;
    InternedName name;

    InternedName& BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_GetErrorMsg(InternedName& output);
};

InternedName& NamedObject::BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_GetErrorMsg(InternedName& output)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (name.entry == BSFixedString_QEmptyString_empty.entry)
        lambda_c7936a9e_operator_call(source, name);

    return BSFixedString_operator_assign_BSFixedString(&output, name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7936a9e_GetErrorMsg

// @f4 0x14270cab0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptErrorLogger {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BSScriptErrorLogger(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BSScriptErrorLogger(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptErrorLogger

// @f4 0x14270cba0
namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x14270cbd0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSScript_ErrorLogger_PerThreadErrorCounts {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BSScript_ErrorLogger_PerThreadErrorCounts()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSScript_ErrorLogger_PerThreadErrorCounts

// @f4 0x14270cbe0
namespace ns_BSTEventSource_BSScript_LogEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSScript_LogEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSScript_LogEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSScript_LogEvent_Notify

// @f4 0x14270cf30
namespace ns_BSTScatterTableBase_Rehash_BSScriptErrorLogger {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSScriptErrorLogger
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_BSScriptErrorLogger* next;
};

struct Table_BSTScatterTableBase_Rehash_BSScriptErrorLogger
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSScriptErrorLogger* entries;
};

void BSTScatterTableKernel_SetAt_BSScriptErrorLogger_2(Table_BSTScatterTableBase_Rehash_BSScriptErrorLogger* table, Entry_BSTScatterTableBase_Rehash_BSScriptErrorLogger* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSScriptErrorLogger* source);

void BSTScatterTableBase_Rehash_BSScriptErrorLogger(Table_BSTScatterTableBase_Rehash_BSScriptErrorLogger* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSScriptErrorLogger* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSScriptErrorLogger* entries = (Entry_BSTScatterTableBase_Rehash_BSScriptErrorLogger*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSScriptErrorLogger), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSScriptErrorLogger* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptErrorLogger_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScriptErrorLogger

// @f4 0x14270d040
namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14270d0b0
namespace ns_BSTScatterTableKernel_SetAt_BSScriptErrorLogger_2 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptErrorLogger(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptErrorLogger_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptErrorLogger(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptErrorLogger_2

// @f4 0x14270d200
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSScript_ErrorLogger_PerThreadErrorCounts {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptErrorLogger(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSScriptErrorLogger(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BSScript_ErrorLogger_PerThreadErrorCounts(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSScriptErrorLogger(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BSScriptErrorLogger(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSScript_ErrorLogger_PerThreadErrorCounts

// @f4 0x142b47d20
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptErrorLogger {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptErrorLogger;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptErrorLogger();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptErrorLogger()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptErrorLogger, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptErrorLogger);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptErrorLogger

// @f4 0x142b47d50
namespace ns_init_BSScript_sEmptyStackTraceC_BSScriptErrorLogger {
struct FixedString
{
    const char* entry;
};

extern FixedString sEmptyStackTraceC_BSScriptErrorLogger;
void atexit_BSScript_sEmptyStackTraceC_BSScriptErrorLogger();
void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());

void init_BSScript_sEmptyStackTraceC_BSScriptErrorLogger()
{
    BSFixedString_ctor_char(&sEmptyStackTraceC_BSScriptErrorLogger, "<empty stack>");
    atexit_atonexit(atexit_BSScript_sEmptyStackTraceC_BSScriptErrorLogger);
}
}   // namespace ns_init_BSScript_sEmptyStackTraceC_BSScriptErrorLogger

// @f4 0x142b47d80
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptErrorLogger {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BSScriptErrorLogger[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptErrorLogger();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptErrorLogger()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptErrorLogger, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptErrorLogger);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptErrorLogger

// @f4 0x142b47db0
namespace ns_init_BSScript_sErrorSeverityC {
class BSFixedString;

extern BSFixedString sErrorSeverityC_BSScriptErrorLogger;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSScript_sErrorSeverityC();

// src: The initializer's string literal supplies the name.
void InitializeErrorFixedString()
{
    BSFixedString_ctor_char(&sErrorSeverityC_BSScriptErrorLogger, "error");
    atexit_atonexit(atexit_BSScript_sErrorSeverityC);
}
}   // namespace ns_init_BSScript_sErrorSeverityC

// @f4 0x142b47de0
namespace ns_init_BSScript_sFatalSeverityC {
class BSFixedString;

extern BSFixedString sFatalSeverityC_BSScriptErrorLogger;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSScript_sFatalSeverityC();

// src: The initializer's string literal supplies the name.
void InitializeFatalFixedString()
{
    BSFixedString_ctor_char(&sFatalSeverityC_BSScriptErrorLogger, "fatal");
    atexit_atonexit(atexit_BSScript_sFatalSeverityC);
}
}   // namespace ns_init_BSScript_sFatalSeverityC

// @f4 0x142b47e10
namespace ns_init_BSScript_sInfoSeverityC {
class BSFixedString;

extern BSFixedString sInfoSeverityC_BSScriptErrorLogger;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSScript_sInfoSeverityC();

// src: The initializer's string literal supplies the name.
void InitializeInfoFixedString()
{
    BSFixedString_ctor_char(&sInfoSeverityC_BSScriptErrorLogger, "info");
    atexit_atonexit(atexit_BSScript_sInfoSeverityC);
}
}   // namespace ns_init_BSScript_sInfoSeverityC

// @f4 0x142b47e40
namespace ns_init_BSScript_sInvalidSeverityC {
class BSFixedString;

extern BSFixedString sInvalidSeverityC_BSScriptErrorLogger;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sInvalidSeverityC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sInvalidSeverityC()
{
    BSFixedString_ctor_char(&sInvalidSeverityC_BSScriptErrorLogger, "invalid severity");
    atexit_atonexit(atexit_BSScript_sInvalidSeverityC);
}
}   // namespace ns_init_BSScript_sInvalidSeverityC

// @f4 0x142b47e70
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptErrorLogger {
extern const char string_39[];    // "self"
extern unsigned char sSelfVarNameC_BSScriptErrorLogger[]; // sSelfVarNameC

void BSFixedString_ctor_char(unsigned char* self, const char* text);   // BSFixedString::BSFixedString // src: PDB 1.10.155
__int64 atexit_atonexit(void (*func)());                        // atexit // src: PDB 1.10.155
void atexit_BSScript_Constants_sSelfVarNameC_BSScriptErrorLogger();                                         // dynamic atexit destructor for sSelfVarNameC // src: PDB 1.10.155

void init_BSScript_Constants_sSelfVarNameC_BSScriptErrorLogger()   // BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''  // src: PDB 1.10.155
{
    BSFixedString_ctor_char(sSelfVarNameC_BSScriptErrorLogger, string_39);
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptErrorLogger);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptErrorLogger

// @f4 0x142b47ea0
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptErrorLogger {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptErrorLogger;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptErrorLogger();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptErrorLogger()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptErrorLogger, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptErrorLogger);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptErrorLogger

// @f4 0x142b47ed0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptErrorLogger {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptErrorLogger[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptErrorLogger();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptErrorLogger()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptErrorLogger, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptErrorLogger);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptErrorLogger

// @f4 0x142b47f00
namespace ns_init_BSScript_sWarningSeverityC {
class BSFixedString;

extern BSFixedString sWarningSeverityC_BSScriptErrorLogger;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSScript_sWarningSeverityC();

// src: The initializer's string literal supplies the name.
void InitializeWarningFixedString()
{
    BSFixedString_ctor_char(&sWarningSeverityC_BSScriptErrorLogger, "warning");
    atexit_atonexit(atexit_BSScript_sWarningSeverityC);
}
}   // namespace ns_init_BSScript_sWarningSeverityC

// @f4 0x142c07560
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptErrorLogger {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptErrorLogger() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptErrorLogger

// @f4 0x142c07570
namespace ns_atexit_BSScript_sEmptyStackTraceC_BSScriptErrorLogger {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStackTraceC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sEmptyStackTraceC_BSScriptErrorLogger() { BSFixedString_dtor(&sEmptyStackTraceC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_sEmptyStackTraceC_BSScriptErrorLogger

// @f4 0x142c07580
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptErrorLogger {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptErrorLogger() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptErrorLogger

// @f4 0x142c07590
namespace ns_atexit_BSScript_sErrorSeverityC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sErrorSeverityC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sErrorSeverityC() { BSFixedString_dtor(&sErrorSeverityC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_sErrorSeverityC

// @f4 0x142c075a0
namespace ns_atexit_BSScript_sFatalSeverityC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sFatalSeverityC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sFatalSeverityC() { BSFixedString_dtor(&sFatalSeverityC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_sFatalSeverityC

// @f4 0x142c075b0
namespace ns_atexit_BSScript_sInfoSeverityC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sInfoSeverityC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sInfoSeverityC() { BSFixedString_dtor(&sInfoSeverityC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_sInfoSeverityC

// @f4 0x142c075c0
namespace ns_atexit_BSScript_sInvalidSeverityC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sInvalidSeverityC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sInvalidSeverityC() { BSFixedString_dtor(&sInvalidSeverityC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_sInvalidSeverityC

// @f4 0x142c075d0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptErrorLogger {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptErrorLogger() { BSFixedString_dtor(&sSelfVarNameC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptErrorLogger

// @f4 0x142c075e0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptErrorLogger {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptErrorLogger() { BSFixedString_dtor(&sStateVarNameC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptErrorLogger

// @f4 0x142c075f0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptErrorLogger {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptErrorLogger() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptErrorLogger

// @f4 0x142c07600
namespace ns_atexit_BSScript_sWarningSeverityC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sWarningSeverityC_BSScriptErrorLogger;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sWarningSeverityC() { BSFixedString_dtor(&sWarningSeverityC_BSScriptErrorLogger); }
}   // namespace ns_atexit_BSScript_sWarningSeverityC
