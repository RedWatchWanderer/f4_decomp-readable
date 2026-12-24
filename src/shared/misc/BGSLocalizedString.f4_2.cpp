// Functions of shared/misc/BGSLocalizedString in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <string.h>
#include "Setting.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1401b3520
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSLocalizedStringDL_ResolveID {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS_2) { etMemContextS_2 = c; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiInitial);
}

template<class T> __forceinline void Swap(T& a, T& b) { T t = a; a = b; b = t; }
namespace BGSLocalizedStrings {
    struct ScrapStringBuffer {
        ScrapStringBuffer() : Offset(0) {}
        ScrapStringBuffer(uint64_t auiSize) : Buffer(auiSize, 8), Offset(0) {}
        ScrapStringBuffer(uint64_t auiSize, const char* apText) : Buffer(auiSize, 8), Offset(0) { strcpy_s(static_cast<char*>(Buffer.pPtr), auiSize, apText); }
        ScrapStringBuffer& operator=(ScrapStringBuffer&& arRHS) {
            Swap(arRHS.Buffer.pPtr, Buffer.pPtr);
            Offset = arRHS.Offset;
            return *this;
        }
        char* GetString() { return static_cast<char*>(Buffer.pPtr) + Offset; }
        MemoryManager::AutoScrapBuffer Buffer;
        unsigned __int64 Offset;
    };
}

class TESFile {
public:
    int m_lastError;
    TESFile* pThreadSafeParent;
    char cPad10[0x60];
    char m_Filename[260];
};

namespace {
class StringFileInfo {
public:
    StringFileInfo(const char* apFilename, const char* apExt, bool abStoreStringBlock);
    BGSLocalizedStrings::ScrapStringBuffer ResolveID(unsigned int auiID);
    char cData[0x38];
};
}

struct NoOpPreviousValueFunctor {};

struct StringFileEntry {
    BSFixedString kKey;
    StringFileInfo* pValue;
    StringFileEntry* pNext;
};

struct StringFileTable {
    bool BSTScatterTableKernel_SetAt_BGSLocalizedString_3(StringFileEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, StringFileInfo* const& arValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_BGSLocalizedString_3();

    static unsigned int Hash(const BSFixedString& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiHash;
    }

    bool GetAt(const BSFixedString& arKey, StringFileInfo*& arValue) const {
        unsigned int uiHash = Hash(arKey);
        StringFileEntry* pResult = 0;
        if (pEntries) {
            StringFileEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey.pData == arKey.pData) { pResult = pEntry; break; }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pResult != 0;
        if (bFound) { arValue = pResult->pValue; return true; }
        return bFound;
    }

    void SetAt(const BSFixedString& arKey, StringFileInfo* apValue) {
        unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_BGSLocalizedString_3(pEntries, uiHash, arKey, apValue, kFunctor))
            BSTScatterTableBase_Rehash_BGSLocalizedString_3();
    }

    unsigned int uiPad0;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    StringFileEntry* pSentinel;
    void* pPad18;
    StringFileEntry* pEntries;
};

extern StringFileTable DLInfoMap_at_8;
extern const char* pDLStringsFileExtC;
extern bool bKeepDLStringBlocksLoaded_uValue_str;
extern const char string_2[1];

template<class T> __forceinline T Id(T v) { return v; }
__forceinline StringFileInfo* CreateAt(void* pMemory, const BSFixedString& arName) {
    bool bFlag = bKeepDLStringBlocksLoaded_uValue_str;
    return ::new (pMemory) StringFileInfo(arName.QString(), pDLStringsFileExtC, bFlag);
}
class BGSLocalizedStringDL {
    BGSLocalizedStrings::ScrapStringBuffer ResolveID(const TESFile& arFile) const;
public:
    unsigned int uiID;
};

// src: PC_PDB_2019 0x1401b3520
BGSLocalizedStrings::ScrapStringBuffer BGSLocalizedStringDL::ResolveID(const TESFile& arFile) const
{
    MemoryContextScope kScope(0x61);
    BGSLocalizedStrings::ScrapStringBuffer kResult;
    if (!uiID) {
        BGSLocalizedStrings::ScrapStringBuffer kEmpty(1);
        strcpy_s(kEmpty.GetString(), 1, string_2);
        kResult = static_cast<BGSLocalizedStrings::ScrapStringBuffer&&>(kEmpty);
    } else {
        BSFixedString filename(arFile.m_Filename);
        StringFileInfo* info;
        bool bFound = DLInfoMap_at_8.GetAt(filename, info);
        if (!bFound || !info) {
            void* pMemory = MemoryManager::Instance().Allocate(0x38, 0, false);
            StringFileInfo* pNew;
            DLInfoMap_at_8.SetAt(filename, pMemory ? (pNew = CreateAt(pMemory, filename)) + 0 : (pNew = 0) + 0);
            info = pNew;
        }
        if (uiID & 1) kResult = info->ResolveID(uiID); else kResult = info->ResolveID(uiID);
    }
    return kResult;
}
}   // namespace ns_BGSLocalizedStringDL_ResolveID
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1401b5780
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_PersistentStringInfo_ctor {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : unsigned { Success = 0 };
enum class SeekMode : unsigned;
struct Info;
class StreamBase {
  public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual unsigned long long DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info &) const;
    unsigned totalSize;
    long flags;
};
class Stream : public StreamBase {
  public:
    virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual ErrorCode DoRead(void *, size_t, size_t &) const = 0;
    virtual ErrorCode DoReadAt(void *, size_t, size_t, size_t &) const;
    virtual ErrorCode DoWrite(const void *, size_t, size_t &) const = 0;
    virtual ErrorCode DoSeek(long long, SeekMode, size_t &) const = 0;
    bool Open(bool eager) {
        long mode = eager ? 14 : 10;
        long before;
        do {
            before = flags;
        } while (_InterlockedCompareExchange(&flags, before | mode, before) != before);
        return DoOpen() == ErrorCode::Success;
    }
    bool Read(void *destination, size_t length, size_t &actual) {
        return !(flags & 1) && DoRead(destination, length, actual) == ErrorCode::Success && actual == length;
    }
    void Close() {
        long before;
        do {
            before = flags;
        } while (_InterlockedCompareExchange(&flags, before & ~14L, before) != before);
        DoClose();
    }
    void Release() {
        long observed = flags, previous, next;
        do {
            previous = observed;
            next = previous - 0x1000;
            observed = _InterlockedCompareExchange(&flags, next, previous);
        } while (observed != previous);
        if (!(next & 0xfffff000u))
            delete this;
    }
};
} // namespace BSResource
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSResource::Stream *stream;
    BSTSmartPointer() : stream(0) {}
    void reset() {
        BSResource::Stream *old = stream;
        if (old) {
            stream = 0;
            old->Release();
        }
    }
    ~BSTSmartPointer() {
        if (stream)
            stream->Release();
    }
};
namespace BSResource {
class Location;
ErrorCode GetOrCreateStream(const char *, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> &, bool,
                            Location *);
}

extern const char string_66[];
extern int BSsprintf(char *, size_t, const char *, ...);
extern const char *sLanguage_uValue_str, *pStringsFileDirPathC;
extern __declspec(thread) unsigned etMemContextS_2;
extern const char string_2[];
inline const BSFixedString &BSShaderDataEmptyPath() {
    static BSFixedString empty(string_2);
    return empty;
}
class BSFixedStringCS {
  public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS &);
    ~BSFixedStringCS();
    BSFixedStringCS &operator=(const BSFixedStringCS &);
    BSFixedStringCS &operator<<(const char *);
    BSStringPool::Entry *pData;
};
extern bool TagifyString_BSFixedStringCS_u_int(BSFixedStringCS &, unsigned);
extern bool bReconstructIDTags_uValue_str;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
struct StringEntry {
    unsigned key;
    BSFixedStringCS value;
    StringEntry *next;
    StringEntry(unsigned id, const BSFixedStringCS &text, StringEntry *successor)
        : key(id), value(text), next(successor) {}
};
extern StringEntry BSTScatterTableKernel_deadbeef_41;
struct StringScatterTable {
    unsigned allocatorState, capacity, freeCount, freeIndex;
    StringEntry *sentinel;
    void *allocator;
    StringEntry *entries;
    void BSTScatterTableBase_ReserveImpl_BGSLocalizedString(unsigned);
    void BSTScatterTableBase_Rehash_BGSLocalizedString();
    StringScatterTable() : capacity(0), freeCount(0), freeIndex(0), sentinel(&BSTScatterTableKernel_deadbeef_41), entries(0) {}
    static __forceinline void construct(StringEntry &entry, unsigned key, const BSFixedStringCS &value,
                                        StringEntry *next) {
        new (&entry) StringEntry(key, value, next);
    }
    static __forceinline unsigned Hash(const unsigned &key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }
    __forceinline unsigned HashToIndex(unsigned auiHashValue) const { return auiHashValue & (capacity - 1u); }
    __forceinline StringEntry *HashToEntry(StringEntry *apTable, unsigned auiHashValue) const {
        return &apTable[HashToIndex(auiHashValue)];
    }
    __forceinline bool SetAtImpl(const unsigned &aKey, const BSFixedStringCS &aValue) {
        const unsigned hashValue = Hash(aKey);
        while (!SetAt(entries, hashValue, aKey, aValue))
            BSTScatterTableBase_Rehash_BGSLocalizedString();
        return true;
    }
    __forceinline bool SetAt(StringEntry *table, unsigned hashValue, const unsigned &key,
                             const BSFixedStringCS &value) {
        if (table) {
            const unsigned mask = capacity - 1;
            StringEntry *bucket = HashToEntry(table, hashValue);
            if (!bucket->next) {
                construct(*bucket, key, value, sentinel);
                --freeCount;
                return true;
            }
            StringEntry *entry = bucket;
            do {
                if (entry->key == key) {
                    entry->value = value;
                    return true;
                }
                entry = entry->next;
            } while (entry != sentinel);
            StringEntry *freeEntry = 0;
            const unsigned available = freeCount;
            if (!available)
                return false;
            while (!freeEntry) {
                freeIndex = (freeIndex - 1) & mask;
                if (!table[freeIndex].next)
                    freeEntry = &table[freeIndex];
            }
            freeCount = available - 1;
            StringEntry *previous = HashToEntry(table, Hash(bucket->key));
            if (bucket == previous) {
                construct(*freeEntry, key, value, bucket->next);
                bucket->next = freeEntry;
            } else {
                while (previous->next != bucket)
                    previous = previous->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                previous->next = freeEntry;
                construct(*bucket, key, value, sentinel);
            }
            return true;
        }
        return false;
    }
};
namespace {
struct PersistentStringInfo {
    void *owner;
    StringScatterTable strings;
    BSFixedString fileName;
    PersistentStringInfo(const char *apFilename, const char *apStringsFileExt);
};
}
struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 97; }
    ~ScopedMemoryContext() { etMemContextS_2 = previous; }
};
struct StringDirectoryEntry {
    unsigned id, offset;
};

// src: PC_PDB_2019 0x1401b5780
PersistentStringInfo::PersistentStringInfo(const char *apFilename, const char *apStringsFileExt)
    : fileName(BSShaderDataEmptyPath()) {
    const char *language = sLanguage_uValue_str;
    ScopedMemoryContext context;
    char stem[260], path[260];
    const char *stemName = apFilename;
    const char *dot = strrchr(stemName, '.');
    if (dot) {
        size_t length = dot - apFilename;
        strncpy_s(stem, length + 1, apFilename, length);
        stem[length] = 0;
        stemName = stem;
    }
    BSsprintf(path, sizeof(path), string_66, pStringsFileDirPathC, stemName, language, apStringsFileExt);
    fileName << path;
    unsigned count = 0, size = 0;
    size_t actual = 0;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> handle;
    if (BSResource::GetOrCreateStream(path, handle, false, 0) == BSResource::ErrorCode::Success &&
        handle.stream->Open(true) && handle.stream->Read(&count, sizeof(count), actual))
        handle.stream->Read(&size, sizeof(size), actual);
    strings.BSTScatterTableBase_ReserveImpl_BGSLocalizedString(count);
    unsigned directorySize = count * unsigned(sizeof(StringDirectoryEntry));
    MemoryManager::AutoScrapBuffer directoryBuffer(directorySize, 8);
    StringDirectoryEntry *directory = static_cast<StringDirectoryEntry *>(directoryBuffer.pPtr);
    handle.stream->Read(directory, directorySize, actual);
    MemoryManager::AutoScrapBuffer textBuffer(size, 8);
    const char *text = static_cast<const char *>(textBuffer.pPtr);
    handle.stream->Read(textBuffer.pPtr, size, actual);
    handle.stream->Close();
    handle.reset();
    for (unsigned i = 0; i < count; ++i) {
        unsigned id = directory[i].id;
        unsigned offset = directory[i].offset;
        BSFixedStringCS value;
        value << (text + offset);
        if (bReconstructIDTags_uValue_str)
            TagifyString_BSFixedStringCS_u_int(value, id);
        strings.SetAtImpl(id, value);
    }
}
}   // namespace ns_PersistentStringInfo_ctor
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
