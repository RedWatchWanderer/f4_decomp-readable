// Functions of bsmain/BSStaticTriShapeDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <string.h>
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include <utility>
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x141c815d0
namespace ns_BSStaticTriShapeDB_DBTraits_Create {
struct BSTSmartPointerIntrusiveRefCount;

// Single-pointer intrusive smart pointer; only its layout is needed here.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
    // src: RTTI. Only the slot this unit calls is named; the rest keep their vtable index.
    class Stream {
    public:
        virtual ~Stream();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        // Reads up to `bytes` bytes at `offset` into `buffer`; 0 on success.
        virtual int DoReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read) const;

        // Reads unless the stream is flagged unreadable; 0 on success.
        int ReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read) const
        {
            if (flags & 1) {
                return 1;
            }
            return DoReadAt(buffer, bytes, offset, read);
        }

        uint32_t totalSize;
        uint32_t flags;   // bit 0 set: the stream cannot be read
    };
}

// src: PC_PDB_2019
class MemoryManager {
public:
    // Temporary scrap-heap allocation released when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* pData;
    };
};

// Switches the thread's memory context; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = saved; }

    uint32_t saved;
};

// Bytes per vertex: the low four bits of a vertex descriptor count dwords.
inline uint32_t GetVertexSize(uint64_t vertexDesc)
{
    return static_cast<uint32_t>((vertexDesc << 2) & 0x3c);
}

// src: PC_PDB_2019
namespace BSStaticTriShapeDB {
    struct CpuBuffer {
        unsigned char* pVertexData;
        unsigned short* pIndexData;
        CpuBuffer* pParent;
        const uint64_t uiVertexDesc;
        unsigned int RefCount;
    };

    CpuBuffer* CreateCpuBuffer(uint64_t vertexDesc, unsigned int vertexBytes, unsigned int indexBytes);

    struct DBTraits {
        struct ArgsType {
            uint64_t VertexDesc;
            unsigned int Offset;
            unsigned int VertexCount;
            unsigned int IndexCount;
            bool bCreateSRV;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& aStream, const char*,
                           const ArgsType& aArgs, CpuBuffer*& aOutStorage);
    };
}

// src: PC_PDB_2019 0x141c815d0
void BSStaticTriShapeDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& aStream,
                                          const char*, const ArgsType& aArgs, CpuBuffer*& aOutStorage)
{
    MemoryContextScope context(43);
    {
        unsigned int vertexBytes = GetVertexSize(aArgs.VertexDesc) * aArgs.VertexCount;
        unsigned int indexBytes = aArgs.IndexCount * 2;
        unsigned int totalBytes = vertexBytes + indexBytes;
        MemoryManager::AutoScrapBuffer b(totalBytes, 8);
        uint64_t read = 0;
        if (aStream.pPtr->ReadAt(b.pData, totalBytes, aArgs.Offset, read) == 0) {
            CpuBuffer* buffer = CreateCpuBuffer(aArgs.VertexDesc, vertexBytes, indexBytes);
            memcpy_s(buffer->pVertexData, vertexBytes, b.pData, vertexBytes);
            memcpy_s(buffer->pIndexData, indexBytes, static_cast<unsigned char*>(b.pData) + vertexBytes, indexBytes);
            aOutStorage = buffer;
        } else {
            aOutStorage = nullptr;
        }
    }
    context.Restore();
}
}   // namespace ns_BSStaticTriShapeDB_DBTraits_Create

// @f4 0x141c81830
namespace ns_BSStaticTriShapeDB_Register {
namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        explicit ID(const char* path);
        uint32_t uiDir;
    };

    class StreamBase
    {
    public:
        virtual ~StreamBase();

        unsigned long DecRef()
        {
            long observed = flags;
            long previous, next;
            do {
                previous = observed;
                next = previous - 0x1000;
                observed = _InterlockedCompareExchange(&flags, next, previous);
            } while (observed != previous);
            return next & 0xfffff000;
        }

        uint32_t totalSize;
        volatile long flags;
    };

    class Stream : public StreamBase {};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* previous = pPtr;
        if (previous && !previous->DecRef())
            delete previous;
    }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode { kNone };
    class LocationTraverser;
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream>&, Location*&,
                                         bool, LocationTraverser*) = 0;
    };

    void GetLocationRoot(Location*&, bool);
}

// Inferred name for the scoped thread memory context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
private:
    uint32_t previous;
};

namespace BSStaticTriShapeDB
{
    void RegisterID(const BSResource::ID&, const BSTSmartPointer<BSResource::Stream>&);

    // src: PC_PDB_2019 0x141c81830
    void Register(const char* apNameText)
    {
        MemoryContextScope context(9);
        if (apNameText && *apNameText) {
            BSTSmartPointer<BSResource::Stream> spstream;
            BSResource::Location* plocation = 0;
            BSResource::GetLocationRoot(plocation, false);
            if (plocation->DoCreateStream(apNameText, spstream, plocation, false, 0) == BSResource::kNone)
                RegisterID(BSResource::ID(apNameText), spstream);
        }
    }
}
}   // namespace ns_BSStaticTriShapeDB_Register

// @f4 0x141c81950
namespace ns_BSStaticTriShapeDB_Demand_BSStaticTriShapeDB_ShapeID_BSStaticTriShapeDB_CpuBuffer_bool {
namespace BSResource {
enum ErrorCode { Success = 0, NotExist = 1, Busy = 6, Unavailable = 8 };
struct FileID {
  unsigned uiFile, uiExt;
  FileID() : uiFile(0), uiExt(0) {}
  FileID(unsigned, unsigned);
};
struct ID : FileID {
  unsigned uiDir;
  ID() : uiDir(0) {}
  ID(unsigned directory, unsigned fileCode, unsigned extension)
      : FileID(fileCode, extension), uiDir(directory) {}
  uint64_t fileKey() const { return (static_cast<uint64_t>(uiExt) << 32) | uiFile; }
};
class Stream {
public:
  // The final release invokes the first virtual slot with the delete flag set.
  struct Dispatch {
    void (*destroy)(Stream *, unsigned);
  } *vtable;
  unsigned totalSize;
  volatile long flags;
  bool release() {
    long before, after, observed = flags;
    do {
      before = observed;
      after = before - 0x1000;
      observed = _InterlockedCompareExchange(&flags, after, before);
    } while (observed != before);
    return !(after & 0xfffff000);
  }
};
} // namespace BSResource
namespace BSStaticTriShapeDB {
struct ShapeID {
  unsigned dir, file;
};
struct CpuBuffer;
struct DBTraits {
  struct ArgsType {
    uint64_t vertexDesc;
    unsigned offset, vertexCount, indexCount;
    bool createSRV;
  };
};
namespace Index {
struct Entry {
  BSResource::ID NameID;
  unsigned BaseOffset;
  BSResource::Stream *Stream;
  uint64_t VertexDesc;
  unsigned VertexCount, IndexCount;
  Entry() : Stream(0) {}
  const Entry &operator=(const Entry &);
};
} // namespace Index
} // namespace BSStaticTriShapeDB
struct PageView {
  unsigned char payload[4088];
  unsigned pageState, countAndFlags;
  unsigned count() const { return countAndFlags & 0x7fffffff; }
  bool isLeaf() const { return (countAndFlags >> 31) != 0; }
};
struct BranchPage {
  BSResource::ID keys[204];
  PageView *children[205];
  unsigned pageState, countAndFlags;
};
struct LeafPage {
  BSStaticTriShapeDB::Index::Entry records[102];
};
struct Tree {
  void *header;
  PageView *root, *rootPage;
  unsigned state, depth;
  BSReadWriteLock lock;
};
struct ShapeIndex {
  char state[16];
  Tree tree;
};
extern ShapeIndex *BSTSingletonSDMBase_pinstanceS_344;

struct Cursor {
  struct Level {
    PageView *node;
    uint64_t page;
    Level() : node(0), page(0) {}
  };
  Level levels[3];
  unsigned positions[3], depth;
  Cursor() : depth(0) { memset(positions, 0, sizeof(positions)); }
};

struct Reader : Cursor {
  BSStaticTriShapeDB::Index::Entry entry;
  Tree &tree;
  Reader(Tree *&searchTree, PageView *&currentRoot) : tree(BSTSingletonSDMBase_pinstanceS_344->tree) {
    searchTree = &tree;
    currentRoot = levels[0].node;

    tree.lock.LockForRead();
  }
  ~Reader() {
    unsigned n = depth;
    if (n) {
      --n;
      do {
        levels[n].page = 0;
        positions[n] = 0;
      } while (n--);
    }
    tree.lock.UnlockRead();
    if (entry.Stream && entry.Stream->release())
      entry.Stream->vtable->destroy(entry.Stream, 1);
  }
};
struct ResourceEntry {
  BSResource::ID id;
  unsigned Ctrl;
  char links[16];
  BSStaticTriShapeDB::CpuBuffer *Data;
};
struct EntryQueue {
  uint64_t lock;
  ResourceEntry *head;
  ResourceEntry **tail;
};
// Push receives the address of a 24-byte queue followed by the entry pointer.
extern void BSResource_EntryQueue_Push_BGSAIWorldLocation(EntryQueue *, ResourceEntry *);
struct EntryDB {
  char state[384];
  char cache[0x240700 - 384];
  struct ReleaseQueue {
    EntryQueue Buckets[512];
    volatile unsigned uiStep;
    void Push(ResourceEntry *entry, unsigned delay) {
      delay += uiStep;
      delay &= 511;
      BSResource_EntryQueue_Push_BGSAIWorldLocation(&Buckets[delay], entry);
    }
  } releaseQueue;
};

extern EntryDB *BSTSingletonSDMBase_pinstanceS_2;
extern unsigned BSStaticTriShapeDB_ExtC_uiExt;
extern void BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB(const ResourceEntry &);
// The leaf search takes the same page address that holds the type bit.
extern bool BSBTreeFile_PGFSEDL_Search_BSStaticTriShapeDB(const PageView *, const BSResource::ID &, unsigned &);
// Acquire takes the embedded cache address and a plain initialization callback.
extern ResourceEntry *BSResource_REntryCache_Acquire_BSStaticTriShapeDB(void *, const BSResource::ID &,
                                    void (*)(const ResourceEntry &));
// The request and release calls use the same entry base at offset zero.
extern BSResource::ErrorCode BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResource_EntryBase(ResourceEntry *);
// Demand returns a word-sized action tested against one.
extern int BSResource_EntryDBBaseUtil_DemandUserCreateAction(ResourceEntry *);
// Create receives the address of the single pointer in the stream handle.
extern void BSStaticTriShapeDB_DBTraits_Create(BSResource::Stream **, const char *,
                          const BSStaticTriShapeDB::DBTraits::ArgsType &,
                          BSStaticTriShapeDB::CpuBuffer *&);
extern void BSResource_EntryDBBaseUtil_PostDemandEntryAction(ResourceEntry *);
extern BSStaticTriShapeDB::CpuBuffer *BSStaticTriShapeDB_CreateCpuBuffer_BSStaticTriShapeDB_CpuBuffer(BSStaticTriShapeDB::CpuBuffer *);
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(ResourceEntry *);

struct Handle {
  ResourceEntry *entry;
  Handle() : entry(0) {}
  ~Handle() {
    if (entry) {
      EntryDB *db = BSTSingletonSDMBase_pinstanceS_2;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->releaseQueue.Push(entry, 511);
    }
  }
};

static __forceinline BSResource::ErrorCode Request(Handle &handle, const BSResource::ID &id) {
  BSResource::ErrorCode status = BSResource::Unavailable;
  ResourceEntry *requested = BSResource_REntryCache_Acquire_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_2->cache, id, BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB);
  if (requested) {
    status = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResource_EntryBase(requested);
    handle.entry = requested;
  }
  return status;
}
namespace BSStaticTriShapeDB {

static __forceinline bool CursorGoto(const Tree &tree, Cursor &rdr, const BSResource::ID &id,
                                     PageView *currentRoot) {
  unsigned depth = 0;
  bool found = false;
  if (currentRoot != tree.root) {
    rdr.levels[0].node = tree.root;
    rdr.levels[0].page = uint64_t(tree.rootPage);
  }
  do {
    unsigned level = depth;
    const Cursor::Level &current = rdr.levels[level];
    PageView *page = current.node;
    const BranchPage *branch = page->isLeaf() ? 0 : reinterpret_cast<const BranchPage *>(page);
    if (branch) {
      unsigned lo = 0, hi = branch->countAndFlags;
      while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        const BSResource::ID &key = branch->keys[mid];
        uint64_t file = key.fileKey();
        bool sameDir = id.uiDir == key.uiDir;
        if (static_cast<unsigned char>(sameDir & (id.fileKey() == file))) {
          hi = mid;
          break;
        }
        if (static_cast<unsigned char>((sameDir & (id.fileKey() < file)) | (id.uiDir < key.uiDir)))
          hi = mid;
        else
          lo = mid + 1;
      }
      rdr.positions[depth++] = hi;
      PageView *next = branch->children[rdr.positions[level]];
      if (rdr.levels[depth].page != uint64_t(next)) {
        rdr.levels[depth].node = next;
        rdr.levels[depth].page = uint64_t(next);
      }
    } else {
      found = BSBTreeFile_PGFSEDL_Search_BSStaticTriShapeDB(current.node, id, rdr.positions[depth++]);
    }
  } while (depth < tree.depth);
  rdr.depth = depth;
  return found;
}

static __forceinline bool ReadEntry(Reader &rdr) {
  bool valid = false;
  if (rdr.depth == rdr.tree.depth) {
    unsigned last = rdr.tree.depth - 1;
    PageView *leaf = rdr.levels[last].node;
    unsigned index = rdr.positions[last];
    valid = index < leaf->count();
    if (valid)
      rdr.entry = reinterpret_cast<const LeafPage *>(leaf->payload)->records[index];
  }
  return valid;
}

// src: PC_PDB_2019 0x141c81950
BSResource::ErrorCode Demand(const ShapeID &aID, CpuBuffer *&aOutTriShape, bool abCreateSRV) {
  Tree *tree;
  PageView *currentRoot;
  Reader rdr(tree, currentRoot);
  BSResource::ID id(aID.dir, aID.file, BSStaticTriShapeDB_ExtC_uiExt);
  BSResource::ErrorCode result = BSResource::NotExist;
  bool found = CursorGoto(*tree, rdr, id, currentRoot);
  if (found && ReadEntry(rdr)) {
    Handle handle;
    result = Request(handle, id);
    if (result == BSResource::NotExist || result == BSResource::Busy) {
      DBTraits::ArgsType args;
      args.vertexDesc = rdr.entry.VertexDesc;
      args.offset = aID.file + rdr.entry.BaseOffset;
      args.vertexCount = rdr.entry.VertexCount;
      args.indexCount = rdr.entry.IndexCount;
      args.createSRV = abCreateSRV;
      if (handle.entry && BSResource_EntryDBBaseUtil_DemandUserCreateAction(handle.entry) == 1) {
        CpuBuffer *buffer;
        BSStaticTriShapeDB_DBTraits_Create(&rdr.entry.Stream, 0, args, buffer);
        handle.entry->Data = buffer;
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(handle.entry);
      }
    }
    if (handle.entry) {
      unsigned state = handle.entry->Ctrl & 0x70000000;
      if (state == 0x30000000 || state == 0x40000000) {
        aOutTriShape = BSStaticTriShapeDB_CreateCpuBuffer_BSStaticTriShapeDB_CpuBuffer(handle.entry->Data);
        result = BSResource::Success;
      }
    }
  }
  return result;
}
} // namespace BSStaticTriShapeDB
}   // namespace ns_BSStaticTriShapeDB_Demand_BSStaticTriShapeDB_ShapeID_BSStaticTriShapeDB_CpuBuffer_bool

// @f4 0x141c81d10
namespace ns_BSStaticTriShapeDB_Demand_BSStaticTriShapeDB {
namespace BSResource {
    enum ErrorCode { kNone = 0, kNotFound = 1, kBusy = 6, kInvalid = 8 };

    class Stream {
    public:
        virtual void DeleteThis(unsigned int auiFlags);
        virtual void V1();
        virtual void V2();
        virtual void V3();
        virtual void V4();
        virtual void V5();
        virtual void V6();
        virtual unsigned int DoRead(void* apBuf, uint64_t auiBytes, uint64_t auiOffset, uint64_t& aruiRead);
        void IncRef()
        {
            long iOld = iRefCount;
            long iExpected;
            long iNew;
            do {
                iExpected = iOld;
                iNew = iExpected + 0x1000;
                iOld = _InterlockedCompareExchange(&iRefCount, iNew, iExpected);
            } while (iOld != iExpected);
        }
        bool DecRef()
        {
            long iOld = iRefCount;
            long iExpected;
            long iNew;
            do {
                iExpected = iOld;
                iNew = iExpected - 0x1000;
                iOld = _InterlockedCompareExchange(&iRefCount, iNew, iExpected);
            } while (iOld != iExpected);
            return (iNew & 0xfffff000) == 0;
        }
        uint32_t uiUnknown08;
        long iRefCount;
    };

    struct FileID {
        // both halves are cleared as the one 64-bit value they are compared as
        FileID() { *reinterpret_cast<unsigned __int64*>(this) = 0; }
        FileID(unsigned int auiFile, unsigned int auiExt);
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned __int64 QFileExt() const { return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile; }
    };

    struct ID : FileID {
        ID() : uiDir(0) {}
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir) : FileID(auiFile, auiExt) { uiDir = auiDir; }
        bool operator==(const ID& arRHS) const { return (uiDir == arRHS.uiDir) & (QFileExt() == arRHS.QFileExt()); }
        bool operator<(const ID& arRHS) const { return ((QFileExt() < arRHS.QFileExt()) & (uiDir == arRHS.uiDir)) | (uiDir < arRHS.uiDir); }
        bool operator>(const ID& arRHS) const { return ((QFileExt() > arRHS.QFileExt()) & (uiDir == arRHS.uiDir)) | (uiDir > arRHS.uiDir); }
        unsigned int uiDir;
    };

    struct EntryBase {
        ID kName;
        volatile unsigned int uiCtrl;   // reference count and state, changed by other threads
        uint64_t uiUnknown10;
        uint64_t uiUnknown18;
    };

    struct EntryDBBaseUtil {
        enum RequestAction { kNoAction = 0, kUserCreate = 1 };
        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject && pObject->DecRef())
            pObject->DeleteThis(1);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* pObject;
};

namespace BSStaticTriShapeDB {
    struct ShapeID {
        unsigned int FileID;
        unsigned int Offset;
    };

    struct CpuBuffer {
        unsigned char* pVertexData;
        unsigned short* pIndexData;
        CpuBuffer* pParent;
        const unsigned __int64 uiVertexDesc;
        unsigned int RefCount;
    };

    class Index {
    public:
        struct Entry {
            BSResource::ID kID;
            unsigned int uiOffset;
            BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
            unsigned __int64 uiVertexDesc;
            unsigned int uiVertexCount;
            unsigned int uiIndexCount;
            const Entry& operator=(const Entry& arRHS);
        };
    };

    struct DBTraits {
        struct ArgsType {
            unsigned __int64 uiVertexDesc;
            unsigned int uiOffset;
            unsigned int uiVertexCount;
            unsigned int uiIndexCount;
            bool bCreateSRV;
        };
        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, const char* apName, const ArgsType& arArgs, CpuBuffer*& arpOut);
    };

    CpuBuffer* CreateCpuBuffer(unsigned __int64 auiVertexDesc, unsigned int auiVertexBytes, unsigned int auiIndexBytes);
    CpuBuffer* CreateCpuBuffer(CpuBuffer* apParent);

    struct TriShapeEntry : BSResource::EntryBase {
        CpuBuffer* pData;
    };

    BSResource::ErrorCode Demand(const ShapeID& aID, CpuBuffer*& aOutTriShape, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount, bool abCreateSRV);
}

namespace BSBTreeFile {
    template <class Key, unsigned int PAGE_SIZE>
    struct PageBasics {
        struct InteriorNode {
            Key kKeys[204];
            unsigned __int64 pChildren[204];
            unsigned int uiUnknownFF0;
            unsigned int uiUnknownFF4;
            unsigned int uiUnknownFF8;
            unsigned int uiCount;
        };
    };

    template <class Entry, class Key, unsigned int PAGE_SIZE>
    struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
        struct LeafNode {
            Entry kEntries[102];
            unsigned int uiUnknownFF0;
            unsigned int uiUnknownFF4;
            unsigned int uiUnknownFF8;
            unsigned int uiCount;
        };

        static bool Search(const LeafNode* apLeaf, const Key& arID, unsigned int& aruiPos);
    };
}

namespace BSStaticTriShapeDB {
    typedef BSBTreeFile::PGFSEDL<Index::Entry, BSResource::ID, 4096> IndexTraits;
    typedef IndexTraits::InteriorNode InteriorNode;
    typedef IndexTraits::LeafNode LeafNode;

    struct Page {
        Page() : pNode(0), uiPageID(0) {}
        InteriorNode* pNode;
        unsigned __int64 uiPageID;
    };

    struct Cursor {
        Cursor() : uiDepth(0)
        {
            memset(uiPos, 0, sizeof(uiPos));
        }
        Page kPages[3];
        unsigned int uiPos[3];
        unsigned int uiDepth;
    };

    struct Tree {
        void* pPager;
        InteriorNode* pRoot;
        unsigned __int64 uiRootPageID;
        unsigned int uiUnknown18;
        unsigned int uiDepth;
        bool CursorGetEntry(const Cursor& arCursor, Index::Entry& arOut) const
        {
            if (arCursor.uiDepth != uiDepth)
                return false;
            LeafNode* pLeaf = reinterpret_cast<LeafNode*>(arCursor.kPages[uiDepth - 1].pNode);
            unsigned int uiIndex = arCursor.uiPos[uiDepth - 1];
            bool bValid = uiIndex < (pLeaf->uiCount & 0x7fffffff);
            if (bValid)
                arOut = pLeaf->kEntries[uiIndex];
            return bValid;
        }
        BSReadWriteLock kLock;
    };

    struct Manager {
        uint64_t uiUnknown00;
        uint64_t uiUnknown08;
        Tree kTree;
    };
}

extern BSStaticTriShapeDB::Manager* BSTSingletonSDMBase_pinstanceS_344;

namespace BSStaticTriShapeDB {
    struct Reader {
        Reader() : pTree(&BSTSingletonSDMBase_pinstanceS_344->kTree) { pTree->kLock.LockForRead(); }
        ~Reader()
        {
            if (kCursor.uiDepth) {
                unsigned int i = kCursor.uiDepth - 1;
                do {
                    kCursor.kPages[i].uiPageID = 0;
                    kCursor.uiPos[i] = 0;
                } while (i-- != 0);
            }
            pTree->kLock.UnlockRead();
        }

        bool ReadCurrent()
        {
            return pTree->CursorGetEntry(kCursor, kEntry);
        }
        Cursor kCursor;
        Index::Entry kEntry;
        Tree* pTree;
    };
}

struct EntryQueue {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
};

void BSResource_EntryQueue_Push_BGSAIWorldLocation(EntryQueue* apQueue, BSStaticTriShapeDB::TriShapeEntry* apEntry);

template <unsigned int N>
struct ReleaseQueueRing {
    EntryQueue kQueues[N];
    unsigned int uiHead;

    void Push(BSStaticTriShapeDB::TriShapeEntry* apEntry)
    {
        unsigned int uiIdx = uiHead;
        unsigned int uiMask = N - 1;
        if (uiMask)
            uiIdx += uiMask;
        BSResource_EntryQueue_Push_BGSAIWorldLocation(&kQueues[uiIdx & uiMask], apEntry);
    }
};

struct REntryCache {
    BSStaticTriShapeDB::TriShapeEntry* pSlots[0x480b0];
};

struct EntryDB {
    EntryQueue kPendingQueues[16];
    REntryCache kCache;
    ReleaseQueueRing<512> kReleaseRing;
};

extern unsigned int BSStaticTriShapeDB_ExtC_uiExt;
extern EntryDB* BSTSingletonSDMBase_pinstanceS_2;
extern uint8_t BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB_address;

BSStaticTriShapeDB::TriShapeEntry* BSResource_REntryCache_Acquire_BSStaticTriShapeDB(REntryCache* apCache, const BSResource::ID& arID, const void* apfnInit);

inline void ReleaseEntry(EntryDB* apDB, BSStaticTriShapeDB::TriShapeEntry* apEntry)
{
    if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        apDB->kReleaseRing.Push(apEntry);
}

struct RHandle {
    RHandle() : pEntry(0) {}
    ~RHandle()
    {
        if (pEntry)
            ReleaseEntry(BSTSingletonSDMBase_pinstanceS_2, pEntry);
    }
    BSStaticTriShapeDB::TriShapeEntry* pEntry;
};

inline BSResource::ErrorCode RequestEntry(const BSResource::ID& arID, BSStaticTriShapeDB::TriShapeEntry*& arpEntry)
{
    BSResource::ErrorCode eResult = BSResource::kInvalid;
    BSStaticTriShapeDB::TriShapeEntry* pFound = BSResource_REntryCache_Acquire_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_2->kCache, arID, &BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB_address);
    if (pFound) {
        eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pFound);
        arpEntry = pFound;
    }
    return eResult;
}

// src: PC_PDB_2019 0x141c81d10
BSResource::ErrorCode BSStaticTriShapeDB::Demand(const ShapeID& aID, CpuBuffer*& aOutTriShape, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount, bool abCreateSRV)
{
    Reader rdr;
    BSResource::ID id(aID.Offset, BSStaticTriShapeDB_ExtC_uiExt, aID.FileID);
    RHandle kHandle;
    BSResource::ErrorCode eResult = RequestEntry(id, kHandle.pEntry);
    TriShapeEntry* pEntry = kHandle.pEntry;

    if (eResult == BSResource::kNotFound || eResult == BSResource::kBusy) {
        Tree* pTree = rdr.pTree;
        unsigned int uiLevel = 0;
        bool bFound = false;
        if (rdr.kCursor.kPages[0].pNode != pTree->pRoot) {
            rdr.kCursor.kPages[0].pNode = pTree->pRoot;
            rdr.kCursor.kPages[0].uiPageID = pTree->uiRootPageID;
        }
        do {
            InteriorNode* pNode = rdr.kCursor.kPages[uiLevel].pNode;
            const unsigned __int64 uiIdx = uiLevel;
            InteriorNode* pInterior = (pNode->uiCount & 0x80000000) ? 0 : pNode;
            if (pInterior) {
                unsigned int uiLow = 0;
                unsigned int uiHigh = pInterior->uiCount;
                if (uiHigh) {
                    do {
                        unsigned int uiMid = (uiLow + uiHigh) >> 1;
                        const BSResource::ID& kKey = pInterior->kKeys[uiMid];
                        if (id == kKey) {
                            uiHigh = uiMid;
                            break;
                        }
                        if (id < kKey)
                            uiHigh = uiMid;
                        else
                            uiLow = uiMid + 1;
                    } while (uiLow < uiHigh);
                }
                rdr.kCursor.uiPos[uiIdx] = uiHigh;
                ++uiLevel;
                unsigned __int64 uiChild = pInterior->pChildren[uiHigh];
                if (rdr.kCursor.kPages[uiLevel].uiPageID != uiChild) {
                    rdr.kCursor.kPages[uiLevel].pNode = reinterpret_cast<InteriorNode*>(uiChild);
                    rdr.kCursor.kPages[uiLevel].uiPageID = uiChild;
                }
            } else {
                const LeafNode* pLeaf = reinterpret_cast<const LeafNode*>(pNode);
                bFound = IndexTraits::Search(pLeaf, id, rdr.kCursor.uiPos[uiIdx]);
                ++uiLevel;
            }
        } while (uiLevel < pTree->uiDepth);
        rdr.kCursor.uiDepth = uiLevel;

        if (bFound && rdr.ReadCurrent()) {
            DBTraits::ArgsType args;
            args.uiVertexDesc = rdr.kEntry.uiVertexDesc;
            args.uiOffset = aID.Offset + rdr.kEntry.uiOffset;
            args.uiVertexCount = rdr.kEntry.uiVertexCount;
            args.uiIndexCount = rdr.kEntry.uiIndexCount;
            args.bCreateSRV = abCreateSRV;
            if (pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction(pEntry) == BSResource::EntryDBBaseUtil::kUserCreate) {
                CpuBuffer* pBuffer;
                DBTraits::Create(rdr.kEntry.spStream, 0, args, pBuffer);
                pEntry->pData = pBuffer;
                BSResource::EntryDBBaseUtil::PostDemandEntryAction(pEntry);
            }
        } else {
            if (pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction(pEntry) == BSResource::EntryDBBaseUtil::kUserCreate) {
                unsigned int uiVertexBytes = static_cast<unsigned int>((aVertexDesc << 2) & 0x3c) * aVertexCount;
                unsigned int uiIndexBytes = aIndexCount * 2;
                CpuBuffer* pBuffer = CreateCpuBuffer(aVertexDesc, uiVertexBytes, uiIndexBytes);
                memset(pBuffer->pVertexData, 0, uiVertexBytes);
                memset(pBuffer->pIndexData, 0, uiIndexBytes);
                pEntry->pData = pBuffer;
                BSResource::EntryDBBaseUtil::PostDemandEntryAction(pEntry);
            }
        }
    }

    if (pEntry) {
        unsigned int uiState = pEntry->uiCtrl & 0x70000000;
        if (uiState == 0x30000000 || uiState == 0x40000000) {
            aOutTriShape = CreateCpuBuffer(pEntry->pData);
            eResult = BSResource::kNone;
        }
    }
    return eResult;
}

template <class T, class RefCountPolicy>
const BSTSmartPointer<T, RefCountPolicy>& BSTSmartPointer<T, RefCountPolicy>::operator=(const BSTSmartPointer& arRHS)
{
    T* pNew = arRHS.pObject;
    T* pOld = pObject;
    if (pNew != pOld) {
        if (pNew)
            pNew->IncRef();
        pObject = pNew;
        if (pOld && pOld->DecRef())
            pOld->DeleteThis(1);
    }
    return *this;
}

template <class Entry, class Key, unsigned int PAGE_SIZE>
bool BSBTreeFile::PGFSEDL<Entry, Key, PAGE_SIZE>::Search(const LeafNode* apLeaf, const Key& arID, unsigned int& aruiPos)
{
    unsigned int uiCount = apLeaf->uiCount & 0x7fffffff;
    unsigned int uiLow = 0;
    unsigned int uiHigh = uiCount;
    while (uiLow < uiHigh) {
        unsigned int uiMid = (uiLow + uiHigh) >> 1;
        if (arID > apLeaf->kEntries[uiMid].kID)
            uiLow = uiMid + 1;
        else
            uiHigh = uiMid;
    }
    aruiPos = uiHigh;
    return uiHigh < uiCount && apLeaf->kEntries[uiHigh].kID == arID;
}

const BSStaticTriShapeDB::Index::Entry& BSStaticTriShapeDB::Index::Entry::operator=(const Entry& arRHS)
{
    kID.uiDir = arRHS.kID.uiDir;
    unsigned __int64 q = arRHS.kID.QFileExt();
    kID.uiFile = static_cast<unsigned int>(q);
    kID.uiExt = static_cast<unsigned int>(q >> 32);
    spStream = arRHS.spStream;
    uiOffset = arRHS.uiOffset;
    uiVertexDesc = arRHS.uiVertexDesc;
    uiVertexCount = arRHS.uiVertexCount;
    uiIndexCount = arRHS.uiIndexCount;
    return *this;
}

__declspec(thread) unsigned int g_uiMemCtx;

void BSStaticTriShapeDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, const char* apName, const ArgsType& arArgs, CpuBuffer*& arpOut)
{
    (void)apName;
    unsigned int uiOldCtx = g_uiMemCtx;
    g_uiMemCtx = 0x2b;
    unsigned int uiVertexBytes = static_cast<unsigned int>((arArgs.uiVertexDesc << 2) & 0x3c) * arArgs.uiVertexCount;
    unsigned int uiIndexBytes = arArgs.uiIndexCount * 2;
    unsigned int uiTotal = uiVertexBytes + uiIndexBytes;
    MemoryManager::AutoScrapBuffer kBuf(uiTotal, 8);
    BSResource::Stream* pStream = arStream.pObject;
    uint64_t uiRead = 0;
    if ((pStream->iRefCount & 1) == 0 && pStream->DoRead(kBuf.pPtr, uiTotal, arArgs.uiOffset, uiRead) == 0) {
        CpuBuffer* pOut = CreateCpuBuffer(arArgs.uiVertexDesc, uiVertexBytes, uiIndexBytes);
        memcpy_s(pOut->pVertexData, uiVertexBytes, kBuf.pPtr, uiVertexBytes);
        memcpy_s(pOut->pIndexData, uiIndexBytes, static_cast<unsigned char*>(kBuf.pPtr) + uiVertexBytes, uiIndexBytes);
        arpOut = pOut;
    } else {
        arpOut = 0;
    }
    g_uiMemCtx = uiOldCtx;
}
}   // namespace ns_BSStaticTriShapeDB_Demand_BSStaticTriShapeDB

// @f4 0x141c82f00
namespace ns_BSStaticTriShapeDB_Builder_ctor_BSResource_ID_BSSystemFile_bool {
// src: PC_PDB_2019 0x141c82f00

namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
    FileID() : uiFile(0), uiExt(0) {}
    FileID(const FileID& a) : uiFile(a.uiFile), uiExt(a.uiExt) {}
};
struct ID : public FileID {
    uint32_t uiDir;
    ID() : FileID(), uiDir(0) {}
    ID(const ID& a) : FileID(a), uiDir(a.uiDir) {}
};
}

class BSSystemFile {
public:
    enum ErrorCode { kErrNone = 0 };
    ErrorCode Read(void* apBuf, uint64_t auiBytes, uint64_t& aruiRead) {
        ErrorCode e = DoRead(apBuf, auiBytes, aruiRead);
        uiFlags = (uiFlags & 0x80000000u) | static_cast<uint32_t>(e);
        return e;
    }
    bool IsGood() const { return (uiFlags & 0x3fffffffu) == 0; }
private:
    ErrorCode DoRead(void* apBuf, uint64_t auiBytes, uint64_t& aruiRead) const;
public:
    uint32_t uiFlags;
};

namespace BSSHA1 {
class Value {
public:
    Value() {
        memset(cHash, 0, sizeof(cHash));
    }
    Value(const void* apData, uint64_t auiSize);
    Value& operator=(const Value& arOther) {
        memcpy_s(cHash, sizeof(cHash), arOther.cHash, sizeof(cHash));
        return *this;
    }
    uint8_t cHash[0x14];
};
}

struct BSTObjectArenaHeapAlloc {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMem) const;
};

template <class T, class Alloc, uint32_t PageSize>
class BSTObjectArena : public Alloc {
public:
    BSTObjectArena()
        : pHead(0), ppTailNext(&pHead), pCurPage(0), pFreePages(0), pNextFree(0), pFirst(0), uiCount(0) {}
    void* pHead;
    void** ppTailNext;
    void* pCurPage;
    void* pFreePages;
    T* pNextFree;
    T* pFirst;
    uint32_t uiCount;
};

template <class Key, class Value, class Entry, class Alloc, uint32_t PageSize, uint32_t Mode>
class BSTBTreePolicy : public Alloc {
public:
    struct Node {
        Entry kEntries[20];
        Node* pChildren[21];
        uint32_t uiNumEntries;
        uint8_t cPad[0x34];
    };

    struct EntryAccum {
        Entry kEntry;
        Node* pRight;
        EntryAccum() : kEntry(), pRight(0) {}
    };

    struct ExtractValueFunctor {
        Value* pOut;
        explicit ExtractValueFunctor(Value* apOut) : pOut(apOut) {}
    };

    struct NoOpFunctor {};

    template <class F>
    struct PreviousValueInvokedDetect {
        F* pInner;
        uint32_t uiDelta;
        explicit PreviousValueInvokedDetect(F* apInner) : pInner(apInner), uiDelta(1) {}
    };

private:
    template <class F>
    static bool Search(const Node* apNode, const Key& arKey, F& arFunc);

    template <class F>
    bool InsertEntry(Node* apNode, uint32_t& aruiSplit, EntryAccum& arAccum, const Key& arKey, const Value& arVal, F& arFunc, bool abReplace);

public:
    BSTBTreePolicy() : uiCount(0), uiCapacity(20), pRoot(0), pFreeNodes(0) {
        Node* pNew = static_cast<Node*>(Alloc::Allocate(sizeof(Node)));
        pNew->uiNumEntries = 0;
        pNew->pChildren[0] = 0;
        pRoot = pNew;
    }

    bool FindImpl(const Key& arKey, Value& arOut) const {
        ExtractValueFunctor kFunc(&arOut);
        bool bRes = false;
        if (pRoot) {
            bRes = Search(pRoot, arKey, kFunc);
        }
        return bRes;
    }

    bool Find(const Key& arKey, Value& arOut) const {
        return FindImpl(arKey, arOut);
    }

    Node* AllocNode() {
        Node* pNew;
        if (pFreeNodes) {
            pNew = pFreeNodes;
            pFreeNodes = pFreeNodes->pChildren[0];
        } else {
            pNew = static_cast<Node*>(Alloc::Allocate(sizeof(Node)));
            uiCapacity += 20;
        }
        return pNew;
    }

    Node* NewNode() {
        Node* pNew = AllocNode();
        pNew->pChildren[0] = 0;
        pNew->uiNumEntries = 0;
        return pNew;
    }

    template <class F>
    __forceinline void InsertEntryAtRoot(Node*& arpRoot, const Key& arKey, const Value& arVal, F& arFunc, bool abReplace) {
        Node* pOldRoot = arpRoot;
        EntryAccum kAccum;
        uint32_t uiSplit = 0;
        PreviousValueInvokedDetect<F> kDetect(&arFunc);
        InsertEntry(pOldRoot, uiSplit, kAccum, arKey, arVal, kDetect, abReplace);
        if (uiSplit != 0) {
            Node* pNewRoot = NewNode();
            pNewRoot->uiNumEntries = 1;
            pNewRoot->pChildren[0] = pOldRoot;
            pNewRoot->kEntries[0] = kAccum.kEntry;
            pNewRoot->pChildren[1] = kAccum.pRight;
            arpRoot = pNewRoot;
        }
        uiCount += kDetect.uiDelta;
    }

    template <class F>
    __forceinline void InsertEntryAtRoot(const Key& arKey, const Value& arVal, F& arFunc, bool abReplace) {
        if (!pRoot) {
            Node* pNew = AllocNode();
            pNew->uiNumEntries = 0;
            pRoot = pNew;
            pNew->pChildren[0] = 0;
        }
        InsertEntryAtRoot(pRoot, arKey, arVal, arFunc, abReplace);
    }

    __forceinline void Insert(const Key& arKey, const Value& arVal, bool abReplace = false) {
        NoOpFunctor kNoOp;
        InsertEntryAtRoot(arKey, arVal, kNoOp, abReplace);
    }

    uint32_t uiCount;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeNodes;
};

namespace BSStaticTriShapeDB {
class Builder {
public:
    struct FileRecord {
        uint32_t uiField0;
        uint32_t uiField4;
        uint32_t uiField8;
        uint32_t uiNumVerts;
        uint32_t uiNumIndices;
    };

    struct DataListElem {
        DataListElem* pNext;
        FileRecord kRec;
        uint32_t uiField1C;
        uint32_t uiDataSize;
    };

    struct DataList {
        DataListElem* pHead;
        uint32_t uiCount;
        DataList() : pHead(0), uiCount(0) {}
        DataList& operator=(const DataList& arOther) {
            pHead = arOther.pHead;
            uiCount = arOther.uiCount;
            return *this;
        }
    };

    struct BTEntry {
        BSSHA1::Value kKey;
        DataList kVal;
        BTEntry() : kKey(), kVal() {}
    };

    struct FileHeader {
        uint32_t uiMagic;
        uint32_t uiCount;
    };

    virtual ~Builder();
    Builder(const BSResource::ID& arID, BSSystemFile&& arFile, bool abFlag);

    BSTObjectArena<DataListElem*, BSTObjectArenaHeapAlloc, 1024> kArena; // 0x08
    uint64_t pad_0040;                                                 // 0x40
    BSTBTreePolicy<BSSHA1::Value, DataList, BTEntry, BSTObjectArenaHeapAlloc, 1024, 0> kTree; // 0x48
    BSResource::ID kID;                                                // 0x60
    uint64_t uiTotalBytes;                                             // 0x70
    uint32_t uiUniqueBytes;                                            // 0x78
    uint32_t uiUniqueCount;                                            // 0x7c
    uint32_t uiTotalCount;                                             // 0x80
    uint32_t uiDataBytes;                                              // 0x84
    bool bFlag88;                                                      // 0x88
    bool bFlag89;                                                      // 0x89
};

Builder::Builder(const BSResource::ID& arID, BSSystemFile&& arFile, bool abFlag)
    : kArena()
    , kTree()
    , kID(arID)
    , uiTotalBytes(0)
    , uiUniqueBytes(0)
    , uiUniqueCount(0)
    , uiTotalCount(0)
    , uiDataBytes(0)
    , bFlag88(abFlag)
    , bFlag89(true)
{
    uint64_t uiBytesRead = 0;
    if (!arFile.IsGood()) {
        return;
    }

    FileHeader kHeader;
    if (arFile.Read(&kHeader, sizeof(kHeader), uiBytesRead) != BSSystemFile::kErrNone) {
        return;
    }
    if (kHeader.uiMagic != 0x67737062u) {
        return;
    }

    DataListElem* pListHead = 0;
    DataListElem** ppListTail = &pListHead;

    uint32_t uiBatchMax = (kHeader.uiCount > 0x4000u) ? 0x4000u : kHeader.uiCount;

    MemoryManager::AutoScrapBuffer kBuf(static_cast<uint64_t>(uiBatchMax) * sizeof(FileRecord), 8);
    uint32_t uiRem = kHeader.uiCount;
    uint32_t uiBatch = (uiRem < uiBatchMax) ? uiRem : uiBatchMax;
    while (uiRem != 0) {
        if (!arFile.IsGood()) {
            break;
        }
        if (arFile.Read(kBuf.pPtr, static_cast<uint64_t>(uiBatch) * sizeof(FileRecord), uiBytesRead) == BSSystemFile::kErrNone) {
            FileRecord* pRecs = static_cast<FileRecord*>(kBuf.pPtr);
            for (uint32_t i = 0; i < uiBatch; ++i) {
                uint32_t uiDataSize = pRecs[i].uiNumIndices * 2u;
                uiDataSize += pRecs[i].uiNumVerts * static_cast<uint32_t>((static_cast<uint64_t>(pRecs[i].uiField4) << 2) & 0x3cull);
                DataListElem* pElem = static_cast<DataListElem*>(MemoryManager::Instance().Allocate(static_cast<uint64_t>(uiDataSize) + 0x28, 0, false));
                pElem->pNext = 0;
                pElem->kRec = pRecs[i];
                pElem->uiField1C = pRecs[0].uiField0;
                pElem->uiDataSize = uiDataSize;
                *ppListTail = pElem;
                ppListTail = &pElem->pNext;
            }
        }
        uiRem -= uiBatch;
        uiBatch = (uiRem < uiBatchMax) ? uiRem : uiBatchMax;
    }

    if (arFile.IsGood()) {
        for (DataListElem* pElem = pListHead; pListHead != 0; pElem = pListHead) {
            if (arFile.Read(pElem + 1, pElem->uiDataSize, uiBytesRead) != BSSystemFile::kErrNone) {
                break;
            }
            BSSHA1::Value kHash(pElem + 1, pElem->uiDataSize);
            pListHead = pElem->pNext;
            DataList kList;
            kTree.Find(kHash, kList);
            pElem->pNext = kList.pHead;
            kList.pHead = pElem;
            kTree.Insert(kHash, kList, false);
            ++uiTotalCount;
            uiUniqueBytes += pElem->uiDataSize;
            uiDataBytes += pElem->uiDataSize;
            ++uiUniqueCount;
            uiTotalBytes += pElem->uiDataSize;
        }
    }
}
}
}   // namespace ns_BSStaticTriShapeDB_Builder_ctor_BSResource_ID_BSSystemFile_bool

// @f4 0x141c83410
namespace ns_BSStaticTriShapeDB_Builder_AddShape_BSGraphics_TriShape_u_int_u_int_BSStaticTriShapeDB_ShapeID {
// Copies a shape's vertex and index data into a scratch buffer (from the GPU buffers' CPU copies when they match,
// otherwise through the renderer) and adds the packed data to the database.

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 aSize, unsigned __int64 aAlignment);
        ~AutoScrapBuffer();

        void* pData;
    };
};

namespace BSGraphics
{
    struct VertexBuffer
    {
        void* pUnk00;
        void* pData;            // 0x08
        char pad10[0x24];
        unsigned int uiSize;    // 0x34
    };

    struct IndexBuffer
    {
        void* pUnk00;
        void* pData;            // 0x08
        char pad10[0x24];
        unsigned int uiSize;    // 0x34
    };

    struct VertexDesc
    {
        static unsigned int GetSize(unsigned __int64 auiDesc) { return static_cast<unsigned int>((auiDesc << 2) & 0x3c); }
    };

    struct TriShape
    {
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class TriShapeDataAccess
    {
    public:
        const void* GetIndexData() const
        {
            if (pCombined)
                return pVertexData + uiIndexOffset;
            return pIndexData;
        }

        void* pCombined;        // 0x00
        char pad08[0x18];
        unsigned int uiIndexOffset;   // 0x20
        char* pVertexData;      // 0x28
        const void* pIndexData; // 0x30
    };

    class Renderer
    {
    public:

        TriShapeDataAccess* GetTriShapeDataAccess(TriShape* apShape, bool abRead);   // GetDynamicTriShapeStaticDataAccess
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* apAccess);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;   // the renderer

namespace BSStaticTriShapeDB
{
    struct ShapeID
    {
        unsigned int FileID;
        unsigned int Offset;
    };

    class Builder
    {
    public:
        bool AddShape(BSGraphics::TriShape* apShape, unsigned int aTotalVertexes, unsigned int aTotalIndexes,
                      ShapeID& aOutID);

    private:
        bool AddShape(unsigned __int64 aVertexDesc, void* apData, unsigned int aSize, unsigned int aTotalVertexes,
                      unsigned int aTotalIndexes, ShapeID& aOutID);
    };
}

// src: PC_PDB_2019 0x141c83410
bool BSStaticTriShapeDB::Builder::AddShape(BSGraphics::TriShape* apShape, unsigned int aTotalVertexes,
                                           unsigned int aTotalIndexes, BSStaticTriShapeDB::ShapeID& aOutID)
{
    unsigned int uiVertexBytes = BSGraphics::VertexDesc::GetSize(apShape->uiVertexDesc) * aTotalVertexes;
    unsigned int uiIndexBytes = aTotalIndexes * 2;
    unsigned int uiTotalBytes = uiVertexBytes + uiIndexBytes;
    MemoryManager::AutoScrapBuffer buff(uiTotalBytes, 8);
    char* pData = static_cast<char*>(buff.pData);

    if (apShape->pVB && apShape->pVB->pData && apShape->pVB->uiSize == uiVertexBytes
        && apShape->pIB && apShape->pIB->pData && apShape->pIB->uiSize == uiIndexBytes)
    {
        memcpy_s(pData, uiVertexBytes, apShape->pVB->pData, uiVertexBytes);
        memcpy_s(pData + uiVertexBytes, uiIndexBytes, apShape->pIB->pData, uiIndexBytes);
    }
    else
    {
        BSGraphics::TriShapeDataAccess* pAccess = BSGraphics_gRenderer.GetTriShapeDataAccess(apShape, true);
        memcpy_s(pData, uiVertexBytes, pAccess->pVertexData, uiVertexBytes);
        memcpy_s(pData + uiVertexBytes, uiIndexBytes, pAccess->GetIndexData(), uiIndexBytes);
        BSGraphics_gRenderer.ReleaseTriShapeDataAccess(pAccess);
    }

    return AddShape(apShape->uiVertexDesc, pData, uiTotalBytes, aTotalVertexes, aTotalIndexes, aOutID);
}
}   // namespace ns_BSStaticTriShapeDB_Builder_AddShape_BSGraphics_TriShape_u_int_u_int_BSStaticTriShapeDB_ShapeID

// @f4 0x141c83970
namespace ns_BSStaticTriShapeDB_RegisterID {
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};
namespace BSResource {
    struct FileID { unsigned uiFile, uiExt; };
    struct ID : FileID { unsigned uiDir; };
    struct Info;
    enum ErrorCode { kNone, kUnsupported = 8 };
    class StreamBase {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen();
        virtual void DoClose();
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info&);
        unsigned uiTotalSize;
        long uiFlags;
        ErrorCode Open() {
            long expected;
            do {
                expected = uiFlags;
            } while (_InterlockedCompareExchange(&uiFlags, expected | 8, expected) != expected);
            return DoOpen();
        }
        void IncRef() {
            long current = uiFlags, expected;
            do {
                expected = current;
                current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
            } while (current != expected);
        }
        __forceinline void DecRef() {
            long current = uiFlags, expected, next;
            do {
                expected = current;
                next = expected - 0x1000;
                current = _InterlockedCompareExchange(&uiFlags, next, expected);
            } while (current != expected);
            if (!(next & 0xfffff000)) delete this;
        }
    };
    typedef unsigned __int64 FilePosition;
    class Stream : public StreamBase {
    public:
        virtual void DoClone(BSTSmartPointer<Stream>&) const;
        virtual ErrorCode DoRead(void*, FilePosition, FilePosition&) const;
        virtual ErrorCode DoReadAt(void*, FilePosition, FilePosition, FilePosition&) const;
        ErrorCode ReadAt(void* buffer, FilePosition size, FilePosition pos, FilePosition& read) const {
            return (uiFlags & 1) ? kUnsupported : DoReadAt(buffer, size, pos, read);
        }
    };
}
extern void* ourMalloc(size_t);
extern void ourFree(void*);
extern unsigned BSStaticTriShapeDB_ExtC_uiExt, CExtC_uiExt;
namespace BSStaticTriShapeDB {
    using BSResource::Stream;
    typedef BSTSmartPointer<Stream> StreamPtr;
    typedef BSResource::FilePosition FilePosition;
    struct CsgPageEntry { unsigned offset, size; };
    class CsgStream : public Stream {
    public:
        char CacheProt[40];
        unsigned EntryCount, TableSize;
        char* pMemoryRoot;
        char PageCache[64];
        StreamPtr Source;
        CsgPageEntry* pEntries;
        FilePosition CurrentOffset;
        CsgStream(const StreamPtr&, CsgPageEntry*&&, unsigned);
    };
    struct PsgHeader { unsigned signature, count; };
    struct CsgHeader { unsigned signature, count, pageCount; };
    struct PsgRegistrationCaptures {
        FilePosition& pos;
        FilePosition& read;
        const StreamPtr& stream;
        const BSResource::ID& id;
    };
    // Both calls pass the captured state as the first argument of the registration operator.
    extern void lambda_d4be7055_operator_call(const PsgRegistrationCaptures*, unsigned, unsigned, const StreamPtr&);

// src: PC_PDB_2019 0x141c83970
void RegisterID(const BSResource::ID& aID, const StreamPtr& aStream) {
    if (aStream->Open() != BSResource::kNone) return;
    FilePosition pos = 0, read = 0;
    PsgRegistrationCaptures registerPsgEntries = {pos, read, aStream, aID};
    if (aID.uiExt == BSStaticTriShapeDB_ExtC_uiExt) {
        PsgHeader hdr;
        if (aStream->ReadAt(&hdr, sizeof(hdr), pos, read) == BSResource::kNone && hdr.signature == 'gspb') {
            pos += read;
            lambda_d4be7055_operator_call(&registerPsgEntries, hdr.count, sizeof(hdr) + 20 * hdr.count, aStream);
        }
    } else if (aID.uiExt == CExtC_uiExt) {
        CsgHeader hdr;
        if (aStream->ReadAt(&hdr, sizeof(hdr), pos, read) != BSResource::kNone || hdr.signature != 'gscb') return;
        pos += read;
        CsgPageEntry* pentries;
        CsgPageEntry* pageData = static_cast<CsgPageEntry*>(ourMalloc(sizeof(CsgPageEntry) * hdr.pageCount));
        Stream* stream = aStream.pPtr;
        FilePosition tableSize = sizeof(CsgPageEntry) * hdr.pageCount;
        BSResource::ErrorCode status;
        CsgPageEntry* cleanup;
        // Q14: Bind the page table and its cleanup pointer in each arm of the access check.
        if (!(stream->uiFlags & 1)) {
            cleanup = pentries = pageData;
            status = stream->DoReadAt(pentries, tableSize, pos, read);
        } else {
            cleanup = pentries = pageData;
            status = BSResource::kUnsupported;
        }
        if (status != BSResource::kNone) {
            ourFree(cleanup);
            return;
        }
        pos += read;
        Stream* source = new CsgStream(aStream, std::move(pentries), hdr.pageCount);
        StreamPtr csgSource = {source};
        if (source) source->IncRef();
        lambda_d4be7055_operator_call(&registerPsgEntries, hdr.count, 0, csgSource);
        if (source) source->DecRef();
    }
}
}
}   // namespace ns_BSStaticTriShapeDB_RegisterID

// @f4 0x141c87b40
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSStaticTriShapeDB {
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

namespace BSStaticTriShapeDB {
    struct CpuBuffer;
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> TriShapeDB;
typedef BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, TriShapeDB>::CArgs> CpuBufferEntry;

namespace BSResource {
    template <> class EntryDB<BSStaticTriShapeDB::DBTraits> {
    public:
        uint8_t unk000[0x240700];
        EntryQueue<CpuBufferEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" TriShapeDB* BSTSingletonSDMBase_pinstanceS_2;

template <>
inline BSResource::RHandleType<CpuBufferEntry, TriShapeDB>::~RHandleType() {
    CpuBufferEntry* pEntry = this->pEntry;
    if (pEntry) {
        TriShapeDB* pDB = BSTSingletonSDMBase_pinstanceS_2;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}

template <class DB, int N> class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::RHandleType<CpuBufferEntry, DB> Handle;
        BSFixedString Name;
        uint32_t NextBusy;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x141c87b40
template <>
BSQueuedResourceCollection<TriShapeDB, 2>::HandleEntry::~HandleEntry() {
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSStaticTriShapeDB

// @f4 0x141c88940
namespace ns_BSQueuedResourceCollection_Add_BSStaticTriShapeDB {
class BSFixedString
{
public:
    BSFixedString(BSFixedString&& amOther);
    ~BSFixedString();

    struct BSStringPoolEntry* pData;
};

namespace BSStaticTriShapeDB
{
    struct DBTraits;
    struct CpuBuffer;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            unsigned __int64 uiBucket = auiOffset + uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    template <class T_Entry, class T_EntryDB>
    class RHandleType;

    typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> TriShapeEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits a full turn of the release queue.
        void Release(TriShapeEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 511);
            }
        }

        uint8_t pad0[0x240600];
        EntryBucketQueue<TriShapeEntry, 512> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        typedef RHandleType<TriShapeEntry, EntryDB> HandleType;

        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_2;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_2;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType(RHandleType&& amOther) : pEntry(amOther.pEntry) { amOther.pEntry = 0; }
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amItem);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: RTTI (QueuedFile, IEntryDB::PostFlushNotify bases)
class BSQueuedResourceCollectionBase
{
public:
    uint8_t pad0[0x78];
    uint32_t uiBusyCount;   // name reasoned
    uint8_t pad7C[0xC];
};

// src: PC_PDB_2019 (layout: HandlesA 0x88, BusyList 0xC8 for N=2, 0xB0 for N=1)
template <class T_EntryDB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename T_EntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName)
            : Handle(static_cast<HandleType&&>(amHandle)), Name(static_cast<BSFixedString&&>(amName)), uiNextBusy((unsigned int)-1)
        {
        }

        HandleType Handle;
        BSFixedString Name;
        unsigned int uiNextBusy;
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName);

    BSTSmallArray<HandleEntry, N> HandlesA;
    unsigned int BusyList;
};

// src: PC_PDB_2019 0x141c88940
template <class T_EntryDB, unsigned int N>
void BSQueuedResourceCollection<T_EntryDB, N>::Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (amHandle.pEntry)
    {
        unsigned int uiIndex = HandlesA.Add(HandleEntry(static_cast<HandleType&&>(amHandle), static_cast<BSFixedString&&>(amName)));
        if (abBusy)
        {
            ++uiBusyCount;
            HandlesA[uiIndex].uiNextBusy = BusyList;
            BusyList = uiIndex;
        }
    }
}

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2> TriShapeCollection;
template void TriShapeCollection::Add(TriShapeCollection::HandleType&&, bool, BSFixedString&&);
}   // namespace ns_BSQueuedResourceCollection_Add_BSStaticTriShapeDB

// @f4 0x141c88ce0
namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BSStaticTriShapeDB {
// src: PC_PDB_2019 0x141c88ce0
template<class T>
struct BSTSmartPointerIntrusiveRefCount;

template<class T, template<class> class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
class Stream;

struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;

    FileID& operator=(const FileID& arOther) {
        unsigned __int64 uiPacked = (static_cast<unsigned __int64>(arOther.uiExt) << 32) | arOther.uiFile;
        uiFile = static_cast<unsigned int>(uiPacked);
        uiExt = static_cast<unsigned int>(uiPacked >> 32);
        return *this;
    }
};

struct ID : FileID {
    unsigned int uiDir;

    ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
};
}

namespace BSStaticTriShapeDB {
class Index {
public:
    struct Entry {
        BSResource::ID NameID;
        unsigned int BaseOffset;
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> Stream;
        unsigned __int64 VertexDesc;
        unsigned int VertexCount;
        unsigned int IndexCount;

        Entry(const Entry& arOther);
    };
};
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    struct InteriorNode {
        enum {
            eMaxKeys = (PageSize - sizeof(unsigned int) - sizeof(unsigned __int64)) /
                       (sizeof(Key) + sizeof(unsigned __int64))
        };
        Key KeyA[eMaxKeys];
        unsigned __int64 uiPageIndexA[eMaxKeys + 1];
    };

    static unsigned int* QFlagsAddr(void* apPage) {
        return static_cast<unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }

    static const unsigned int* QFlagsAddr(const void* apPage) {
        return static_cast<const unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    enum {
        eMaxEntries = ((PageSize - sizeof(unsigned int)) / sizeof(Entry)) & ~1u
    };

    struct LeafNode {
        Entry EntryA[eMaxEntries];
    };

    static unsigned int QActiveCount(const LeafNode* apNode) {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static void SetActiveCount(LeafNode* apNode, unsigned int auiCount) {
        *PageBasics<Key, PageSize>::QFlagsAddr(apNode) = auiCount | 0x80000000u;
    }

    static void MoveToNode(LeafNode* __restrict apDest, unsigned int auiDestPos,
                           LeafNode* __restrict apSrc, unsigned int auiSourcePos,
                           unsigned int auiCount) {
        if (auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memcpy_s(&apDest->EntryA[auiDestPos], uiBytes, &apSrc->EntryA[auiSourcePos], uiBytes);
        }
    }

    static void MoveRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiDest,
                          unsigned int auiCount) {
        const unsigned int uiDelta = auiDest - auiStart;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void MoveLeft(LeafNode* apNode, unsigned int auiDest, unsigned int auiStart,
                         unsigned int auiCount) {
        const unsigned int uiDelta = auiStart - auiDest;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void ShiftRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiEnd) {
        const unsigned int uiCount = auiEnd - auiStart;
        if (uiCount) {
            unsigned int uiBytes = uiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(apNode->EntryA + auiStart + 1, uiBytes, apNode->EntryA + auiStart, uiBytes);
        }
    }

    static bool BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight,
                               LeafNode* __restrict apNode, const Entry& arEntry,
                               unsigned int auiPos,
                               typename PageBasics<Key, PageSize>::InteriorNode* __restrict apParent,
                               unsigned int auiParentPos, unsigned int& aruiDirtyFlags);
};

// src: PC_PDB_2019 0x141c88ce0
template<>
bool PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>::BalancedInsert(
    LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
    const BSStaticTriShapeDB::Index::Entry& arEntry, unsigned int auiPos,
    PageBasics<BSResource::ID, 4096>::InteriorNode* __restrict apParent,
    unsigned int auiParentPos, unsigned int& aruiDirtyFlags) {
    unsigned int uiLeftCount = apLeft ? QActiveCount(apLeft) : eMaxEntries;
    unsigned int uiRightCount = apRight ? QActiveCount(apRight) : eMaxEntries;
    bool bResult = false;

    if (uiRightCount < eMaxEntries) {
        const unsigned int uiNewCount = (uiRightCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        MoveRight(apRight, 0, uiMove, uiRightCount);
        if (auiPos <= uiNewCount) {
            MoveToNode(apRight, 0, apNode, uiNewCount, uiMove);
            ShiftRight(apNode, auiPos, uiNewCount);
            new (&apNode->EntryA[auiPos]) BSStaticTriShapeDB::Index::Entry(arEntry);
        } else {
            const unsigned int uiRightPos = auiPos - uiNewCount;
            MoveToNode(apRight, 0, apNode, uiNewCount + 1, uiRightPos - 1);
            new (&apRight->EntryA[uiRightPos - 1]) BSStaticTriShapeDB::Index::Entry(arEntry);
            MoveToNode(apRight, uiRightPos, apNode, auiPos, eMaxEntries - auiPos);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apRight, uiRightCount + uiMove);
        apParent->KeyA[auiParentPos] = apNode->EntryA[uiNewCount].NameID;
        aruiDirtyFlags = 2;
        bResult = true;
    } else if (uiLeftCount < uiRightCount) {
        const unsigned int uiNewCount = (uiLeftCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        if (uiMove <= auiPos) {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, uiMove);
            const unsigned int uiLeftKeep = auiPos - uiMove;
            MoveLeft(apNode, 0, uiMove, uiLeftKeep);
            new (apNode->EntryA + auiPos - uiMove) BSStaticTriShapeDB::Index::Entry(arEntry);
            MoveLeft(apNode, uiLeftKeep + 1, auiPos, eMaxEntries - auiPos);
        } else {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, auiPos);
            unsigned int uiInsertPos = uiLeftCount + auiPos;
            unsigned int uiRem = uiMove - auiPos;
            new (&apLeft->EntryA[uiInsertPos]) BSStaticTriShapeDB::Index::Entry(arEntry);
            ++uiInsertPos;
            --uiRem;
            MoveToNode(apLeft, uiInsertPos, apNode, auiPos, uiRem);
            MoveLeft(apNode, 0, uiRem + auiPos, uiNewCount + 1);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apLeft, uiLeftCount + uiMove);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiLeftCount + uiMove - 1].NameID;
        aruiDirtyFlags = 1;
        bResult = true;
    } else {
        aruiDirtyFlags = 0;
    }
    return bResult;
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BSStaticTriShapeDB

// @f4 0x141c89220
namespace ns_BSTArray_Clear_BSStaticTriShapeDB_2 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSStaticTriShapeDB { struct DBTraits {}; struct CpuBuffer; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSStaticTriShapeDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSStaticTriShapeDB::DBTraits> {
public:
    uint8_t unk00[0x240700];
    EntryBucketQueue<TargetEntry, 512> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_2;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_2;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? static_cast<void*>(aLocal) : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x141c89220
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<48> >::Clear(bool abDeallocate) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abDeallocate) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSStaticTriShapeDB_2

// @f4 0x141c8a150
namespace ns_BSTArray_DestructItems_BSStaticTriShapeDB {
namespace BSStaticTriShapeDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_BGSAIWorldLocation(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x240700];
    struct {
        ReleaseQueue Buckets[512];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 511;
            BSResource_EntryQueue_Push_BGSAIWorldLocation(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* BSTSingletonSDMBase_pinstanceS_2;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = BSTSingletonSDMBase_pinstanceS_2;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 511);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>::HandleEntry StaticTriShapeHandleEntry;

template <>
// src: PC_PDB_2019 0x141c8a150
void BSTArray<StaticTriShapeHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    StaticTriShapeHandleEntry* items = static_cast<StaticTriShapeHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    StaticTriShapeHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~StaticTriShapeHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSStaticTriShapeDB

// @f4 0x141c8a7c0
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BSStaticTriShapeDB {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

struct BSStaticTriShapeDB { struct CpuBuffer; struct DBTraits {}; };

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint8_t unk00[0x18];
        BSFixedString name;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BSStaticTriShapeDB::CpuBuffer*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSStaticTriShapeDB::DBTraits>>, 16384> streamer;
    uint8_t unk101[2360832 - 0x101];
    EntryBucketQueue<EntryT, 512> loadQueue;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BSStaticTriShapeDB

// @f4 0x141c8ac90
namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_BSStaticTriShapeDB {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSResource { class Stream; }
namespace BSStaticTriShapeDB { namespace Index {
struct Entry {
    BSResource::ID NameID;
    unsigned BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    unsigned VertexCount, IndexCount;
    Entry(const Entry&);
};
} }

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BSStaticTriShapeDB::Index::Entry TriShapeEntry;
// src: PC_PDB_2019 0x141c8ac90
template<>
void PGFSEDL<TriShapeEntry, BSResource::ID, 4096>::InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const TriShapeEntry& entry, unsigned pos, BSResource::ID& split)
{
    if (pos < Half) {
        CopyEntries(dest->EntryA, src->EntryA + Half, Half);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TriShapeEntry));
            TriShapeEntry* first = src->EntryA + pos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (src->EntryA + pos) TriShapeEntry(entry);
        src->SetCount(Half + 1);
        dest->SetCount(Half);
        split.Set(src->EntryA[Half].NameID);
    } else {
        pos -= Half;
        CopyEntries(dest->EntryA, src->EntryA + Half, pos);
        new (dest->EntryA + pos) TriShapeEntry(entry);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TriShapeEntry));
            const TriShapeEntry* first = src->EntryA + (pos + Half);
            memcpy_s(dest->EntryA + (pos + 1), bytes, first, bytes);
        }
        src->SetCount(Half);
        dest->SetCount(Half + 1);
        split.Set(src->EntryA[Half - 1].NameID);
    }
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_BSStaticTriShapeDB

// @f4 0x141c8b5d0
namespace ns_BSResource_Streamer_PopBestRequest_BSStaticTriShapeDB {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint64_t f0;
    uint32_t f8;
    uint32_t fc;
    uint32_t f10;
    uint8_t f14;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
struct _1400064a0_Node;
extern void UnlinkRBNode(_1400064a0_Node* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign_BSFixedString(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x40000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x1803c0];
    CArgs aArgs[16384];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141c8b5d0
Entry* Streamer::PopBestRequest(CArgs* apArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation(this, &pDeadHead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BSStaticTriShapeDB(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                UnlinkRBNode(reinterpret_cast<_1400064a0_Node*>(pReq));
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BSStaticTriShapeDB

// @f4 0x141c8b880
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BSStaticTriShapeDB {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint64_t f0;
    uint32_t f8;
    uint32_t fc;
    uint32_t f10;
    uint8_t f14;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
struct _1400064a0_Node;
extern void UnlinkRBNode(_1400064a0_Node* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign_BSFixedString(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x40000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x1803c0];
    CArgs aArgs[16384];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x141c8b880
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation(this, &pDeadHead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BSStaticTriShapeDB(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                UnlinkRBNode(reinterpret_cast<_1400064a0_Node*>(pReq));
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BSStaticTriShapeDB

// @f4 0x141c8c400
namespace ns_BSResource_Streamer_Request_BSStaticTriShapeDB {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const BSFixedString& arOther);
};

struct RingQueue;
void* RingQueuePop(RingQueue* apQueue);

namespace BSStaticTriShapeDB {
struct CpuBuffer;
struct DBTraits {
    struct ArgsType {
        uint64_t unk00;
        uint32_t unk08;
        uint32_t unk0c;
        uint32_t unk10;
        uint8_t unk14;
        __forceinline ArgsType(const ArgsType& a)
            : unk00(a.unk00), unk08(a.unk08), unk0c(a.unk0c), unk10(a.unk10), unk14(a.unk14) {}
    };
};
}

namespace BSResource {
struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
struct EntryBase {
    ID NameID;
    uint32_t Ctrl;
    void* pStream;
};
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequestKey {
        uint64_t uiHigh;
        uint64_t uiLow;
    };
    struct StreamRequest {
        StreamRequestKey kKey;
        uint8_t unk10[0x20];
        uint64_t uiFlags;
        HandleT hEntry;
    };
};
typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSStaticTriShapeDB::DBTraits> > TargetHandle;
typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs TargetArgs;
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x40200];
    void Add(T* apItem);
};
}

namespace BSResource {
template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    uint8_t unk00[0x40000];
    ReqT aRequests[M];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kPendingQueue;
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    TargetArgs aArgs[M];
    uint8_t unk240400[0x80];
    volatile long uiSeq;

    bool Request(TargetEntry* apEntry, uint32_t auiPriority, const TargetArgs& arArgs);
};
}

// src: PC_PDB_2019 0x141c8c400
template <>
bool BSResource::Streamer<BSResource::TargetHandle, 16384>::Request(
    BSResource::TargetEntry* apEntry, uint32_t auiPriority, const BSResource::TargetArgs& arArgs)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 16384>::StreamRequest ReqT;
    ReqT* pReq = static_cast<ReqT*>(RingQueuePop(reinterpret_cast<RingQueue*>(&kFreeQueue)));
    if (!pReq) {
        return false;
    }
    uint32_t uiIdx = static_cast<uint32_t>(pReq - aRequests);
    new (&aArgs[uiIdx]) BSResource::TargetArgs(arArgs);
    uint32_t uiOrder = static_cast<uint32_t>(_InterlockedIncrement(&uiSeq));
    uint64_t uiId = (static_cast<uint64_t>(apEntry->NameID.uiDir) << 32) | apEntry->NameID.uiFile;
    pReq->hEntry.pEntry = apEntry;
    pReq->uiFlags = 0;
    pReq->kKey.uiHigh = (static_cast<uint64_t>(auiPriority) << 32) | (uiId >> 32);
    pReq->kKey.uiLow = (uiId << 32) | uiOrder;
    kPendingQueue.Add(pReq);
    return true;
}
}   // namespace ns_BSResource_Streamer_Request_BSStaticTriShapeDB

// @f4 0x141c8d220
namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_BSStaticTriShapeDB {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* pointer;
};

namespace BSResource {
class Stream;
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};
}

namespace BSStaticTriShapeDB {
class Index {
public:
    struct Entry {
        Entry(const Entry& entry);

        BSResource::ID id;
        uint32_t flags;
        BSTSmartPointer<BSResource::Stream> stream;
        uint64_t offset;
        uint32_t dataSize;
        uint32_t unpackedSize;
    };
};
}

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL {
    enum { kLeafBit = 0x80000000u, kCapacity = (PageSize - sizeof(uint32_t)) / sizeof(Entry) };
    struct LeafNode {
        Entry* Entries() { return reinterpret_cast<Entry*>(this); }

        uint32_t& CountAndFlags() {
            return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + PageSize - sizeof(uint32_t));
        }
    };

    static bool TryInsertAt(LeafNode* leaf, const Entry& entry, uint32_t index);
};

typedef BSStaticTriShapeDB::Index::Entry TriShapeEntry;
typedef PGFSEDL<TriShapeEntry, BSResource::ID, 4096> TriShapePageFormat;
static_assert(sizeof(TriShapeEntry) == 0x28, "static tri-shape leaf entry stride");

// src: PC_PDB_2019 0x141c8d220
template <>
bool TriShapePageFormat::TryInsertAt(LeafNode* leaf, const TriShapeEntry& entry, uint32_t index)
{
    const uint32_t count = leaf->CountAndFlags() & ~kLeafBit;
    if (count < kCapacity) {
        const uint32_t entriesToMove = count - index;
        if (entriesToMove) {
            const uint32_t bytesToMove = entriesToMove * sizeof(TriShapeEntry);
            memmove_s(leaf->Entries() + index + 1, bytesToMove, leaf->Entries() + index, bytesToMove);
        }
        new (leaf->Entries() + index) TriShapeEntry(entry);
        leaf->CountAndFlags() = (count + 1) | kLeafBit;
        return true;
    }
    return false;
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_BSStaticTriShapeDB
