// Functions of game/script/BGSGameVM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <type_traits>
#include <typeinfo>
#include <stdint.h>
#include <stdlib.h>
#include "Setting.h"
#include <functional>
#include <utility>

// @f4 0x141371e70
namespace ns_GameVM_SaveStackCallback {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* entry;
};

struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode { kBegin, kCurrent, kEnd };

    class StreamBuffer
    {
    public:
        void Write(const unsigned char& value)
        {
            *current++ = value;
        }

    private:
        size_t capacity;
        void* buffer;
        unsigned char* current;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data);

    template <class T> bool WriteValue(T value)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            const BSStorageDefs::ErrorCode result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                upStreamBuffer->Write(value);
            }
            return result == BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value)) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace BSScript
{
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void Slot01();
        virtual void Slot02();
        virtual void Slot03();
        virtual void Slot04();
        virtual void Slot05();
        virtual bool CanSave() const;
        bool BaseCallbackAdapter_Save(BSStorage& aStorage) const;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    namespace Internal
    {
        template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T text) : message(text) {}
            virtual const BSFixedString& GetMessage() const;

        private:
            T message;
            BSFixedString cachedMessage;
        };
    }

    class ErrorLogger
    {
    public:
        enum Severity { kInfo, kWarning, kError };
    };

    class IVirtualMachine
    {
    public:
        void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const
        {
            vtable->PostCachedErrorToLogger(this, message, severity);
        }

    private:
        struct VTable
        {
            const void* precedingMethods[0x1e8 / sizeof(void*)];
            void (*PostCachedErrorToLogger)(const IVirtualMachine*, const ICachedErrorMessage&, ErrorLogger::Severity);
        };

        const VTable* vtable;
    };
}

class GameVM
{
public:
    virtual ~GameVM();
    virtual bool SaveStackCallback(BSStorage& aStorage, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aCallback) const;

private:
    char precedingSaveInterfaceData[0xa0];
    BSScript::IVirtualMachine* virtualMachine;
};

// src: PC_PDB_2019 0x141371e70
bool GameVM::SaveStackCallback(BSStorage& aStorage, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aCallback) const
{
    const bool hasCallback = aCallback;
    if (hasCallback && aCallback->CanSave()) {
        return aCallback->BaseCallbackAdapter_Save(aStorage);
    }
    if (hasCallback) {
        const BSScript::IVirtualMachine* vm = virtualMachine;
        const BSScript::Internal::CachedErrorMessageImpl<const char*> message(
            "Attempting to save callback that cannot be saved");
        vm->PostCachedErrorToLogger(message, BSScript::ErrorLogger::kError);
    }
    return aStorage.WriteValue(static_cast<unsigned char>(0));
}
}   // namespace ns_GameVM_SaveStackCallback

// @f4 0x141371fd0
namespace ns_GameVM_UpdateTime {
class Calendar {
public:
    float GetDaysPassedExact() const;
};

struct GameState {
    uint8_t unk000[0x1d0];
    bool menuMode;      // +0x1d0
};

extern float appTimer_fDelta;
extern GameState* appMain_2;
extern Calendar* BSTSingletonSDMBase_pinstanceS_34;

class GameVM {
public:
    void UpdateTime();

    uint8_t unk000[0x5f8];
    BSSpinLock pauseLock;      // +0x5f8
    bool paused;               // +0x600
    uint8_t unk601[3];
    BSSpinLock timeLock;       // +0x604
    uint32_t gameTime;         // +0x60c
    uint32_t realTime;         // +0x610
    uint32_t calendarTime;     // +0x614
};

// src: PC_PDB_2019 0x141371fd0
// Adds the frame time (in milliseconds) to the script clocks unless paused, and stores the calendar time.
void GameVM::UpdateTime()
{
    bool isPaused;
    {
        BSAutoLock<BSSpinLock> guard(pauseLock);
        isPaused = paused;
    }
    BSAutoLock<BSSpinLock> guard(timeLock);
    if (!isPaused) {
        const float seconds = appTimer_fDelta > 0.0f ? appTimer_fDelta : 0.0f;
        const uint32_t milliseconds = static_cast<uint32_t>(seconds * 1000.0f);
        realTime += milliseconds;
        if (!appMain_2->menuMode) {
            gameTime += milliseconds;
        }
    }
    calendarTime = static_cast<uint32_t>(BSTSingletonSDMBase_pinstanceS_34->GetDaysPassedExact() * 1000.0f);
}
}   // namespace ns_GameVM_UpdateTime

// @f4 0x1413726e0
namespace ns_GameVM_OpenUserLog {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS_2) {
    etMemContextS_2 = id;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const char *);
  const char *QString() const;
};
namespace BSScript {
class ErrorLogger {
public:
  ErrorLogger(const char *);
  virtual ~ErrorLogger();
  char loggerState[152];
};
} // namespace BSScript
class BSLog;
namespace GameScript {
class Logger : public BSScript::ErrorLogger {
public:
  BSFixedString sLogFolder;
  BSLog *pLog;
  virtual ~Logger();
  Logger(const char *name)
      : ErrorLogger(name), sLogFolder("Logs/Script/User"), pLog(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                         0, false);
  }
};
} // namespace GameScript
extern bool ValidateUserLogName(const BSFixedString &);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt_BGSGameVM(void *, void *, unsigned, const BSFixedString &,
                          BSScript::ErrorLogger *const &, void *);
extern void BSTScatterTableBase_Rehash_BGSGameVM(void *);
struct LoggerMap {
  struct Entry {
    BSFixedString key;
    BSScript::ErrorLogger *value;
    Entry *next;
  };
  unsigned tableFlags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<size_t>(key.entry), 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.entry == key.entry) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }

  __forceinline bool get(const BSFixedString &key,
                         BSScript::ErrorLogger *&out) const {
    Entry *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
  __forceinline void set(const BSFixedString &name,
                         BSScript::ErrorLogger *const &value) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<size_t>(name.entry), 0);
    unsigned hashValue = hash;
    struct NoOpPreviousValueFunctor {
    } previous;
    while (!BSTScatterTableKernel_SetAt_BGSGameVM(this, entries, hashValue, name, value, &previous))
      BSTScatterTableBase_Rehash_BGSGameVM(this);
  }
};
class GameVM {
public:
  char stateAndQueues[0x8750];
  BSSpinLock kUserLogLock;
  void *logMapPolicy;
  LoggerMap kUserLogs;
  bool OpenUserLog(const BSFixedString &asLogName);
};
// src: PC_PDB_2019 0x1413726e0
bool GameVM::OpenUserLog(const BSFixedString &asLogName) {
  bool valid = ValidateUserLogName(asLogName);
  BSAutoLock<BSSpinLock> lock(kUserLogLock);
  BSScript::ErrorLogger *logger = 0;
  bool result = (valid && (!kUserLogs.get(asLogName, logger) || !logger));
  if (result) {
    MemoryContext context(18);
    BSScript::ErrorLogger *pnewLogger =
        new GameScript::Logger(asLogName.QString());
    kUserLogs.set(asLogName, pnewLogger);
  }
  return result;
}
}   // namespace ns_GameVM_OpenUserLog

// @f4 0x141372940
namespace ns_GameVM_CloseUserLog {
// GameVM::CloseUserLog (0x141372940): closes a script user log and forgets it.

extern __declspec(thread) unsigned int etMemContextS_2;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        virtual ~ErrorLogger();
    };
}

class GameVM
{
public:
    void CloseUserLog(const BSFixedString& asLogName);

    char cPad0000[0x8750];
    BSSpinLock kUserLogLock;                                        // 8750
    BSTHashMap<BSFixedString, BSScript::ErrorLogger*> kUserLogs;    // 8758 (table at 8760)
};

// src: PC_PDB_2019 0x141372940
void GameVM::CloseUserLog(const BSFixedString& asLogName)
{
    BSAutoLock<BSSpinLock> kLock(kUserLogLock);
    const BSFixedString* const& rpName = &asLogName;
    BSScript::ErrorLogger* pLog;
    if (kUserLogs.GetValue(*rpName, pLog))
    {
        MemoryContextScope kContext(0x12);
        delete pLog;
        kUserLogs.Remove(*rpName);
    }
}
}   // namespace ns_GameVM_CloseUserLog

// @f4 0x141372be0
namespace ns_GameVM_UnregisterForAllEvents_u_int64 {
// src: PC_PDB_2019, script object reference-counting methods.
namespace BSScript {
class Object {
public:
    ~Object() throw(); // Q14: Script object lifetime operations are nonthrowing.
    void IncRef() throw(); // Q14: Intrusive reference increment.
    unsigned int DecRef() throw(); // Q14: Intrusive reference decrement.

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}

    void Attach(const BSTSmartPointer& other)
    {
        pointer = other.pointer;
        if (pointer)
            pointer->IncRef();
    }

    void Release()
    {
        T* object = pointer;
        if (object && object->DecRef() == 0)
            delete object;
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019, scrap allocator used by the arena.
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase() throw(); // Q14: The constructor acquires the thread scrap allocator.
    ~BSTObjectArenaScrapAllocBase() throw(); // Q14: Scrap allocator teardown.

protected:
    ScrapHeap* scrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int size) const;
    void Deallocate(void* memory) const throw(); // Q14: Scrap page release.
};

// src: PC_PDB_2019, arena of fixed-capacity linked pages.
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena {
    union Storage {
        typename std::aligned_storage<sizeof(T), __alignof(T)>::type raw;
        T* Item() { return reinterpret_cast<T*>(&raw); }
    };

    struct Page {
        Storage slots[PageSize];
        Page* next;
    };

public:
    class Iterator {
    public:
        Iterator(Storage* item, Page* page)
        {
            currentPage = page;
            current = item;
        }
        explicit Iterator(Storage* end) : current(end), currentPage(nullptr) {}
        Iterator(const Iterator& other) : current(other.current), currentPage(other.currentPage) {}
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return current != other.current; }
        const T& operator*() const { return *current->Item(); }

        void operator++()
        {
            ++current;
            if (current >= currentPage->slots + PageSize) {
                currentPage = currentPage->next;
                if (currentPage)
                    current = currentPage->slots;
            }
        }

    private:
        Storage* current;
        Page* currentPage;
    };

    void AcquireAllocator()
    {
        new (&allocatorStorage) Allocator;
    }

    void Initialize()
    {
        freePages = nullptr;
        nextSlot = nullptr;
        firstPage = nullptr;
        lastPage = nullptr;
        tailLink = &firstPage;
        firstSlot = nullptr;
        size = 0;
    }

    __forceinline void Release()
    {
        while (size)
            ClearFront();
        while (firstPage)
            RemoveHeadPage();
        Reset();
        while (freePages) {
            Page* next = freePages->next;
            GetAllocator().Deallocate(freePages);
            freePages = next;
        }
        GetAllocator().BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase();
    }

    const Iterator begin() const
    {
        return firstSlot == nextSlot
            ? end()
            : Iterator(firstPage ? firstSlot : nullptr, firstPage);
    }

    const Iterator end() const
    {
        Storage* endSlot = nextSlot;
        if (lastPage && endSlot >= lastPage->slots + PageSize && lastPage->next)
            endSlot = lastPage->next->slots;
        return Iterator(endSlot);
    }

private:
    Allocator& GetAllocator() { return *reinterpret_cast<Allocator*>(&allocatorStorage); }

    void ClearFront()
    {
        firstSlot->Item()->Release();
        ++firstSlot;
        if (firstSlot >= firstPage->slots + PageSize)
            RemoveHeadPage();
        --size;
    }

    void RemoveHeadPage()
    {
        Page* page = firstPage;
        Page* next = page->next;
        if (page == lastPage) {
            nextSlot = nullptr;
            firstSlot = nullptr;
            tailLink = &firstPage;
            lastPage = nullptr;
        } else {
            firstSlot = next->slots;
        }
        GetAllocator().Deallocate(page);
        firstPage = next;
    }

    void Reset()
    {
        lastPage = nullptr;
        nextSlot = nullptr;
        tailLink = &firstPage;
        firstSlot = nullptr;
    }

    typename std::aligned_storage<sizeof(Allocator), __alignof(Allocator)>::type allocatorStorage;
    Page* firstPage;
    Page** tailLink;
    Page* lastPage;
    Page* freePages;
    Storage* nextSlot;
    Storage* firstSlot;
    unsigned int size;
};

namespace BSContainer {
enum ForEachResult { kContinue, kStop };
}

typedef BSTObjectArena<BSTSmartPointer<BSScript::Object>, BSTObjectArenaScrapAlloc, 32>
    UnregisterObjectArena;

template <class Signature> class BSTThreadScrapFunction;

// src: PC_PDB_2019, in-place storage for the bound-object visitor.
template <>
class __declspec(align(16)) BSTThreadScrapFunction<BSContainer::ForEachResult(BSScript::Object*)> {
public:
    struct Callable;
    struct Operations {
        Callable* (*copy)(const Callable*, void*);
        Callable* (*move)(Callable*, void*);
        BSContainer::ForEachResult (*invoke)(Callable*, BSScript::Object*&);
        const std::type_info& (*targetType)(const Callable*);
        void (*destroy)(Callable*, bool);
    };

    struct Callable {
        const Operations* operations;
        UnregisterObjectArena* objects;
        struct VisitorScrapAllocator {} allocator;
    };

    explicit BSTThreadScrapFunction(UnregisterObjectArena& objects);

    void Reset() throw()
    {
        if (target)
            target->operations->destroy(target, target != &storage);
    }

private:
    Callable storage;
    Callable* target;
};

typedef BSTThreadScrapFunction<BSContainer::ForEachResult(BSScript::Object*)> BoundObjectVisitor;
extern const BoundObjectVisitor::Operations std_Func_impl_vftable_122;

inline BoundObjectVisitor::BSTThreadScrapFunction(UnregisterObjectArena& objects)
{
    storage.operations = &std_Func_impl_vftable_122;
    storage.objects = &objects;
    target = &storage;
}

namespace BSScript {
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLinkedCallback() = 0;
    virtual void TraceStack() = 0;
    virtual void Update(float) = 0;
    virtual void UpdateTasklets(float) = 0;
    virtual void TasksToJobs() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void GetScriptObjectTypeByID() = 0;
    virtual void GetScriptObjectTypeByName() = 0;
    virtual void GetScriptObjectTypeNoLoadByID() = 0;
    virtual void GetScriptObjectTypeNoLoadByName() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void CreateObject() = 0;
    virtual void CreateObjectWithProperties() = 0;
    virtual void InitObjectProperties() = 0;
    virtual void CreateStruct() = 0;
    virtual void CreateArray() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void SetCallableFromTasklets() = 0;
    virtual void SetPropertyCallableFromTasklets() = 0;
    virtual void FindBoundObject() = 0;
    virtual void GetBoundHandle() = 0;
    virtual void ForEachBoundObject(
        uint64_t handle, const BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)>& callback) throw() = 0; // Q14: Bound object enumeration.
};

class IClientVM { public: virtual ~IClientVM(); };
class IStackCallbackSaveInterface { public: virtual ~IStackCallbackSaveInterface(); };
struct StatsEvent;
}

namespace GameScript { struct StatsEvent; }
struct InputEnableLayerDestroyedEvent;
struct PositionPlayerEvent;
struct TESFormDeleteEvent;
struct TESFormIDRemapEvent;
struct TESInitScriptEvent;
struct TESResolveNPCTemplatesEvent;
struct TESUniqueIDChangeEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingUnregistrations;
    bool notifying;
};

class BSTSingletonSDMOpStaticBuffer;
template <class T, class Storage>
class BSTSingletonSDM {
    bool singletonInitialized;
};

// src: PC_PDB_2019 0x141372be0, GameVM bases and VM implementation member.
class GameVM :
    public BSScript::IClientVM,
    public BSScript::IStackCallbackSaveInterface,
    public BSTEventSink<BSScript::StatsEvent>,
    public BSTEventSink<InputEnableLayerDestroyedEvent>,
    public BSTEventSink<PositionPlayerEvent>,
    public BSTEventSink<TESFormDeleteEvent>,
    public BSTEventSink<TESFormIDRemapEvent>,
    public BSTEventSink<TESInitScriptEvent>,
    public BSTEventSink<TESResolveNPCTemplatesEvent>,
    public BSTEventSink<TESUniqueIDChangeEvent>,
    public BSTSingletonSDM<GameVM, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<GameScript::StatsEvent> {
public:
    void UnregisterForAllEvents(uint64_t ahObject);
    void UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object>& object) throw(); // Q14: Event registration teardown.

private:
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
};

// src: PC_PDB_2019 0x141372be0
void GameVM::UnregisterForAllEvents(uint64_t ahObject)
{
    UnregisterObjectArena unregisterobjects;
    unregisterobjects.AcquireAllocator();
    BSScript::IVirtualMachine* vm = pImpl.operator->();
    unregisterobjects.Initialize();
    {
        BoundObjectVisitor visitor(unregisterobjects);
        vm->ForEachBoundObject(ahObject, visitor);
        visitor.Reset();
    }

    for (const auto& attachedObject : unregisterobjects) {
        BSTSmartPointer<BSScript::Object> spobj;
        spobj.Attach(attachedObject);
        UnregisterForAllEvents(spobj);
        spobj.Release();
    }

    unregisterobjects.Release();
}
}   // namespace ns_GameVM_UnregisterForAllEvents_u_int64

// @f4 0x141374840
namespace ns_GameVM_ReloadScripts {
// src: PC_PDB_2019 0x141374840

extern __declspec(thread) uint32_t etMemContextS_2;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

void BSFixedString_ctor_void(BSFixedString* apString);
void BSFixedString_dtor(BSFixedString* apString);
const char* BSFixedString_QString(const BSFixedString* apString);

int BSsprintf_char_u_int64_char(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char string_1097[];
extern const char string_1098[];
extern const char string_1099[];
extern const char string_1100[];
extern const char string_1101[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];

struct ICachedErrorMessage {
    const void* const* pVTable;
};
void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage);
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage);

struct CachedStringErrorMessage : ICachedErrorMessage {
    explicit CachedStringErrorMessage(const char* apText)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        pText = apText;
        BSFixedString_ctor_void(&sCached);
    }
    ~CachedStringErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    const char* pText;
    BSFixedString sCached;
};

struct CachedBufferErrorMessage : ICachedErrorMessage {
    explicit CachedBufferErrorMessage(char* apText)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
        pText = apText;
        BSFixedString_ctor_void(&sCached);
    }
    ~CachedBufferErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    char* pText;
    BSFixedString sCached;
};

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2 };
};
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(ErrorLogger* apLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);

class BSStorage {
public:
    enum SeekMode { kSeekSet = 0 };
    BSStorage() : uiRefCount(0), pStreamBuffer(0) {}
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t auiOffset, SeekMode aeMode) const;

    uint32_t uiRefCount;
    void* pStreamBuffer;
};
uint64_t BSCounterStorage_GetSize(const BSStorage* apStorage);
void BSStorage_dtor(BSStorage* apStorage);

extern const void* const BSCounterStorage_vftable[];

struct BSCounterStorage {
    BSCounterStorage()
    {
        pVTable = BSCounterStorage_vftable;
        uiRefCount = 0;
        pStreamBuffer = 0;
        bFlag = false;
        uiCount = 0;
        uiPosition = 0;
    }
    ~BSCounterStorage() { BSStorage_dtor(reinterpret_cast<BSStorage*>(this)); }
    BSStorage& AsStorage() { return *reinterpret_cast<BSStorage*>(this); }

    const void* const* pVTable;
    uint32_t uiRefCount;
    void* pStreamBuffer;
    bool bFlag;
    uint64_t uiCount;
    uint64_t uiPosition;
};

class BSMemStorageHeapAllocator {
};

template <class Allocator>
class BSMemStorageAllocated : public BSStorage {
public:
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    explicit BSMemStorageAllocated(uint64_t auiSize);
    char pad20[0x38 - 0x18];
};

struct BSTObjectArenaScrapAllocBase {
    void* pAllocator;
};
void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase* apThis);

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAlloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void* apArena);

template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        char aData[N * sizeof(T)];
        Page* pNext;
    };

    class iterator {
    public:
        iterator(T* apCurr, Page* apPage) : pCurr(apCurr), pPage(apPage) {}
        T& operator*() const { return *pCurr; }
        bool operator!=(const iterator& aRhs) const { return pCurr != aRhs.pCurr; }
        iterator& operator++()
        {
            ++pCurr;
            if ((char*)pCurr >= pPage->aData + sizeof(pPage->aData)) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurr = (T*)pPage->aData;
            }
            return *this;
        }

        T* pCurr;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() { BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(this); }

    char* GetAddPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->aData + sizeof(pCurr->aData) && pCurr->pNext)
            pPos = pCurr->pNext->aData;
        return pPos;
    }
    iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? (T*)pCurrHeadPos : 0, pHead);
    }
    iterator end() const { return iterator((T*)GetAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

struct BSTScatterTableDefaultHashPolicy;
template <class T, class Policy>
class BSTSet;

class IVirtualMachine {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual bool ReloadType(const char* apTypeName);
    virtual void V17();
    virtual void GetScriptsToReload(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arFullReloadList);
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60();
    virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);
};

class IVMSaveLoadInterface {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void CleanupSave();
    virtual void CleanupLoad();
};

class GameVM;
void GameVM_FreezeAndWait(GameVM* apThis);
bool GameVM_IsCompletelyFrozen(const GameVM* apThis);
void GameVM_EndSaveLoad(GameVM* apThis);
void GameVM_UnregisterForAllGameEvents(GameVM* apThis);
void GameVM_DropAllRunningData(GameVM* apThis);
bool GameVM_SaveGameImpl(GameVM* apThis, BSStorage& arStorage, bool abCounting);
bool GameVM_LoadGameImpl(GameVM* apThis, const BSStorage& aStorage, bool& arbFatalLoad);
void GameScript_ObjectBindPolicy_StartSaveLoad(void* apPolicy);
void GameScript_ObjectBindPolicy_ResetAllScripts(void* apPolicy);

class GameVM {
public:
    char pad000[0xb0];
    IVirtualMachine* pImpl;
    IVMSaveLoadInterface* pSaveLoadInterface;
    char pad0c0[0x130 - 0xc0];
    ErrorLogger kLogger;
    char pad131[0x288 - 0x131];
    char kObjectBindPolicy[0xd8];
    char pad360[0x619 - 0x360];
    bool bSaveLoad;

    void ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, bool abKeepData, uint32_t* apuiScriptsSucceeded, uint32_t* apuiScriptsFailed);
};

void GameVM::ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, bool abKeepData, uint32_t* apuiScriptsSucceeded, uint32_t* apuiScriptsFailed)
{
    MemoryContextScope scope(0x12);
    bool bsuccess = false;
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&kLogger, CachedStringErrorMessage(string_1097), ErrorLogger::kInfo);
    uint32_t uiSucceeded = 0;
    uint32_t uiFailed = 0;
    BSStorage* pStorage = 0;
    if (abKeepData) {
        GameVM_FreezeAndWait(this);
        GameScript_ObjectBindPolicy_StartSaveLoad(kObjectBindPolicy);
        bSaveLoad = true;
        GameVM_UnregisterForAllGameEvents(this);
        if (GameVM_IsCompletelyFrozen(this) && pSaveLoadInterface) {
            BSCounterStorage kcounterStorage;
            bsuccess = GameVM_SaveGameImpl(this, kcounterStorage.AsStorage(), true);
            pStorage = new BSMemStorageAllocated<BSMemStorageHeapAllocator>(BSCounterStorage_GetSize(&kcounterStorage.AsStorage()));
            bsuccess = bsuccess && GameVM_SaveGameImpl(this, *pStorage, false);
            pSaveLoadInterface->CleanupSave();
        }
    } else {
        bsuccess = true;
    }
    if (bsuccess) {
        GameVM_DropAllRunningData(this);
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> kfullReloadList;
        pImpl->GetScriptsToReload(akScriptFiles, kfullReloadList);
        char sbuffer[1024];
        for (BSFixedString& rname : kfullReloadList) {
            IVirtualMachine* pTypeVM = pImpl;
            const char* pName = BSFixedString_QString(&rname);
            if (pTypeVM->ReloadType(pName)) {
                BSsprintf_char_u_int64_char(sbuffer, sizeof(sbuffer), string_1098, BSFixedString_QString(&rname));
                IVirtualMachine* pVM = pImpl;
                pVM->PostError(CachedBufferErrorMessage(sbuffer), ErrorLogger::kInfo);
                ++uiSucceeded;
            } else {
                BSsprintf_char_u_int64_char(sbuffer, sizeof(sbuffer), string_1099, BSFixedString_QString(&rname));
                IVirtualMachine* pVM = pImpl;
                pVM->PostError(CachedBufferErrorMessage(sbuffer), ErrorLogger::kError);
                ++uiFailed;
            }
        }
        GameScript_ObjectBindPolicy_ResetAllScripts(kObjectBindPolicy);
        if (abKeepData && pStorage) {
            pStorage->Seek(0, BSStorage::kSeekSet);
            bool bfatalLoad;
            bsuccess = GameVM_LoadGameImpl(this, *pStorage, bfatalLoad);
            pSaveLoadInterface->CleanupLoad();
        }
    }
    if (abKeepData)
        GameVM_EndSaveLoad(this);
    delete pStorage;
    if (!bsuccess)
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&kLogger, CachedStringErrorMessage(string_1100), ErrorLogger::kError);
    else
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&kLogger, CachedStringErrorMessage(string_1101), ErrorLogger::kInfo);

    if (apuiScriptsSucceeded)
        *apuiScriptsSucceeded = uiSucceeded;
    if (apuiScriptsFailed)
        *apuiScriptsFailed = uiFailed;
}
}   // namespace ns_GameVM_ReloadScripts

// @f4 0x141375ad0
#pragma push_macro("BS_NOVTABLE")
namespace ns_GameVM_SetPropertyValueLatent {
#define BS_NOVTABLE __declspec(novtable)

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* QString() const;

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }

    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }

    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

namespace BSScript
{
    class Object;
    class Variable;

    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;
        uint64_t uiValue;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual bool SetPropertyValue(const BSTSmartPointer<Object>& arspObject, const char* apPropName, const Variable& arValue, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
    };
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_vftable[];

struct SetPropertyErrorLambda
{
    SetPropertyErrorLambda(const BSTSmartPointer<BSScript::Object>& arspObject, const BSFixedString& arPropName)
        : rspObject(arspObject), rPropName(arPropName)
    {
    }

    const BSTSmartPointer<BSScript::Object>& rspObject;
    const BSFixedString& rPropName;
};

namespace BSScript
{
    namespace Internal
    {
        class BS_NOVTABLE CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *reinterpret_cast<const void* const**>(this) = apVftable; }
        };

        class BS_NOVTABLE SetPropertyErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit SetPropertyErrorMessage(const SetPropertyErrorLambda& arFunctor)
                : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_vftable), rFunctor(arFunctor)
            {
            }

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const SetPropertyErrorLambda& rFunctor;
            BSFixedString sMessage;
        };
    }
}

struct SpinLockInit : public BSSpinLock
{
    SpinLockInit()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace
{
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        SpinLockInit kLock;
        uint32_t uiState;
        BSScript::Variable kResult;
    };

    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        struct NoReturnValueTag {};

        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM, uint32_t auiStackID, NoReturnValueTag)
            : pVM(arpVM), uiStackID(auiStackID), bReturnsValue(false)
        {
        }
        virtual ~LatentCallback();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        uint32_t uiStackID;
        bool bReturnsValue;
    };
}

class GameVM
{
public:
    void SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aPropName, const BSScript::Variable& aValue, uint32_t auiStackID);

    uint8_t pad00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
};

// src: PC_PDB_2019 0x141375ad0
void GameVM::SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aPropName, const BSScript::Variable& aValue, uint32_t auiStackID)
{
    bool bFailed;
    {
        LatentCallback* pCallback = new LatentCallback(pImpl, auiStackID, LatentCallback::NoReturnValueTag());
        BSScript::IVirtualMachine* pVM = pImpl.pObject;
        BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallback(pCallback);
        const char* pName = aPropName.QString();
        bFailed = !pVM->SetPropertyValue(aspObject, pName, aValue, spCallback);
    }

    if (bFailed)
    {
        pImpl->PostError(
            BSScript::Internal::SetPropertyErrorMessage(SetPropertyErrorLambda(aspObject, aPropName)),
            auiStackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace ns_GameVM_SetPropertyValueLatent
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141376930
namespace ns_GameVM_SaveUserLogs {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  struct Buffer {
    char *start;
    char *end;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> int WriteData(T &value) {
    int error;
    if (buffered && buffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        Buffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

namespace BSScript {
class ErrorLogger;
}

class BSFixedString {
public:
  const char *data;
};

struct UserLogEntry {
  BSFixedString key;
  BSScript::ErrorLogger *value;
  UserLogEntry *next;
};

struct UserLogIterator {
  UserLogEntry *cur;
  UserLogEntry *limit;
};

struct UserLogMap {
  __forceinline UserLogIterator Begin() const {
    UserLogIterator it = {0, 0};
    if (entries) {
      it.limit = entries + capacity;
      it.cur = entries;
      bool found = false;
      while (!found && it.cur < it.limit) {
        if (it.cur->next)
          found = true;
        else
          ++it.cur;
      }
    }
    return it;
  }

  __forceinline UserLogIterator End() const {
    UserLogIterator it;
    if (entries) {
      it.limit = entries + capacity;
      it.cur = it.limit;
    } else {
      it.cur = 0;
      it.limit = 0;
    }
    return it;
  }

  template <class F> __forceinline void ForEach(F &f) const {
    UserLogIterator it = Begin();
    UserLogIterator end = End();
    int result = 1;
    while (it.cur != end.cur && result == 1) {
      result = f(it.cur->key, it.cur->value);
      do {
        ++it.cur;
      } while (it.cur < it.limit && !it.cur->next);
    }
  }

  uint64_t pad00;
  uint32_t pad08;
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t good;
  void *sentinel;
  void *allocator;
  UserLogEntry *entries;
};

struct SaveUserLogFunctor {
  bool bResult;
  BSStorage *pStorage;
  BSContainer::ForEachResult operator()(const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger);
};
extern int SaveUserLogFunctor_operator_call(SaveUserLogFunctor *self, const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger);
inline BSContainer::ForEachResult SaveUserLogFunctor::operator()(const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger) {
  return static_cast<BSContainer::ForEachResult>(SaveUserLogFunctor_operator_call(this, asLogName, apLogger));
}

class GameVM {
private:
  bool SaveUserLogs(BSStorage &arkStorage);
  char pad[0x8750];
  BSSpinLock kUserLogLock;
  UserLogMap kUserLogs;
};

// src: PC_PDB_2019 0x141376930
bool GameVM::SaveUserLogs(BSStorage &arkStorage) {
  BSAutoLock<BSSpinLock> kAutoLock(kUserLogLock);
  unsigned int uiCount = kUserLogs.capacity - kUserLogs.freeCount;
  bool bResult = arkStorage.WriteData(uiCount) == 0;
  if (bResult) {
    SaveUserLogFunctor kfunctor;
    kfunctor.bResult = true;
    kfunctor.pStorage = &arkStorage;
    kUserLogs.ForEach(kfunctor);
    bResult = kfunctor.bResult;
  }
  return bResult;
}
}   // namespace ns_GameVM_SaveUserLogs

// @f4 0x141376bd0
namespace ns_GameVM_LoadGameImpl {
// src: PC_PDB_2019 0x141376bd0

extern __declspec(thread) uint32_t etMemContextS_2;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

void BSFixedString_ctor_void(BSFixedString* apString);
void BSFixedString_dtor(BSFixedString* apString);

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_vftable[];
extern const char string_1108[];
extern const char string_1109[];

struct ICachedErrorMessage {
    const void* const* pVTable;
};
void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage);
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage);

struct CachedStringErrorMessage : ICachedErrorMessage {
    explicit CachedStringErrorMessage(const char* apText)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        pText = apText;
        BSFixedString_ctor_void(&sCached);
    }
    ~CachedStringErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    const char* pText;
    BSFixedString sCached;
};

struct VersionErrorFunctor {
    const uint16_t* pVersion;
};

struct CachedVersionErrorMessage : ICachedErrorMessage {
    explicit CachedVersionErrorMessage(const VersionErrorFunctor& arFunctor)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_vftable;
        pFunctor = &arFunctor;
        BSFixedString_ctor_void(&sCached);
    }
    ~CachedVersionErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    const VersionErrorFunctor* pFunctor;
    BSFixedString sCached;
};

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2 };
};
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(ErrorLogger* apLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int Read(uint64_t auiSize, void* apBuffer) const;
};

struct IHandleReaderWriter {
    const void* pVTable;
    const void* pPolicy;
};
void GameScript_SaveFileHandleReaderWriter_ctor(IHandleReaderWriter* apThis, const void* apPolicy);
void BSScript_IHandleReaderWriter_dtor(IHandleReaderWriter* apThis);

struct SaveFileHandleReaderWriter : IHandleReaderWriter {
    explicit SaveFileHandleReaderWriter(const void* apPolicy) { GameScript_SaveFileHandleReaderWriter_ctor(this, apPolicy); }
    ~SaveFileHandleReaderWriter() { BSScript_IHandleReaderWriter_dtor(this); }
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk01();
    virtual bool LoadGame(const BSStorage& aStorage, IHandleReaderWriter& arHandles, bool& arbDataValid, bool& arbDataMissing);
};

class TypeInfo {
public:
    enum RawType { kNone = 0 };
    TypeInfo(RawType aType) : data(0) { rawType = aType; }
    union {
        RawType rawType;
        uint64_t data;
    };
};

class Variable {
public:
    Variable() : varType(TypeInfo::kNone), uiValue(0) {}
    ~Variable() { Cleanup(this); }
    static void Cleanup(Variable* apThis);
    TypeInfo varType;
    uint64_t uiValue;
};

class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    struct iterator {
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& ar) const { return p != ar.p; }
        T* p;
    };
    iterator begin() const { return iterator(!size ? 0 : (T*)pBuffer); }
    iterator end() const { return iterator(!size ? 0 : (T*)pBuffer + size); }
};

struct Handler;
extern Handler* BSTSingletonSDMBase_pinstanceS_88;
extern Handler* BSTSingletonSDMBase_pinstanceS_87;
extern Handler* BSTSingletonSDMBase_pinstanceS_318;
extern Handler* BSTSingletonSDMBase_pinstanceS_322;
extern Handler* BSTSingletonSDMBase_pinstanceS_314;
extern Handler* BSTSingletonSDMBase_pinstanceS_313;
extern Handler* BSTSingletonSDMBase_pinstanceS_311;
extern Handler* BSTSingletonSDMBase_pinstanceS_86;
extern Handler* BSTSingletonSDMBase_pinstanceS_315;
extern Handler* BSTSingletonSDMBase_pinstanceS_323;
extern Handler* BSTSingletonSDMBase_pinstanceS_321;
extern Handler* BSTSingletonSDMBase_pinstanceS_310;
extern Handler* BSTSingletonSDMBase_pinstanceS_316;
extern Handler* BSTSingletonSDMBase_pinstanceS_317;
extern Handler* BSTSingletonSDMBase_pinstanceS_319;

bool GameScript_TimerEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_LOSEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, uint16_t ausVersion, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_SleepEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_TrackedStatsEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, uint16_t ausVersion, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_InventoryEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool GameScript_CustomEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_CombatEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool GameScript_DistanceEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_MenuEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool GameScript_WaitEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_TeleportEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_LoadAllBindingData(const BSStorage& aStorage);
bool GameScript_AnimCallbackMgr_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_PathingCallbackMgr_LoadGame(Handler* apThis, const BSStorage& aStorage);
bool GameScript_QuestCallbackMgr_LoadGame(Handler* apThis, const BSStorage& aStorage);
bool GameScript_SoundCallbackMgr_LoadGame(Handler* apThis, const BSStorage& aStorage);

class GameVM;
bool GameVM_LoadUserLogs(GameVM* apThis, const BSStorage& aStorage, bool& arbDataValid);
bool GameVM_LoadDelayedFunctors(GameVM* apThis, const BSStorage& aStorage, uint16_t ausVersion, BSScrapArray<uint32_t>& arForceReturnLatents, bool& arbDataValid);
void GameScript_ObjectBindPolicy_ResolveScriptProperties(void* apPolicy);

class VirtualMachine {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48();
    virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arValue);
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59();
    virtual void TraceStack(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
};

class GameVM {
public:
    char pad000[0xb0];
    VirtualMachine* pImpl;
    IVMSaveLoadInterface* pSaveLoadInterface;
    char pad0c0[0x130 - 0xc0];
    ErrorLogger kLogger;
    char pad131[0x1e0 - 0x131];
    char kHandlePolicy[0xa8];
    char kObjectBindPolicy[0xd8];

private:
    bool LoadGameImpl(const BSStorage& aStorage, bool& arbFatalLoad);
};

static inline bool ReadVersion(const BSStorage& aStorage, uint16_t& arusVersion)
{
    uint16_t usValue;
    if (aStorage.Read(sizeof(usValue), &usValue) == 0) {
        arusVersion = usValue;
        return true;
    }
    return false;
}

bool GameVM::LoadGameImpl(const BSStorage& aStorage, bool& arbFatalLoad)
{
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&kLogger, CachedStringErrorMessage("Loading game..."), ErrorLogger::kInfo);
    GameScript_ObjectBindPolicy_ResolveScriptProperties(kObjectBindPolicy);
    SaveFileHandleReaderWriter handleReaderWriter(kHandlePolicy);
    bool bdataValid = true;
    bool bdataMissing = false;
    bool bloaded = pSaveLoadInterface->LoadGame(aStorage, handleReaderWriter, bdataValid, bdataMissing);
    MemoryContextScope scope(0x12);
    uint16_t usloadedVersion = 0;
    bloaded = bloaded && ReadVersion(aStorage, usloadedVersion);
    bdataMissing = bdataMissing || usloadedVersion == 0xffff;
    BSScrapArray<uint32_t> forceReturnLatents;
    if (!bdataMissing) {
        if (usloadedVersion > 0x11) {
            VersionErrorFunctor functor = { &usloadedVersion };
            BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&kLogger, CachedVersionErrorMessage(functor), ErrorLogger::kError);
            bloaded = false;
        } else if (bloaded) {
            bool bok = GameScript_TimerEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_88, *pSaveLoadInterface, aStorage, bdataValid)
                && GameVM_LoadUserLogs(this, aStorage, bdataValid)
                && GameVM_LoadDelayedFunctors(this, aStorage, usloadedVersion, forceReturnLatents, bdataValid)
                && GameScript_LOSEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_87, *pSaveLoadInterface, handleReaderWriter, usloadedVersion, aStorage, bdataValid)
                && GameScript_SleepEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_318, *pSaveLoadInterface, aStorage, bdataValid)
                && GameScript_TrackedStatsEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_322, *pSaveLoadInterface, handleReaderWriter, usloadedVersion, aStorage, bdataValid)
                && GameScript_InventoryEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_314, *pSaveLoadInterface, aStorage, usloadedVersion, bdataValid)
                && GameScript_CustomEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_313, *pSaveLoadInterface, aStorage, bdataValid);
            if (usloadedVersion >= 2)
                bok = bok && GameScript_CombatEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_311, *pSaveLoadInterface, handleReaderWriter, aStorage, usloadedVersion, bdataValid);
            if (usloadedVersion >= 3)
                bok = bok && GameScript_DistanceEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_86, *pSaveLoadInterface, handleReaderWriter, aStorage, bdataValid);
            if (usloadedVersion >= 5)
                bok = bok && GameScript_MenuEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_315, *pSaveLoadInterface, handleReaderWriter, aStorage, usloadedVersion, bdataValid);
            if (usloadedVersion >= 9)
                bok = bok && GameScript_WaitEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_323, *pSaveLoadInterface, aStorage, bdataValid)
                    && GameScript_TeleportEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_321, *pSaveLoadInterface, aStorage, bdataValid);
            bloaded = bok && GameScript_LoadAllBindingData(aStorage)
                && GameScript_AnimCallbackMgr_LoadGame(BSTSingletonSDMBase_pinstanceS_310, *pSaveLoadInterface, aStorage, bdataValid)
                && GameScript_PathingCallbackMgr_LoadGame(BSTSingletonSDMBase_pinstanceS_316, aStorage)
                && GameScript_QuestCallbackMgr_LoadGame(BSTSingletonSDMBase_pinstanceS_317, aStorage)
                && GameScript_SoundCallbackMgr_LoadGame(BSTSingletonSDMBase_pinstanceS_319, aStorage);
        }
    } else {
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&kLogger, CachedStringErrorMessage(string_1108), ErrorLogger::kError);
    }
    arbFatalLoad = !bloaded || bdataMissing;
    Variable noneVal;
    for (uint32_t uiStackID : forceReturnLatents) {
        VirtualMachine* pVM = pImpl;
        pVM->TraceStack(CachedStringErrorMessage(string_1109), uiStackID, ErrorLogger::kError);
        pImpl->ReturnFromLatent(uiStackID, noneVal);
    }
    return bloaded && bdataValid;
}
}   // namespace ns_GameVM_LoadGameImpl

// @f4 0x1413771f0
namespace ns_GameVM_LoadUserLogs {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t getSize() const = 0;
    virtual size_t getPosition() const = 0;
    virtual int seek(size_t, int) const = 0;
    virtual int read(size_t, unsigned char*) const = 0;
    virtual int write(size_t, const unsigned char*) = 0;
};

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char*);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    void* data;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedStringCS&);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&&);
    void* data;
};

extern void** AssignStringHandle(void**, const char*);

extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern unsigned BSFixedStringCS_QEmptyString_local_static_guard;
extern const char string_2[];
extern void atexit_BSFixedStringCS_QEmptyString_empty();

class GameVM {
public:
    bool LoadUserLogs(const BSStorage& arStream, bool* apbSuccess);
    bool OpenUserLog(const BSFixedString& asLogName);

    char state[0x8750];
    BSSpinLock slUserLogLock;
};

template <class T>
__forceinline int ReadValue(const BSStorage& s, T& out) {
    T raw;
    int err = s.read(sizeof(T), reinterpret_cast<unsigned char*>(&raw));
    if (!err)
        out = raw;
    return err;
}

// src: PC_PDB_2019 0x1413771f0
bool GameVM::LoadUserLogs(const BSStorage& arStream, bool* apbSuccess)
{
    BSAutoLock<BSSpinLock> lock(slUserLogLock);
    unsigned uiCount = 0;
    int err = ReadValue(arStream, uiCount);
    bool bOk = err == 0;
    BSFixedString logName;
    for (unsigned i = 0; i < uiCount && bOk; ++i) {
        {
            BSFixedStringCS cs;
            unsigned length = 0;
            err = ReadValue(arStream, length);
            if (!err) {
                if (length) {
                    MemoryManager::AutoScrapBuffer buffer(length + 1u, 8);
                    char* chars = static_cast<char*>(buffer.pPtr);
                    err = arStream.read(length, reinterpret_cast<unsigned char*>(chars));
                    chars[length] = 0;
                    AssignStringHandle(&cs.data, chars);
                } else {
                    if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
                        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
                        new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(string_2);
                        atexit(atexit_BSFixedStringCS_QEmptyString_empty);
                    }
                    cs = BSFixedStringCS_QEmptyString_empty;
                }
            }
            logName = BSFixedString(cs);
        }
        bOk = err == 0;
        if (bOk)
            *apbSuccess = OpenUserLog(logName) && *apbSuccess;
    }
    return bOk;
}
}   // namespace ns_GameVM_LoadUserLogs

// @f4 0x141377560
namespace ns_GameVM_HandleIDRemap {
// src: PC_PDB_2019 0x141377560
// GameVM::HandleIDRemap: a form ID was remapped; tells the VM the old handle became the new one (allocations made
// meanwhile are tagged with memory context 0x12).

extern __declspec(thread) uint32_t etMemContextS_2;  // the thread's current memory context

class BSAutoMemContext
{
public:
    explicit BSAutoMemContext(uint32_t auiContext) : uiOldContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~BSAutoMemContext() { etMemContextS_2 = uiOldContext; }

    uint32_t uiOldContext;
};

namespace GameScript
{
class HandlePolicy
{
public:
    static uint64_t GetHandleForFormID(unsigned int aFormID);
};
}

class GameVM
{
private:
    void HandleIDRemap(unsigned int aOldID, unsigned int aNewID);
    void HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle);
};

void GameVM::HandleIDRemap(unsigned int aOldID, unsigned int aNewID)
{
    BSAutoMemContext kContext(0x12);
    const uint64_t oldHandle = GameScript::HandlePolicy::GetHandleForFormID(aOldID);
    const uint64_t newHandle = GameScript::HandlePolicy::GetHandleForFormID(aNewID);
    HandleChanged(oldHandle, newHandle);
}
}   // namespace ns_GameVM_HandleIDRemap

// @f4 0x141378650
namespace ns_lambda_6d02d13e_operator_call {
class TESObjectREFR;

// BSTArrayBase constructor and destructor (not declared in BSTArray.h yet; called as free functions on the base).
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

namespace BSScript {
class IVirtualMachine;

// The type of a script value.
class TypeInfo {
public:
    uint64_t uiRawType;
};

class Variable {
public:
    Variable& operator=(const Variable& arRHS)
    {
        Assign(arRHS);
        return *this;
    }

    // Moves by swapping, so the temporary releases what this held.
    Variable& operator=(Variable&& arRHS)
    {
        std::swap(arRHS.kType, kType);
        std::swap(arRHS.kValue, kValue);
        return *this;
    }

    ~Variable() { Cleanup(); }

private:
    void Cleanup();
    void Assign(const Variable& arRHS);

    TypeInfo kType;
    uint64_t kValue;   // the value union
};

}

// BSScript::Internal::CreateVarFromValue<TESObjectREFR> (not bound in the symbol map).
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameVM(TESObjectREFR* apValue, BSScript::IVirtualMachine& arVM);

// The scrap-heap block of a BSScrapArray.  src: symbol map (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;   // guessed name
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool SetSize(uint32_t auiSize);

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pEntry->~T();
            ++pEntry;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// Sets the thread's memory context for its scope and restores the previous one (name is a guess).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

typedef std::function<bool (BSScrapArray<BSScript::Variable>&)> ArgumentFunctor;

// What the closure refers to (layout from this function only; the first two members are not read here).
struct RefEventArguments {
    uint64_t uiUnknown00;               // meaning unknown
    uint64_t uiUnknown08;               // meaning unknown
    const ArgumentFunctor* pArgFunctor; // fills the event's own arguments
    TESObjectREFR* pRef;                // passed as the first argument
    BSScript::IVirtualMachine* pVM;
};

// The closure of a lambda in BGSGameVM.cpp: it puts the reference first, then the functor's arguments.
struct RefEventArgumentLambda {
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

    const RefEventArguments& rArguments;
};

// src: PC_PDB_2019 0x141378650 (<lambda_070e0ad789e821c749ce9775d354103d>::operator(); closure type named here)
bool RefEventArgumentLambda::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    MemoryContextScope context(0x12);
    BSScrapArray<BSScript::Variable> eventArgsA;
    const bool bResult = (*rArguments.pArgFunctor)(eventArgsA);
    if (bResult) {
        arArgs.SetSize(eventArgsA.size + 1);
        {
            BSScript::Variable refVar = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameVM(rArguments.pRef, *rArguments.pVM);
            arArgs[0] = std::move(refVar);
        }
        for (uint32_t i = 0; i < eventArgsA.size; ++i) {
            arArgs[i + 1] = eventArgsA[i];
        }
    }
    return bResult;
}
}   // namespace ns_lambda_6d02d13e_operator_call

// @f4 0x1413789b0
namespace ns_lambda_452e3826_operator_call {
class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();
	BSFixedString& operator=(const char* apString);

	unsigned int QLength() const;
	const char* QString() const;

	const char* pData;
};

class FixedLengthMemoryManagementPol;

template <class CharT, int MAX_LENGTH, class MemoryPolicy>
class BSStringT
{
public:
	BSStringT() : pString(0), usLength(0), usMaxLength(0) {}
	~BSStringT() { pString = 0; }

	int SPrintF(const char* apFormat, ...);

	operator const CharT*() const { return pString ? pString : ""; }

	CharT Buffer[MAX_LENGTH];
	CharT* pString;
	unsigned short usLength;
	unsigned short usMaxLength;
};

namespace BSScript
{
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual void Unk08();
		virtual void Unk10();
		virtual void Unk18();
		virtual void Unk20();
		virtual void Unk28();
		virtual void Unk30();
		virtual void Unk38();
		virtual void Unk40();
		virtual void Unk48();
		virtual void Unk50();
		virtual void Unk58();
		virtual void Unk60();
		virtual void Unk68();
		virtual void Unk70();
		virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const;
	};

	class VirtualMachine
	{
	public:
		unsigned char pad00[0x1e0];
		IObjectHandlePolicy HandlePolicy;
	};
}

// A closure that builds the heading for an event-registration dump: which object, and which script on it (all
// scripts when no name was given).
struct EventRegistrationHeadingLambda
{
	void lambda_452e3826_operator_call(BSFixedString& arHeading) const;

	unsigned __int64 hObject;
	BSFixedString sScriptName;
	BSScript::VirtualMachine* pVM;
};

void EventRegistrationHeadingLambda::lambda_452e3826_operator_call(BSFixedString& arHeading) const
{
	BSFixedString objectName;
	pVM->HandlePolicy.ConvertHandleToString(hObject, objectName);
	BSStringT<char, 1024, FixedLengthMemoryManagementPol> heading;
	if (sScriptName.QLength() == 0)
	{
		heading.SPrintF("Event registrations for all scripts on %s:", objectName.QString());
	}
	else
	{
		heading.SPrintF("Event registrations for [%s <%s>]:", sScriptName.QString(), objectName.QString());
	}
	arHeading = heading;
}
}   // namespace ns_lambda_452e3826_operator_call

// @f4 0x14137a2c0
namespace ns_TESObjectCELL_ForEachReference_lambda_d9281a0a {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct VObj {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void* vf38(uint32_t a, void* item);
};

struct Self {
    uint8_t unk0[0x70];
    void** data;
    uint64_t unk78;
    uint32_t count;
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;
};

extern void GameScript_ObjectBindPolicy_InitScripts(void* dst, void* val);

int TESObjectCELL_ForEachReference_lambda_d9281a0a(Self* self, uint8_t** arg2) {
    LockGuard guard(&self->lock);
    for (int64_t i = static_cast<int32_t>(self->count) - 1; i >= 0; --i) {
        void* item = self->data[i];
        if (item) {
            VObj* v = reinterpret_cast<VObj*>(*arg2 + 0x1e0);
            void* r = v->vf38(0x40, item);
            GameScript_ObjectBindPolicy_InitScripts(*arg2 + 0x288, r);
        }
    }
    return 1;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_d9281a0a

// @f4 0x14137bd30
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_83 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_83(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_83

// @f4 0x14137bdc0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4483c9eb {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_4483c9eb(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4483c9eb

// @f4 0x14137be50
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4b1b5559 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_4b1b5559(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4b1b5559

// @f4 0x14137bee0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_70e12aa8 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_70e12aa8(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_70e12aa8

// @f4 0x14137bf70
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ad1e7e20 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_ad1e7e20(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ad1e7e20

// @f4 0x14137f910
namespace ns_ScriptFoundCallback_operator_call {
class BSStringPool { public: class Entry; };
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BSResource
{
    struct FileID { uint32_t uiFile, uiExt; };
    struct ID : FileID { uint32_t uiDir; };
    class ArchiveFoundStreamCB
    {
    public:
        virtual ~ArchiveFoundStreamCB();
        virtual void operator()(const char*, const char*, const ID&) = 0;
    };
}

extern uint32_t ScriptExtIDC_uiExt;

template <class K, class V> struct BSTSetKeyValuePolicy;
template <class K, class V, template<class, class> class P> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template<class, class> class P, class H, class A, unsigned N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef BSTScatterTableEntry<K, V, P> entry_type;
    typedef H hash_policy;
    typedef A allocator;
};

template <class T>
class BSTScatterTableKernel : public T, public T::hash_policy
{
    unsigned uiSize, uiFree, uiLastFree;
    typename T::entry_type* pTerminator;
};

template <class T>
class BSTScatterTableBase : public BSTScatterTableKernel<T>
{
protected:
    bool SetAtImpl(const typename T::key_type&, const typename T::key_type&);
    typename T::allocator allocator;
    typename T::entry_type* pTable;
};

template <class K, template<class> class Hash, template<class> class Alloc>
struct BSTSetTraits
{
    typedef K key_type;
    typedef BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, Hash<K>,
        Alloc<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> table_traits;
};

template <class T>
class BSTSetBase : public T, public BSTScatterTableBase<typename T::table_traits>
{
public:
    // The insertion helper name is inferred from RemoveElement.
    bool AddElement(const typename T::key_type& key) { return this->SetAtImpl(key, key); }
};

template <class K, template<class> class H = BSTScatterTableDefaultHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<K, H, BSTScatterTableHeapAllocator> > {};

// Scope guard name is inferred.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace
{
    class ScriptFoundCallback : public BSResource::ArchiveFoundStreamCB
    {
    public:
        virtual void operator()(const char*, const char* apName, const BSResource::ID& arID);
        BSSpinLock lock;
        BSTSet<BSFixedString> scriptNames; // member name is a guess
    };

    // src: PC_PDB_2019 0x14137f910
    void ScriptFoundCallback::operator()(const char*, const char* apName, const BSResource::ID& arID)
    {
        if (arID.uiExt != ScriptExtIDC_uiExt)
            return;

        char sbuffer[1024]; // script filename buffer
        strcpy_s(sbuffer, sizeof(sbuffer), apName);
        unsigned int length = static_cast<unsigned int>(strlen(sbuffer));
        if (length > 4)
            length -= 4;
        sbuffer[length] = 0;

        MemoryContextScope context(18);
        BSAutoLock<BSSpinLock> guard(lock);
        scriptNames.AddElement(BSFixedString(sbuffer));
    }
}
}   // namespace ns_ScriptFoundCallback_operator_call

// @f4 0x142ad5490
namespace ns_init_bVMAssertOnOverflow {
// src: PC_PDB_2019 0x142ad5490: bVMAssertOnOverflow. One definition, two functions: its dynamic initializer 0x142ad5490 and its atexit
// destructor 0x142bf7f70.
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);
}   // namespace ns_init_bVMAssertOnOverflow

// @f4 0x142ad54f0
namespace ns_init_bVMEnableProfiling {
// src: PC_PDB_2019 0x142ad54f0: bVMEnableProfiling. One definition, two functions: its dynamic initializer 0x142ad54f0 and its atexit
// destructor 0x142bf7fb0.
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
}   // namespace ns_init_bVMEnableProfiling

// @f4 0x142ad5550
namespace ns_init_bVMLoadDebugInfo {
// src: PC_PDB_2019 0x142ad5550: bVMLoadDebugInfo. One definition, two functions: its dynamic initializer 0x142ad5550 and its atexit
// destructor 0x142bf7ff0.
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
}   // namespace ns_init_bVMLoadDebugInfo

// @f4 0x142ad5780
namespace ns_init_iVMMaxAllocatedMemoryBytes {
// src: PC_PDB_2019 0x142ad5780: iVMMaxAllocatedMemoryBytes. One definition, two functions: its dynamic initializer 0x142ad5780 and its atexit
// destructor 0x142bf80f0.
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);
}   // namespace ns_init_iVMMaxAllocatedMemoryBytes

// @f4 0x142ad57e0
namespace ns_init_iVMMaxMemoryPageSize {
// src: PC_PDB_2019 0x142ad57e0: iVMMaxMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad57e0 and its atexit
// destructor 0x142bf8130.
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
}   // namespace ns_init_iVMMaxMemoryPageSize

// @f4 0x142ad5840
namespace ns_init_iVMMaxStackDepth {
// src: PC_PDB_2019 0x142ad5840: iVMMaxStackDepth. One definition, two functions: its dynamic initializer 0x142ad5840 and its atexit
// destructor 0x142bf8170.
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);
}   // namespace ns_init_iVMMaxStackDepth

// @f4 0x142ad58a0
namespace ns_init_iVMMinMemoryPageSize {
// src: PC_PDB_2019 0x142ad58a0: iVMMinMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad58a0 and its atexit
// destructor 0x142bf81b0.
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
}   // namespace ns_init_iVMMinMemoryPageSize

// @f4 0x142bf7f70
namespace ns_atexit_bVMAssertOnOverflow {
// src: PC_PDB_2019 0x142ad5490: bVMAssertOnOverflow. One definition, two functions: its dynamic initializer 0x142ad5490 and its atexit
// destructor 0x142bf7f70.
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);
}   // namespace ns_atexit_bVMAssertOnOverflow

// @f4 0x142bf7fb0
namespace ns_atexit_bVMEnableProfiling {
// src: PC_PDB_2019 0x142ad54f0: bVMEnableProfiling. One definition, two functions: its dynamic initializer 0x142ad54f0 and its atexit
// destructor 0x142bf7fb0.
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
}   // namespace ns_atexit_bVMEnableProfiling

// @f4 0x142bf7ff0
namespace ns_atexit_bVMLoadDebugInfo {
// src: PC_PDB_2019 0x142ad5550: bVMLoadDebugInfo. One definition, two functions: its dynamic initializer 0x142ad5550 and its atexit
// destructor 0x142bf7ff0.
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
}   // namespace ns_atexit_bVMLoadDebugInfo

// @f4 0x142bf8030
namespace ns_atexit_fVMExtraTaskletBudgetMS {
// src: PC_PDB_2019 0x142ad5630: fVMExtraTaskletBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5630 and its atexit
// destructor 0x142bf8030.
SettingT<INISettingCollection> fVMExtraTaskletBudgetMS("fExtraTaskletBudgetMS:Papyrus", 1.2f);
}   // namespace ns_atexit_fVMExtraTaskletBudgetMS

// @f4 0x142bf8070
namespace ns_atexit_fVMPostLoadUpdateTimeMS {
// src: PC_PDB_2019 0x142ad56a0: fVMPostLoadUpdateTimeMS. One definition, two functions: its dynamic initializer 0x142ad56a0 and its atexit
// destructor 0x142bf8070.
SettingT<INISettingCollection> fVMPostLoadUpdateTimeMS("fPostLoadUpdateTimeMS:Papyrus", 500.0f);
}   // namespace ns_atexit_fVMPostLoadUpdateTimeMS

// @f4 0x142bf80b0
namespace ns_atexit_fVMUpdateBudgetMS {
// src: PC_PDB_2019 0x142ad5710: fVMUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5710 and its atexit
// destructor 0x142bf80b0.
SettingT<INISettingCollection> fVMUpdateBudgetMS("fUpdateBudgetMS:Papyrus", 1.2f);
}   // namespace ns_atexit_fVMUpdateBudgetMS

// @f4 0x142bf80f0
namespace ns_atexit_iVMMaxAllocatedMemoryBytes {
// src: PC_PDB_2019 0x142ad5780: iVMMaxAllocatedMemoryBytes. One definition, two functions: its dynamic initializer 0x142ad5780 and its atexit
// destructor 0x142bf80f0.
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);
}   // namespace ns_atexit_iVMMaxAllocatedMemoryBytes

// @f4 0x142bf8130
namespace ns_atexit_iVMMaxMemoryPageSize {
// src: PC_PDB_2019 0x142ad57e0: iVMMaxMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad57e0 and its atexit
// destructor 0x142bf8130.
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
}   // namespace ns_atexit_iVMMaxMemoryPageSize

// @f4 0x142bf8170
namespace ns_atexit_iVMMaxStackDepth {
// src: PC_PDB_2019 0x142ad5840: iVMMaxStackDepth. One definition, two functions: its dynamic initializer 0x142ad5840 and its atexit
// destructor 0x142bf8170.
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);
}   // namespace ns_atexit_iVMMaxStackDepth

// @f4 0x142bf81b0
namespace ns_atexit_iVMMinMemoryPageSize {
// src: PC_PDB_2019 0x142ad58a0: iVMMinMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad58a0 and its atexit
// destructor 0x142bf81b0.
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
}   // namespace ns_atexit_iVMMinMemoryPageSize
