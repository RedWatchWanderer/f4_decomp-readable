// Functions of game/misc/AppResourceCaching in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <ctype.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140d0d310
namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching {
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint32_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AppResourceCaching(ScatterTable* table, ScatterEntry* entries);


struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x140d0d310
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AppResourceCaching(this, entries);
                if (freeEntry) {
                    uint32_t existingHash = entry->key;
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching

// @f4 0x140d0d470
namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_2 {
struct ResID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    bool operator==(const ResID& o) const {
        uint64_t a = (static_cast<uint64_t>(ext) << 32) | file;
        uint64_t b = (static_cast<uint64_t>(o.ext) << 32) | o.file;
        return (a == b) & (dir == o.dir);
    }
};

struct ScatterEntry {
    ResID key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(const ResID& newKey, const uint32_t& newVal, ScatterEntry* nextEntry)
        : key(newKey), value(newVal), next(nextEntry) {}
};

struct ScatterTable;
extern "C" ScatterEntry* BSTScatterTableKernel_GetNewEntry_AppResourceCaching_2(ScatterTable* table, ScatterEntry* entries);

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const ResID* key, const uint32_t* val);
};

// src: PC_PDB_2019 0x140d0d470
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ResID* key, const uint32_t* val) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *val;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AppResourceCaching_2(this, entries);
                if (freeEntry) {
                    ScatterEntry* home = &entries[entry->key.file & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *val, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *val, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_2

// @f4 0x140d0ea10
namespace ns_AppResourceCaching_Manager_AddESMOp {
// src: PC_PDB_2019 0x140d0ea10

extern "C" char MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence);

__forceinline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) {
        if (pObject) _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer() {
        T* pTemp = pObject;
        if (pTemp && !_InterlockedDecrement(&pTemp->uiRefCount)) delete pTemp;
    }
    BSTSmartPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (apObject != pOld) {
            if (apObject) _InterlockedIncrement(&apObject->uiRefCount);
            pObject = apObject;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount)) delete pOld;
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSResource {
    unsigned int QPathSeparator();

    class Location {
    public:
        void* pVTable;
        bool bMounted;
    };

    namespace CacheDrive {
        class Op {
        public:
            Op(const BSFixedString& arName, Location& arLocation);
            virtual ~Op();
            void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }

            long uiRefCount;
        };

        class Task {
        public:
            Task(const char* apName);
            virtual ~Task();
            void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
            void AddOp(const BSTSmartPointer<Op>& arspOp, unsigned int auiPriority);

            long uiRefCount;
            char pad0C[0x34];
        };
    }
}

namespace AppResourceCaching {
namespace {
    class CacheESMOp : public BSResource::CacheDrive::Op {
    public:
        CacheESMOp(const BSFixedString& arName, BSResource::Location& arLocation) : Op(arName, arLocation) {}
        virtual ~CacheESMOp();

        char pad0C[0x38];
    };

    inline const char* ConvertPath(char* apPath, const char* apNameText) {
        char* pDest = apPath;
        bool bContinue = true;
        do {
            int c = *apNameText++;
            if (c != 0) {
                if (c == '/' || c == '\\') {
                    *pDest = (char)BSResource::QPathSeparator();
                    ++pDest;
                    continue;
                }
                if (c >= 'a' && c <= 'z') {
                    *pDest = (char)toupper(c);
                    ++pDest;
                    continue;
                }
            } else {
                bContinue = false;
            }
            *pDest = (char)c;
            ++pDest;
        } while (bContinue);
        return apPath;
    }

    class Manager {
    public:
        void AddESMOp(const char* apNameText, BSResource::Location& arLocation, unsigned int auiPriority);

        char pad00[0x110];
        BSTSmartPointer<BSResource::CacheDrive::Task> spTask;   // 0x110
    };

    void Manager::AddESMOp(const char* apNameText, BSResource::Location& arLocation, unsigned int auiPriority) {
        if (!spTask) spTask = new BSResource::CacheDrive::Task(0);
        char path[260];
        spTask->AddOp(BSTSmartPointer<BSResource::CacheDrive::Op>(new CacheESMOp(BSFixedString(ConvertPath(path, apNameText)), arLocation)), auiPriority);
    }
}
}
}   // namespace ns_AppResourceCaching_Manager_AddESMOp

// @f4 0x140d0ec50
namespace ns_AppResourceCaching_Manager_AddOp {
// src: PC_PDB_2019 0x140d0ec50

struct TESDataHandlerPostBuildFileListEvent;

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase {
public:
    ~BSTArray();
};

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(BSIntrusiveRefCounted* apObj) {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }
    static bool Release(BSIntrusiveRefCounted* apObj) {
        return _InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0;
    }
};

template <class T, class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) {
            TRefCount::Acquire(pObject);
        }
    }
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            if (TRefCount::Release(p)) {
                delete p;
            }
        }
    }

    BSTSmartPointer& operator=(T* apObj) {
        if (apObj != pObject) {
            T* pOld = pObject;
            if (apObj) {
                TRefCount::Acquire(apObj);
            }
            pObject = apObj;
            if (pOld) {
                if (TRefCount::Release(pOld)) {
                    delete pOld;
                }
            }
        }
        return *this;
    }

    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
struct BSTSingletonSDM {
    unsigned char ucTag;
};

namespace BSResource {
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;
    class AsyncStream;
    class Stream;
    class LooseFileLocation;

    unsigned int QPathSeparator();

    class Location {
    public:
        virtual ~Location();
        bool bMounted;
    };

    class ICacheDriveOp : public BSIntrusiveRefCounted {
    public:
        virtual ~ICacheDriveOp();
    };

    namespace CacheDrive {
        class Op : public ICacheDriveOp {
        public:
            Op(const BSFixedString& arPath, Location& arLocation);

            static void* operator new(size_t auiSize) {
                return MemoryManager::Instance().Allocate(auiSize, 0, false);
            }
            static void operator delete(void* apMem) {
                MemoryManager::Instance().Deallocate(apMem, false);
            }

            unsigned __int64 uiFileSize;
            BSFixedString Path;
            BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncSource;
            BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
            Location* pSourceLocation;
            LooseFileLocation* pDestLocation;
            unsigned int uiPriority;
        };

        class Task : public BSIntrusiveRefCounted {
        public:
            virtual ~Task();
            Task(const char* apCleanFilesList);

            static void* operator new(size_t auiSize) {
                return MemoryManager::Instance().Allocate(auiSize, 0, false);
            }
            static void operator delete(void* apMem) {
                MemoryManager::Instance().Deallocate(apMem, false);
            }

            void AddOp(
                const BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>& arOp,
                unsigned int auiPriority);

            BSTArray<BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;
            const char* pCleanFilesList;
            unsigned int uiMaximumPacketAlign;
            unsigned int uiMaximumBufferSize;
            bool bCancel;
            bool bInitialCachingCompleted;
        };
    }
}

struct BSTScatterTableEmptyTraits {};
struct BSTScatterTableEmptyHashPolicy {};
struct BSTScatterTableEmptyAllocator {};

struct BSTScatterTableKernelStorage
    : public BSTScatterTableEmptyTraits
    , public BSTScatterTableEmptyHashPolicy {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
};

struct BSTScatterTableStorage
    : public BSTScatterTableKernelStorage
    , public BSTScatterTableEmptyAllocator {
    void* pTable;
};

struct BSTSmallArrayLocationStorage {
    unsigned int uiCapacity;
    union {
        void* pHeap;
        struct {
            BSStringPool::Entry* pPathEntry;
            BSResource::LooseFileLocation* pLocation;
        } aLocal[4];
    } ExtendedBuffer;
    BSTArrayBase Base;
};

namespace AppResourceCaching {
    namespace {
        inline const char* NormalizePath(const char* apNameText, char* apBuffer) {
            bool bContinue = true;
            char* pOut = apBuffer;
            while (bContinue) {
                int c = *apNameText++;
                if (c != '\0') {
                    if (c != '/' && c != '\\') {
                        if (c >= 'a' && c <= 'z') {
                            *pOut++ = static_cast<char>(toupper(c));
                            continue;
                        }
                    } else {
                        *pOut++ = static_cast<char>(BSResource::QPathSeparator());
                        continue;
                    }
                } else {
                    bContinue = false;
                }
                *pOut++ = static_cast<char>(c);
            }
            return apBuffer;
        }

        class Manager
            : public BSTEventSink<BSResource::NameFoundEvent>
            , public BSTEventSink<BSResource::ArchiveRegisteredEvent>
            , public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
            , public BSTSingletonSDM<Manager> {
        private:
            void AddOp(const char* apNameText, BSResource::Location& arLocation, unsigned int auiPriority);

            BSSpinLock TableLock;
            BSTScatterTableStorage DirPriorityMap;
            BSSpinLock DirMapLock;
            BSTScatterTableStorage FilePriorityMap;
            BSSpinLock FileMapLock;
            BSTScatterTableStorage CachedFilesSet;
            BSTSmallArrayLocationStorage LooseLocations;
            BSResource::Location* pDefaultLocation;
            unsigned int uiCacheState;
            BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;
        };

        // src: PC_PDB_2019 0x140d0ec50
        void Manager::AddOp(const char* apNameText, BSResource::Location& arLocation, unsigned int auiPriority) {
            if (!spTask) {
                spTask = new BSResource::CacheDrive::Task(0);
            }
            char path[260];
            spTask->AddOp(
                BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>(
                    new BSResource::CacheDrive::Op(BSFixedString(NormalizePath(apNameText, path)), arLocation)),
                auiPriority);
        }
    }
}
}   // namespace ns_AppResourceCaching_Manager_AddOp
