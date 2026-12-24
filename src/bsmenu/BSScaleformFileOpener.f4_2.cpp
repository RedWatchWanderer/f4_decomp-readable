// Functions of bsmenu/BSScaleformFileOpener in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <utility>

// @f4 0x142114720
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSScaleformFileOpener_OpenFileEx {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS_2;
struct ScopedMemoryContext {
    unsigned saved;
    ScopedMemoryContext(unsigned context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() { etMemContextS_2 = saved; }
};

namespace BSResource {
struct ID {
    unsigned uiFile, uiExt, uiDir;
    explicit ID(const char*);
};
class Stream;
} // namespace BSResource
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
namespace BSResource {
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamHandle;
class Stream {
  public:
    // Only destruction and the stream name are dispatched here.
    struct Dispatch {
        void (*destroy)(Stream*, unsigned);
        void* operations[14];
        bool (*DoGetName)(const Stream*, BSFixedString&);
    }* vtable;
    bool DoGetName(BSFixedString& name) const { return vtable->DoGetName(this, name); }
    unsigned uiTotalSize;
    volatile long uiFlags;
};
} // namespace BSResource
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    typedef BSResource::Stream Stream;
    Stream* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        Stream* stream = pPtr;
        if (stream) {
            long previous, next, observed = stream->uiFlags;
            do {
                previous = observed;
                next = previous - 0x1000;
                observed = _InterlockedCompareExchange(&stream->uiFlags, next, previous);
            } while (observed != previous);
            if (!(next & 0xfffff000))
                stream->vtable->destroy(stream, 1);
        }
    }
};
namespace BSResource {
class Location;
enum ErrorCode { Success, NotFound };
struct EntryBase {
    ID NameID;
    unsigned Ctrl;
    Stream* pStream;
};
class EntryDBBaseUtil {
  public:
    enum RequestAction { None, Create };
    ErrorCode DemandEntryAction(const char*, EntryBase*, StreamHandle&, RequestAction&, bool) const;
    static void PostDemandEntryAction(EntryBase*);
    static bool ReleaseEntryAction(EntryBase*);
    Location* pRootLocation;
    unsigned ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};
ErrorCode RescanFor(const char*, Location*, bool);
} // namespace BSResource

namespace ScaleformFile {
struct FileData {
    int size;
    BSFixedString name;
    unsigned char bytes[1];
    unsigned char* GetData() { return size ? bytes : 0; }
};
struct FileEntry : BSResource::EntryBase {
    FileEntry* next;
    FileData* Data;
};
struct EntryQueue {
    uint64_t lock;
    FileEntry* head;
    FileEntry** tail;
};
} // namespace ScaleformFile
using ScaleformFile::FileEntry;
// The cache passes a file entry by reference to its default callback.
extern void BSResource_REntryCache_NoOpFunctor_BSScaleformFileOpener(const FileEntry&);
// The cache and queue operate on the file specialization of the resource entry.
extern FileEntry* BSResource_REntryCache_Acquire_BSScaleformFileOpener(void*, const BSResource::ID&, void (&)(const FileEntry&));
extern void BSResource_EntryQueue_Push_BSScaleformFileOpener(ScaleformFile::EntryQueue*, FileEntry*);
// The factory receives the name argument at the address of its fixed string.
extern void ScaleformFile_DBTraits_Create(BSResource::StreamHandle&, const char*, const BSFixedString&,
                          ScaleformFile::FileData*&);

struct FileHandle;
struct FileDatabaseBase : BSResource::EntryDBBaseUtil {
    char streamingState[0x70];
    char cache[0x800];
    // This path always searches with a null name and resolves it from the stream.
    BSResource::ErrorCode DemandEntry(FileEntry*, FileHandle&, const BSFixedString&);
    // The lookup supplies the file ID and the only argument is its fixed string.
    BSResource::ErrorCode Demand(FileHandle&, const BSResource::ID&, const BSFixedString&);
};
struct FileDB {
    char header[0x100];
    FileDatabaseBase base;
    struct ReleaseQueueSet {
        ScaleformFile::EntryQueue Buckets[2];
        volatile unsigned uiStep;
        void Push(FileEntry* entry, unsigned delay) {
            delay += uiStep;
            delay &= 1;
            BSResource_EntryQueue_Push_BSScaleformFileOpener(&Buckets[delay], entry);
        }
    } ReleaseQueueData;
};
extern FileDB* BSTSingletonSDMBase_pinstanceS_357;

struct FileHandle {
    FileEntry* entry;
    FileHandle() : entry(0) {}
    FileHandle(FileHandle&& other) {
        entry = 0;
        std::swap(other.entry, entry);
    }
    __forceinline FileHandle& operator=(FileEntry* requested) {
        if (requested != entry) {
            FileEntry* old = entry;
            entry = requested;
            if (old) {
                FileDB* db = BSTSingletonSDMBase_pinstanceS_357;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(old))
                    db->ReleaseQueueData.Push(old, 1);
            }
        }
        return *this;
    }
    ~FileHandle() {
        if (entry) {
            FileDB* db = BSTSingletonSDMBase_pinstanceS_357;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry))
                db->ReleaseQueueData.Push(entry, 1);
        }
    }
};

template <int N> struct BSIntToType {
    enum { value = N };
};

// This factory overload writes the payload without a separate user flags word.
static __forceinline void CallFactoryCreate(BSResource::StreamHandle& stream, const char* path,
                                            const BSFixedString& args, FileEntry* entry, BSIntToType<0>) {
    ScaleformFile_DBTraits_Create(stream, path, args, entry->Data);
}

__forceinline BSResource::ErrorCode FileDatabaseBase::DemandEntry(FileEntry* entry, FileHandle& handle,
                                                                  const BSFixedString& args) {
    if (handle.entry == entry)
        handle = 0;
    BSResource::StreamHandle stream;
    BSResource::EntryDBBaseUtil::RequestAction action = BSResource::EntryDBBaseUtil::None;
    BSResource::ErrorCode error = DemandEntryAction(0, entry, stream, action, true);
    handle = entry;
    if (action == BSResource::EntryDBBaseUtil::Create) {
        const char* path = 0;
        BSFixedString name;
        if (stream.pPtr->DoGetName(name))
            path = name.QString();
        CallFactoryCreate(stream, path, args, entry, BSIntToType<0>());
        BSResource::EntryDBBaseUtil::PostDemandEntryAction(entry);
    }
    return error;
}

__forceinline BSResource::ErrorCode FileDatabaseBase::Demand(FileHandle& handle, const BSResource::ID& id,
                                                             const BSFixedString& args) {
    FileEntry* entry = BSResource_REntryCache_Acquire_BSScaleformFileOpener(cache, id, BSResource_REntryCache_NoOpFunctor_BSScaleformFileOpener);
    if (!entry)
        return BSResource::NotFound;
    return DemandEntry(entry, handle, args);
}

namespace Scaleform {
class Log {
  public:
    void LogError(const char* fmt, ...);
};
class String {
    size_t data;

  public:
    String(const char*);
};
struct MemoryHeap {
    struct Dispatch {
        void* operations[10];
        void* (*Alloc)(MemoryHeap*, size_t, const void*);
    }* vtable;
};
class RefCountImplCore {
    volatile long refCount;

  public:
    RefCountImplCore() : refCount(1) {}
    virtual ~RefCountImplCore();
};
// There is no intermediate file vtable write between the two base constructors.
class __declspec(novtable) File : public RefCountImplCore {};
class MemoryFile : public File {
    String path;
    unsigned char* data;
    int size, position;
    bool valid;

  public:
    __forceinline MemoryFile(int length, const char* name, unsigned char* bytes)
        : path(name), data(bytes), size(length), position(0) {
        valid = name && bytes && length > 0 ? true : false;
    }
    virtual ~MemoryFile();
};
} // namespace Scaleform
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const char string_2447[];

namespace ScaleformFile {
class MemoryFile : public Scaleform::MemoryFile {
    FileHandle file;

  public:
    static void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->vtable->Alloc(Scaleform_Memory_pGlobalHeap, size, 0); }
    __forceinline MemoryFile(FileHandle& handle)
        : Scaleform::MemoryFile(handle.entry->Data->size, handle.entry->Data->name.QString(),
                                handle.entry->Data->GetData()),
          file(std::move(handle)) {}
    virtual ~MemoryFile();
};
} // namespace ScaleformFile

class BSScaleformFileOpener {
  public:
    virtual Scaleform::File* OpenFileEx(const char*, Scaleform::Log*, int, int);
};

// src: PC_PDB_2019 0x142114720
Scaleform::File* BSScaleformFileOpener::OpenFileEx(const char* path, Scaleform::Log* log, int, int) {
    ScopedMemoryContext context(0x43);
    BSResource::ID id(path);
    FileHandle handle;
    BSFixedString args(path);
    Scaleform::File* result = 0;
    do {
        if (BSTSingletonSDMBase_pinstanceS_357->base.Demand(handle, id, args) == BSResource::Success) {
            result = new ScaleformFile::MemoryFile(handle);
            break;
        }
        if (BSResource::RescanFor(path, 0, true) != BSResource::Success) {
            if (log)
                log->LogError(string_2447, path);
            break;
        }
    } while (true);
    return result;
}
}   // namespace ns_BSScaleformFileOpener_OpenFileEx
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
