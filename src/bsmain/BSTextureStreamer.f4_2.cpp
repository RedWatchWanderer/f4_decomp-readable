// Functions of bsmain/BSTextureStreamer in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <intrin.h>

// @f4 0x141cb6650
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_Manager_ExistsIn {
// src: PC_PDB_2019 0x141cb6650
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSGraphics
{
    struct TextureHeader;
}

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;   // 0x00
        unsigned int unk04;    // 0x04
    };

    struct ID : FileID
    {
        unsigned int uiDir;    // 0x08
    };
}

namespace BSTextureStreamer
{
    // one streamed chunk of a texture
    struct ChunkDesc
    {
        ChunkDesc() : unk00(0), unk08(0), unk10(0) {}
        unsigned long long unk00;   // 0x00
        unsigned long long unk08;   // 0x08
        unsigned int unk10;         // 0x10
    };

    // the head of a native texture description: its ID and where the chunk array starts
    struct TextureDescHeader
    {
        TextureDescHeader(unsigned short aunk0E) : unk00(0), unk08(0), unk0C(0), unk0D(0), unk0E(aunk0E) {}
        unsigned long long unk00;   // 0x00
        unsigned int unk08;         // 0x08
        unsigned char unk0C;        // 0x0C
        unsigned char unk0D;        // 0x0D: the chunk count
        unsigned short unk0E;       // 0x0E
    };

    template <class T>
    struct NativeDesc : TextureDescHeader
    {
        // Q14: __forceinline keeps the inlined construction (header zero, four chunk descriptions, the name) in ExistsIn
        __forceinline NativeDesc() : TextureDescHeader(0), unk10(0), chunks(), unkName() { unk0E = sizeof(ChunkDesc); }
        const NativeDesc& operator=(const NativeDesc& arRhs);

        unsigned long long unk10;    // 0x10
        ChunkDesc chunks[4];         // 0x18
        BSFixedString unkName;       // 0x78
    };

    class Pager;
}

namespace BSBTreeFile
{
    // the on-page format: EntryType values of one leaf page (T2 bytes), keyed by KeyType
    template <class T0, class T1, unsigned int T2>
    struct PGFSEDL
    {
        typedef T0 EntryType;
        typedef T1 KeyType;

        struct LeafNode
        {
            T0 unk00[(T2 - 4) / sizeof(T0)];          // 0x000: the entries, sizeof(T0) each
            unsigned char unkTail[(T2 - 4) % sizeof(T0)];   // up to the count
            unsigned int uiCount;                     // 0xFFC: bit 31 marks an interior node

            unsigned int QCount() const { return uiCount & 0x7FFFFFFF; }
        };
    };

    template <class T0, class T1, unsigned int T2>
    class BPTree
    {
    public:
        struct PageEntry
        {
            typename T1::LeafNode* pPage;   // 0x0
            unsigned long long uiPageID;    // 0x8
        };

        struct Cursor
        {
            // Q14: __forceinline keeps the loop and the zeroing inlined in ExistsIn; the two 32-byte clears stand for
            // one memset of uiPosA (a single 64-byte call is not expanded by the compiler)
            __forceinline Cursor()
            {
                PageEntry* e = PageA;
                for (int i = (int)T2 - 1; i >= 0; i--)
                {
                    e->pPage = 0;
                    e->uiPageID = 0;
                    e++;
                }
                memset(uiPosA, 0, 32);
                memset(uiPosA + 8, 0, 32);
                uiDepth = 0;
            }

            PageEntry PageA[T2];        // 0x000
            unsigned int uiPosA[T2];    // 0x100
            unsigned int uiDepth;       // 0x140
        };

        struct CursorWithEntry
        {
            // Q14: __forceinline keeps both members' construction inlined in ExistsIn
            __forceinline CursorWithEntry() : cursor(), entry() {}

            Cursor cursor;                          // 0x000
            typename T1::EntryType entry;           // 0x148
        };

        void* pPager;                          // 0x00
        typename T1::LeafNode* pRoot;          // 0x08
        unsigned long long uiRootPageID;       // 0x10
        unsigned int unk18;                    // 0x18
        unsigned int uiDepth;                  // 0x1C

        bool CursorGoto(Cursor& aCursor, const typename T1::KeyType& aKey) const;

        // the leaf page and the position the cursor rests on; false when it rests nowhere
        // Q14: an inline helper returning the position test gives the setb/test/je shape of the inlined check
        bool QCursorLeafPos(const Cursor& aCursor, const typename T1::LeafNode*& apLeaf, unsigned int& auiPos) const
        {
            if (aCursor.uiDepth != uiDepth)
                return false;
            apLeaf = aCursor.PageA[uiDepth - 1].pPage;
            auiPos = aCursor.uiPosA[uiDepth - 1];
            return auiPos < apLeaf->QCount();
        }

        bool CursorGetAt(Cursor& aCursor, typename T1::EntryType& aEntry) const
        {
            const typename T1::LeafNode* pLeaf;
            unsigned int uiPos;
            if (QCursorLeafPos(aCursor, pLeaf, uiPos))
            {
                aEntry = pLeaf->unk00[uiPos];
                return true;
            }
            return false;
        }
    };
}

namespace BSTextureIndex
{
    template <class T0, class T1>
    class Index
    {
    public:
        typedef BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<T1>, BSResource::ID, 4096> Format;
        typedef BSBTreeFile::BPTree<T0, Format, 16> Tree;

        // a cursor over the tree that holds the index locked for reading while it lives
        struct CursorWithEntry : Tree::CursorWithEntry
        {
            // Q14: __forceinline keeps the construction (and with it the base class's) inlined in ExistsIn
            __forceinline CursorWithEntry(Index* aOwner)
            {
                pLock = &aOwner->lock;
                pLock->LockForRead();
                pOwner = aOwner;
            }

            ~CursorWithEntry()
            {
                // Q14: the counted loop with the depth reset inside the guard gives the game's loop shape
                if (cursor.uiDepth)
                {
                    unsigned int i = cursor.uiDepth - 1;
                    do
                    {
                        cursor.PageA[i].uiPageID = 0;
                        cursor.uiPosA[i] = 0;
                    } while (i-- > 0);
                    cursor.uiDepth = 0;
                }
                if (pLock)
                    pLock->UnlockRead();
            }

            BSReadWriteLock* pLock;             // 0x1C8
            Index* pOwner;                      // 0x1D0
        };

        unsigned char unk0000[0xC38];           // 0x000: the file index table
        Tree tree;                              // 0xC38
        BSReadWriteLock lock;                   // 0xC58
    };
}

namespace BSTextureStreamer
{
    class Manager
    {
    public:
        unsigned char unk0000[0x80];            // 0x0000: BSThread, the event sinks and the singleton base
        unsigned char unk0080[0x98480 - 0x80];  // 0x0080: RequestQueue
        unsigned char unk98480[0x98D80 - 0x98480];   // 0x98480: EscalateQueue
        void* pThreadZStream;                   // 0x98D80
        void* pThreadShadowBuffer;              // 0x98D88
        void* pRootRequest;                     // 0x98D90
        void* pLowestRequest;                   // 0x98D98
        void* HasWork;                          // 0x98DA0
        void* AnyTextureComplete;               // 0x98DA8
        BSReadWriteLock StreamArrayLock;        // 0x98DB0
        void* Pg;                               // 0x98DB8
        BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;   // 0x98DC0
        unsigned char unk99A20[0x99A50 - 0x99A20];   // 0x99A20: LooseTexturesToRemove
        bool bRun;                              // 0x99A50
        volatile bool bThreadActive;            // 0x99A51

        bool ExistsIn(BSResource::ID const& arID);
    };

    // the reader locks the texture index, walks to the ID and copies the entry it rests on
    bool Manager::ExistsIn(BSResource::ID const& arID)
    {
        typedef BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> TextureIndex;
        TextureIndex::CursorWithEntry rdr(&Tr);
        bool result = Tr.tree.CursorGoto(rdr.cursor, arID) && Tr.tree.CursorGetAt(rdr.cursor, rdr.entry);
        return result;
    }
}
}   // namespace ns_BSTextureStreamer_Manager_ExistsIn
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141cb85a0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_Manager_ProcessEvent_BSTextureStreamer_3 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

enum BSEventNotifyControl { kContinue };
namespace BSResource {
class Stream;
}
template <class T, template <class> class Policy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSResource::Stream *pPtr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;

// The registration callback receives the sink subobject at offset 88.
template <class T> class ArchiveEventSink : public BSTEventSink<T> {
  public:
    virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class BSThread {
    unsigned char threadState[72];

  public:
    virtual ~BSThread();
};
namespace BSResource {
enum ErrorCode { kNone };
struct ID {
    unsigned file, ext, dir;
    ID() : file(0), ext(0), dir(0) {}
    unsigned __int64 fileID() const { return (static_cast<unsigned __int64>(ext) << 32) | file; }
    bool operator==(const ID &rhs) const { return (dir == rhs.dir) & (fileID() == rhs.fileID()); }
    bool operator<(const ID &rhs) const {
        return (dir < rhs.dir) | ((dir == rhs.dir) & (fileID() < rhs.fileID()));
    }
};
class NameFoundEvent;
namespace Archive2 {
class DataReader {
  public:
    StreamPtr stream;
    void *dataLoader;
    void *stringLoader;
    unsigned totalFiles;
    ErrorCode GetData(void *, size_t) const;
    const char *QCurrentString() const;
    ErrorCode NextString() const;
    ErrorCode Reset() const;
};
class RegisteredEvent {
  public:
    enum { kDX10 = 0x30315844 };
    DataReader reader;
    ID nameID;
    const char *nameText;
    unsigned contentsFormat, fileCount;
};
struct ClearRegistryEvent;
} // namespace Archive2
} // namespace BSResource
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
template <class T> struct WritePolicy {
    static void Lock(T &m) { m.LockForWrite(); }
    static void Unlock(T &m) { m.UnlockWrite(); }
};
typedef BSAutoLock<BSReadWriteLock, WritePolicy> WriteLock;
namespace BSTextureStreamer {
using BSResource::ID;
struct Chunk {
    unsigned __int64 offset;
    unsigned packedSize, size;
    unsigned short first, last;
    unsigned align;
    Chunk() : offset(0), packedSize(0), size(0), first(0), last(0) {}
};
struct TextureEntryHeader {
    ID id;
    unsigned char dataFileIndex, chunkCount;
    unsigned short chunkOffset;
    TextureEntryHeader() : id(), dataFileIndex(0), chunkCount(0), chunkOffset(0) {}
};
struct TextureDesc : TextureEntryHeader {
    unsigned __int64 header;
    Chunk chunks[4];
    BSFixedString name;
    __forceinline TextureDesc() : TextureEntryHeader(), header(0) {
        chunkOffset = sizeof(TextureEntryHeader) + sizeof(header);
    }
};
// Interior and leaf pages share the count and leaf flag in the final word.
struct Page {
    enum {
        maxKeys =
            (4096 - sizeof(unsigned) - sizeof(unsigned __int64)) / (sizeof(ID) + sizeof(unsigned __int64))
    };
    ID keys[maxKeys];
    unsigned __int64 children[maxKeys + 1];
    unsigned pageData, count;
    Page *branch() { return count & 0x80000000u ? 0 : this; }
    __forceinline unsigned search(const ID &key) const {
        unsigned lo = 0, hi = count;
        while (lo < hi) {
            unsigned mid = lo + hi;
            mid >>= 1;
            const ID &entry = keys[mid];
            if (key == entry) {
                hi = mid;
                break;
            }
            if (key < entry)
                hi = mid;
            else
                lo = mid + 1;
        }
        return hi;
    }
};
static_assert(sizeof(Page) == 4096, "Texture index page size");
struct PageRef {
    Page *page;
    unsigned __int64 handle;
    PageRef() : page(0), handle(0) {}
};
struct Cursor {
    PageRef levels[16];
    unsigned positions[16];
    unsigned depth;
    __forceinline Cursor() {
        const unsigned half = 8;
        memset(positions, 0, half * sizeof(unsigned));
        memset(positions + half, 0, half * sizeof(unsigned));
        depth = 0;
    }
    void clear() {
        if (depth) {
            unsigned i = depth - 1;
            do {
                levels[i].handle = 0;
                positions[i] = 0;
            } while (i--);
            depth = 0;
        }
    }
};
// Leaf search takes the same page pointer the cursor used for the leaf test.
extern bool BSBTreeFile_PGFSEDL_Search_BSTextureStreamer(const Page *, const ID &, unsigned &);
struct Tree {
    void *pager;
    Page *root;
    unsigned __int64 rootIndex;
    unsigned count, height;
};
// CursorInsertAt receives the tree first, then the cursor and both descriptors by reference.
extern bool BSBTreeFile_BPTree_CursorInsertAt_BSTextureStreamer(Tree *, Cursor &, const TextureDesc &, TextureDesc &, bool);
struct TextureIndex {
    unsigned char dataFiles[0xc38];
    Tree tree;
    BSReadWriteLock writeLock;
};
struct Writer {
    Cursor cursor;
    TextureDesc previous;
    WriteLock lock;
    TextureIndex &files;
    __forceinline Writer(TextureIndex &ix) : lock(ix.writeLock), files(ix) {}
    ~Writer() { cursor.clear(); }
};
// GetDataFileIndex and AddDataFile both receive the index as their first argument.
extern unsigned BSTextureIndex_Index_GetDataFileIndex(TextureIndex *, const ID &);
extern void BSTextureIndex_Index_AddDataFile(TextureIndex *, const StreamPtr &, const ID &, unsigned);
class Manager : public BSThread,
                public BSTEventSink<BSResource::NameFoundEvent>,
                public ArchiveEventSink<BSResource::Archive2::RegisteredEvent>,
                public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
                public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer> {
    unsigned __int64 queuesAndThreadState[(626096 - 112) / sizeof(unsigned __int64)];
    BSReadWriteLock StreamArrayLock;
    void *Pg;
    TextureIndex Tr;

  public:
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &,
                                              BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
};
} // namespace BSTextureStreamer
using namespace BSTextureStreamer;
using BSResource::Archive2::RegisteredEvent;
// src: PC_PDB_2019 0x141cb85a0
BSEventNotifyControl Manager::ProcessEvent(const RegisteredEvent &arEvt, BSTEventSource<RegisteredEvent> *) {
    if (arEvt.contentsFormat == RegisteredEvent::kDX10 && arEvt.fileCount) {
        MemoryContext context(42);
        TextureIndex &index = Tr;
        Writer wrtr(index);
        TextureDesc e;
        WriteLock streams(StreamArrayLock);
        BSResource::ErrorCode error = BSResource::kNone;
        unsigned file = BSTextureIndex_Index_GetDataFileIndex(&index, arEvt.nameID);
        for (unsigned i = 0; i < arEvt.fileCount; ++i) {
            if (error)
                break;
            error = arEvt.reader.GetData(&e, e.chunkOffset);
            if (error)
                continue;
            error = arEvt.reader.GetData(e.chunks, e.chunkCount * sizeof(Chunk));
            if (error)
                continue;
            e.dataFileIndex = static_cast<unsigned char>(file);
            if (const char *name = arEvt.reader.QCurrentString()) {
                e.name << name;
                error = arEvt.reader.NextString();
            }

            Tree &tr = index.tree;
            const ID &key = e.id;
            bool found = false;
            if (wrtr.cursor.levels[0].page != tr.root) {
                wrtr.cursor.levels[0].page = tr.root;
                wrtr.cursor.levels[0].handle = tr.rootIndex;
            }

            unsigned depth = 0;
            do {
                Page *page = wrtr.cursor.levels[depth].page;
                Page *branch = page->branch();
                if (branch) {
                    unsigned pos = branch->search(key);
                    wrtr.cursor.positions[depth++] = pos;
                    if (wrtr.cursor.levels[depth].handle != branch->children[pos]) {
                        wrtr.cursor.levels[depth].page = reinterpret_cast<Page *>(branch->children[pos]);
                        wrtr.cursor.levels[depth].handle = branch->children[pos];
                    }
                } else {
                    found = BSBTreeFile_PGFSEDL_Search_BSTextureStreamer(page, key, wrtr.cursor.positions[depth++]);
                }
            } while (depth < tr.height);
            wrtr.cursor.depth = depth;

            BSBTreeFile_BPTree_CursorInsertAt_BSTextureStreamer(&tr, wrtr.cursor, e, wrtr.previous, found);
        }
        if (!error)
            BSTextureIndex_Index_AddDataFile(&index, arEvt.reader.stream, arEvt.nameID, static_cast<unsigned char>(file));
        arEvt.reader.Reset();
    }
    return kContinue;
}
}   // namespace ns_BSTextureStreamer_Manager_ProcessEvent_BSTextureStreamer_3
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141cb8ce0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_Manager_Refresh {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSResource {
struct ID {
    unsigned file, ext, dir;
    ID() : file(0), ext(0), dir(0) {}
};
} // namespace BSResource
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
template <class T> struct WritePolicy {
    static void Lock(T& m) { m.LockForWrite(); }
    static void Unlock(T& m) { m.UnlockWrite(); }
};
typedef BSAutoLock<BSReadWriteLock, WritePolicy> WriteLock;
namespace BSTextureStreamer {
using BSResource::ID;
struct Chunk {
    unsigned __int64 offset;
    unsigned packedSize, size;
    unsigned short first, last;
    unsigned align;
    Chunk() : offset(0), packedSize(0), size(0), first(0), last(0) {}
};
struct TextureEntryHeader {
    ID id;
    unsigned char dataFileIndex, chunkCount;
    unsigned short chunkOffset;
    TextureEntryHeader() : id(), dataFileIndex(0), chunkCount(0), chunkOffset(0) {}
};
struct TextureDesc : TextureEntryHeader {
    unsigned __int64 header;
    Chunk chunks[4];
    BSFixedString name;
    __forceinline TextureDesc() : TextureEntryHeader(), header(0) {
        chunkOffset = sizeof(TextureEntryHeader) + sizeof(header);
    }
};
struct Page;
struct PageRef {
    Page* page;
    unsigned __int64 handle;
    PageRef() : page(0), handle(0) {}
};
struct Cursor {
    PageRef levels[16];
    unsigned positions[16];
    unsigned depth;
    __forceinline Cursor() {
        const unsigned half = 8;
        memset(positions, 0, half * sizeof(unsigned));
        memset(positions + half, 0, half * sizeof(unsigned));
        depth = 0;
    }
    void clear() {
        if (depth) {
            unsigned i = depth - 1;
            do {
                levels[i].handle = 0;
                positions[i] = 0;
            } while (i--);
            depth = 0;
        }
    }
};
struct TextureIndex {
    unsigned char dataFiles[0xc38];
    unsigned char tree[32];
    BSReadWriteLock writeLock;
};
struct Writer {
    Cursor cursor;
    TextureDesc previous;
    WriteLock lock;
    TextureIndex& files;
    __forceinline Writer(TextureIndex& ix) : lock(ix.writeLock), files(ix) {}
    ~Writer() { cursor.clear(); }
};

struct RemovalEntry {
    ID key;
    RemovalEntry* next;
};
// The folded cleanup call receives the occupied entry in both argument positions.
extern void BSTScatterTableKernel_NoOpFunctor_BSResource_ID_BSResource_ID(RemovalEntry* entry, RemovalEntry* value);

struct RemovalTable {
    unsigned hashPolicy;
    unsigned capacity;
    uint64_t availability; // The free count and last free index reset together.
    RemovalEntry* sentinel;
    void* allocator;
    RemovalEntry* entries;

    __forceinline void Clear() {
        if (entries) {
            RemovalEntry* entry = entries;
            for (unsigned left = capacity; left--; ++entry) {
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_BSResource_ID_BSResource_ID(entry, entry);
                    entry->next = 0;
                }
            }
            RemovalEntry* buffer = entries;
            MemoryManager::Instance().Deallocate(buffer, false);
            entries = 0;
        }
        capacity = 0;
        availability = 0;
    }
};
struct LooseTextureSet {
    void* policy;
    RemovalTable table;
};
class Pager;
class Manager {
    unsigned char queuesAndThreadState[626096];
    BSReadWriteLock StreamArrayLock;
    Pager* Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;

  public:
    void Refresh();
};

struct RefreshVisitor {
    Manager* manager;
    TextureDesc& scratch;
    Writer& writer;
};
struct RefreshShim {
    const RefreshVisitor& visitor;
};
// The traversal receives the scatter table and a reference to the visitor adapter.
extern void BSTScatterTableBase_ForEachImpl_BSTextureStreamer(const RemovalTable* table, const RefreshShim& visitor);

// src: PC_PDB_2019 0x141cb8ce0
void Manager::Refresh() {
    Writer wrtr(Tr);
    WriteLock streams(StreamArrayLock);
    MemoryContext context(42);
    TextureDesc escratch;
    RefreshVisitor visit = {this, escratch, wrtr};
    RefreshShim shim = {visit};
    BSTScatterTableBase_ForEachImpl_BSTextureStreamer(&LooseTexturesToRemove.table, shim);
    LooseTexturesToRemove.table.Clear();
}
} // namespace BSTextureStreamer
}   // namespace ns_BSTextureStreamer_Manager_Refresh
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141cba640
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_Manager_ThreadProc {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, size_t dwSize, unsigned long dwFreeType);
// The thread's memory context (TLS 0x9c0), set for a scope.
extern __declspec(thread) unsigned int etMemContextS_2;
// src: PC_PDB_2019 AutoMemContext (bscore/memorycontexttracker.h; the member, the constructor's parameters)
enum MEM_CONTEXT
{
    MEM_CONTEXT_TEXTURE_STREAMER = 42   // the value is the game's; the enumerator's name is not known
};
class AutoMemContext
{
public:
    // proven body, kept copy 0x1400078e0; the file and line parameters are unused in this build
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS_2);
        etMemContextS_2 = memContext;
    }
    ~AutoMemContext() { Leave(); }
    // proven body, kept copy 0x140007bd0
    void Leave() { etMemContextS_2 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};
class BSEventFlag
{
public:
    void Wait(unsigned int auiTimeout) { WaitForSingleObjectEx(hEvent, auiTimeout, 0); }
    void Set() { SetEvent(hEvent); }
    void Reset() { ResetEvent(hEvent); }
    void* hEvent;
};
// src: PC_PDB_2019 BSAutoLockReadLockPolicy<BSReadWriteLock> (Unlock 0x140026a90)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};
namespace BSGraphics
{
class Context;
class Texture;
}
class BSResourceNiBinaryStream;
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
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
    // src: PC_PDB_2019 0x141b785d0 (DoPrefetchAt: private, two 64-bit arguments and a 32-bit one). PrefetchAt stands
    // for its public caller, which the game inlines everywhere (no kept copy; its name and test are inferred).
    virtual void DoPrefetchAt(unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned int auiPriority);
    void PrefetchAt(unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned int auiPriority)
    {
        if (!IsFailed())
            DoPrefetchAt(auiSize, auiOffset, auiPriority);
    }
    void IncRef()
    {
        unsigned int uiCurrent = uiFlags;
        unsigned int uiExpected;
        do
        {
            uiExpected = uiCurrent;
            uiCurrent = _InterlockedCompareExchange((long*)&uiFlags, uiExpected + 0x1000, uiExpected);
        } while (uiCurrent != uiExpected);
    }
    void DecRef()
    {
        unsigned int uiCurrent = uiFlags;
        unsigned int uiExpected;
        unsigned int uiNew;
        do
        {
            uiExpected = uiCurrent;
            uiNew = uiExpected - 0x1000;
            uiCurrent = _InterlockedCompareExchange((long*)&uiFlags, uiNew, uiExpected);
        } while (uiCurrent != uiExpected);
        if (!(uiNew & 0xfffff000))
            delete this;
    }
    bool IsFailed() const { return (uiFlags & 1) != 0; }
    unsigned int uiTotalSize;
    unsigned int uiFlags;
};
struct EntryBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
class IEntryDB
{
public:
    void FlushPostFlushNotify(unsigned int auiIndex);
};
class EntryDBBaseUtil
{
public:
    enum RequestAction
    {
        RA_NONE = 0,
        RA_CREATE = 1
    };
    static RequestAction DemandUserCreateAction(EntryBase* apEntry);
    static void PostDemandEntryAction(EntryBase* apEntry);
};
}
template<class T> struct BSTSmartPointerIntrusiveRefCount
{
};
template<class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOld = pPtr;
            pPtr = apPtr;
            if (pPtr)
                pPtr->IncRef();
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        if (pPtr != arPtr.pPtr)
        {
            T* pOld = pPtr;
            pPtr = arPtr.pPtr;
            if (pPtr)
                pPtr->IncRef();
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};
class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, bool abWritable, bool abBuffered);
    virtual ~BSResourceNiBinaryStream();
    uint64_t uiAbsoluteCurrentPos;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    void* pBuffer;
    uint64_t uiBufferPos;
    uint32_t uiLastError;
};
class NiTexture : public NiRefObject
{
public:
    uint64_t unk10;
    uint32_t uiFlags;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSGraphics::Texture* pRendererTexture;
};
struct TextureDBEntry : public BSResource::EntryBase
{
    NiPointer<NiTexture> spObject;
};
// The request's handle to its texture database entry.
class TextureEntryHandle
{
public:
    TextureEntryHandle& operator=(TextureDBEntry* apEntry);
    operator TextureDBEntry*() const { return pEntry; }
    TextureDBEntry* operator->() const { return pEntry; }
    TextureDBEntry* pEntry;
};
namespace BSGraphics
{
class Renderer
{
public:
    void SetContext(Context* apContext);
    void LoadUpgradeTextureDataFromStream(Texture* apTexture, BSResourceNiBinaryStream* apStream);
};
extern Renderer gRenderer;
}
namespace BSSystemFileStreamer
{
BSEventFlag* SetThreadEventFlag(BSEventFlag* apFlag);
void Signal();
}
// The texture manager interface the streamer reports finished textures to.
class TextureManagerInterface
{
public:
    virtual void Unk00();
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
    virtual void OnTextureLoaded(NiTexture* apTexture);
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void OnTextureModified(NiTexture* apTexture);
};
extern TextureManagerInterface* IRendererResourceManager_pInstance;
extern BSResource::IEntryDB* BSTSingletonSDMBase_pinstanceS_23;
namespace BSTextureStreamer
{
struct StreamChunk
{
    uint64_t uiOffset;
    uint32_t uiSize;
    uint32_t unk0c;
    uint64_t unk10;
};
struct TextureRequest
{
    enum RequestType
    {
        RT_MODIFY = 0,
        RT_LOAD_TO_ARRAY_SLICE = 1,
        RT_LOAD = 2,
        RT_UPGRADE_LOAD = 3
    };
    // src: PC_PDB_2019 0x141caec60 (TextureDescHeader::QChunkA); proven body, kept copy 0x141caec60
    StreamChunk* QChunkA() { return reinterpret_cast<StreamChunk*>(reinterpret_cast<char*>(this) + usChunkOffset); }
    uint64_t unk00;
    uint32_t unk08;
    uint8_t ucStreamIndex;
    uint8_t unk0d;
    uint16_t usChunkOffset;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    TextureRequest* pNext;
    uint64_t unkb8;
    TextureEntryHandle Handle;
    NiPointer<NiTexture> spTexture;
    BSFixedString Name;
    volatile uint32_t* puiUserTag;   // volatile in the PDB
    void* pInputBuffer;
    uint32_t unke8;
    uint32_t uiPriority;
    uint32_t unkf0;
    uint32_t uiTotalLoadSize;
    volatile uint32_t uiIoTag;   // volatile in the PDB
    uint32_t uiIoTagValue;
    uint16_t usFirstDesiredChunk;
    uint16_t usLastDesiredChunk;
    RequestType eType;
    uint16_t unk108;
    bool bEscalated;
    bool bQueueAllocated;
    bool bNeedTagSignal;
    bool bDegradeInProgress;
    uint16_t unk10e;
    uint64_t unk110;
    uint64_t unk118;
};
struct TextureModifyBatch
{
    // proven body, kept copy 0x141caece0
    TextureModifyBatch() : pHead(0), ppTail(&pHead) {}
    virtual ~TextureModifyBatch() {}
    virtual TextureRequest* AllocRequest();
    virtual void Cleanup();
    void Append(TextureRequest* apReq)
    {
        *ppTail = apReq;
        ppTail = &apReq->pNext;
        *ppTail = 0;
    }
    void Clear()
    {
        ppTail = &pHead;
        pHead = 0;
    }
    TextureRequest* pHead;
    TextureRequest** ppTail;
};
class LocalHeap
{
public:
    LocalHeap();
    ~LocalHeap()
    {
        if (pBase)
            VirtualFree(pBase, 0, 0x8000);
    }
    void* Allocate(unsigned int auiSize);
    void Deallocate(void* apMemory);
    void* pBase;
    uint64_t uiUsed;
    uint64_t uiSize;
};
class Pager
{
public:
    uint64_t unk00;
};
template<class T> class StreamArray
{
public:
    unsigned int size() const { return uiSize; }
    T& operator[](unsigned int auiIndex) { return pBuffer[auiIndex]; }
    T* pBuffer;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
    uint32_t pad14;
};
struct TextureIndex
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    StreamArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> > Streams;
    void* apPages[389];
    // src: PC_PDB_2019 0x141cb6880 (BSTextureIndex::Index<Pager,TextureHeader>::GetDataFileAt); proven body, kept copy 0x141cb6880
    bool GetDataFileAt(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, unsigned int auiIndex)
    {
        bool bValid = auiIndex < Streams.size();
        if (bValid)
            arspStream = Streams[auiIndex];
        return bValid;
    }
};
struct LooseTextureSet
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
class RequestPool
{
public:
    void Add(TextureRequest* apReq);
    TextureRequest* apSlots[4096];
    uint64_t auiCursors[64];
};
struct RequestQueue
{
    uint64_t auiHeader[64];
    TextureRequest aObjects[2048];
    RequestPool FreeRequests;
};
struct EscalateRequest
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
struct EscalateQueue
{
    EscalateRequest aObjects[32];
    uint32_t auiFree[32];
    uint32_t auiQueue[32];
    uint64_t auiHeader[128];
};
class BSThreadBase
{
public:
    virtual ~BSThreadBase();
    virtual unsigned int ThreadProc() = 0;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};
class Manager : public BSThreadBase
{
public:
    struct UpdateContext
    {
        LocalHeap Heap;
        TextureModifyBatch WaitQueue;
        TextureModifyBatch RescheduleQueue;
    };
    virtual unsigned int ThreadProc();
    void ScheduleList(TextureRequest** appList);
    void ConsumeToSchedule(UpdateContext& arCtx);
    void DecompressStreamedLoad(TextureRequest* apReq);
    void HandleLoadRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq);
    void HandleLoadToArraySliceRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq);
    void HandleModifyRequest(TextureModifyBatch& arWaitQueue, TextureModifyBatch& arRescheduleQueue, LocalHeap& arHeap, TextureRequest* apReq);
    void ReleaseRequest(TextureRequest*& apReq);
    void StartStreamingChunks(TextureRequest* apReq);
    // src: PC_PDB_2019 0x141cb7410 (parameters arWaitQueue, arHeap, apReq; local stream). Proven body: it compiles to
    // the game's kept copy at that address, which a body reading the stream through pTexture alone does not.
    void HandleUpgradeLoadRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq)
    {
        NiTexture* pTexture = apReq->spTexture;
        if ((pTexture->spStream))
        {
            BSResourceNiBinaryStream stream(apReq->spTexture->spStream, true, false);
            BSGraphics::gRenderer.LoadUpgradeTextureDataFromStream(pTexture->pRendererTexture, &stream);
            Unschedule(apReq);
            pTexture->uiFlags &= ~0x10u;
            ReleaseRequest(apReq);
        }
        else
        {
            apReq->pInputBuffer = arHeap.Allocate(apReq->uiTotalLoadSize);
            if (apReq->pInputBuffer)
            {
                StartStreamingChunks(apReq);
                Unschedule(apReq);
                arWaitQueue.Append(apReq);
            }
        }
    }
    void Unschedule(TextureRequest* apReq);
    RequestQueue Requests;
    EscalateQueue Escalates;
    void* pThreadZStream;
    void* pThreadShadowBuffer;
    TextureRequest* pRootRequest;
    TextureRequest* pLowestRequest;
    BSEventFlag HasWork;
    BSEventFlag AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;
    bool bRun;
    bool bThreadActive;
};
}
BSTextureStreamer::TextureRequest* BSTIntrusiveRBTree_Iterate_BSTextureStreamer_TextureRequest(BSTextureStreamer::TextureRequest* apNode);
void BSTIntrusiveRBTree_Remove_BSTextureStreamer_TextureRequest(BSTextureStreamer::TextureRequest* apNode);
// src: PC_PDB_2019 0x141cbb4d0 (Unschedule); proven body, kept copy 0x141cbb4d0
inline void BSTextureStreamer::Manager::Unschedule(TextureRequest* apReq)
{
    if (apReq == pLowestRequest)
        pLowestRequest = BSTIntrusiveRBTree_Iterate_BSTextureStreamer_TextureRequest(apReq);
    BSTIntrusiveRBTree_Remove_BSTextureStreamer_TextureRequest(apReq);
}
// src: PC_PDB_2019 0x141cb9070 (ReleaseRequest; same unit, ahead of the thread procedure). Proven body: no differing
// row against the kept copy at that address. The tag is read once, then written (puiUserTag is volatile).
void BSTextureStreamer::Manager::ReleaseRequest(TextureRequest*& apReq)
{
    if (apReq->puiUserTag)
    {
        unsigned int uiTag = *apReq->puiUserTag;
        *apReq->puiUserTag = uiTag + apReq->bNeedTagSignal;
    }
    apReq->spTexture = 0;
    apReq->Handle = 0;
    apReq->pNext = 0;
    apReq->Name = BSFixedString();
    apReq->pInputBuffer = 0;
    apReq->puiUserTag = 0;
    apReq->bEscalated = false;
    apReq->bNeedTagSignal = true;
    apReq->bDegradeInProgress = false;
    if (apReq->bQueueAllocated)
        Requests.FreeRequests.Add(apReq);
    apReq = 0;
}
// src: PC_PDB_2019 0x141cba640
unsigned int BSTextureStreamer::Manager::ThreadProc()
{
    bThreadActive = true;
    AutoMemContext memContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
    BSSystemFileStreamer::SetThreadEventFlag(&HasWork);
    BSGraphics::gRenderer.SetContext(0);
    UpdateContext ctx;
    bool bAnyComplete = false;
    unsigned int uiTimeout = 0xffffffff;
    while (bRun)
    {
        HasWork.Wait(uiTimeout);
        unsigned int uiMaxPriority = 0;
        bool bLooped = false;
        bool bReleased = false;
        if (bAnyComplete)
        {
            AnyTextureComplete.Reset();
            bAnyComplete = false;
        }
        uiTimeout = 0xffffffff;
        ScheduleList(&ctx.RescheduleQueue.pHead);
        ctx.RescheduleQueue.Clear();
        ConsumeToSchedule(ctx);
        TextureRequest* pLowest = pLowestRequest;
        while (pLowest && !bLooped)
        {
            switch (pLowest->eType)
            {
            case TextureRequest::RT_MODIFY:
                HandleModifyRequest(ctx.WaitQueue, ctx.RescheduleQueue, ctx.Heap, pLowest);
                break;
            case TextureRequest::RT_LOAD_TO_ARRAY_SLICE:
                HandleLoadToArraySliceRequest(ctx.WaitQueue, ctx.Heap, pLowest);
                break;
            case TextureRequest::RT_LOAD:
                HandleLoadRequest(ctx.WaitQueue, ctx.Heap, pLowest);
                break;
            case TextureRequest::RT_UPGRADE_LOAD:
                HandleUpgradeLoadRequest(ctx.WaitQueue, ctx.Heap, pLowest);
                break;
            }
            TextureRequest* pnext = pLowestRequest;
            bLooped = (pLowest == pnext);
            pLowest = pnext;
        }
        if (ctx.RescheduleQueue.pHead)
            uiTimeout = 32;
        TextureRequest* preq = ctx.WaitQueue.pHead;
        ctx.WaitQueue.Clear();
        while (preq)
        {
            TextureRequest* pnext = preq->pNext;
            if (preq->uiIoTag >= preq->uiIoTagValue)
            {
                DecompressStreamedLoad(preq);
                switch (preq->eType)
                {
                case TextureRequest::RT_MODIFY:
                case TextureRequest::RT_UPGRADE_LOAD:
                    {
                        AutoMemContext notifyContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
                        IRendererResourceManager_pInstance->OnTextureModified(preq->spTexture);
                    }
                    break;
                case TextureRequest::RT_LOAD_TO_ARRAY_SLICE:
                    {
                        // Q14: memory-context scope matching the neighbouring cases; no runtime call remains in this build, preserving the case dispatch branch after dead-store elimination.
                        AutoMemContext sliceContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
                    }
                    break;
                case TextureRequest::RT_LOAD:
                    if (preq->Handle && BSResource::EntryDBBaseUtil::DemandUserCreateAction(preq->Handle) == BSResource::EntryDBBaseUtil::RA_CREATE)
                    {
                        NiPointer<NiTexture> spTexture(0);
                        {
                            AutoMemContext loadContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
                            IRendererResourceManager_pInstance->OnTextureLoaded(preq->spTexture);
                            spTexture = preq->spTexture;
                        }
                        preq->Handle->spObject = spTexture;
                        BSResource::EntryDBBaseUtil::PostDemandEntryAction(preq->Handle);
                    }
                    if (preq->uiPriority > uiMaxPriority)
                        uiMaxPriority = preq->uiPriority;
                    bAnyComplete = true;
                    break;
                }
                ctx.Heap.Deallocate(preq->pInputBuffer);
                preq->spTexture->uiFlags &= ~0x10u;
                ReleaseRequest(preq);
                bReleased = true;
            }
            else
            {
                if (preq->bEscalated)
                {
                    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
                    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(StreamArrayLock);
                    unsigned int uiIndex = preq->ucStreamIndex;
                    if (Tr.GetDataFileAt(spStream, uiIndex))
                    {
                        unsigned short usFirst = preq->usFirstDesiredChunk;
                        unsigned short usLast = preq->usLastDesiredChunk;
                        for (unsigned int i = usFirst; i <= usLast; ++i)
                        {
                            StreamChunk& chunk = preq->QChunkA()[i];
                            spStream->PrefetchAt(chunk.uiSize, chunk.uiOffset, 0);
                        }
                    }
                    preq->bEscalated = false;
                }
                ctx.WaitQueue.Append(preq);
            }
            preq = pnext;
        }
        if (bAnyComplete)
        {
            for (unsigned int i = 0; i <= uiMaxPriority; ++i)
                BSTSingletonSDMBase_pinstanceS_23->FlushPostFlushNotify(i);
            AnyTextureComplete.Set();
        }
        else if (!pLowestRequest && !ctx.WaitQueue.pHead)
        {
            AnyTextureComplete.Set();
            bAnyComplete = true;
        }
        else if (ctx.WaitQueue.pHead)
        {
            BSSystemFileStreamer::Signal();
        }
        if (bLooped && bReleased)
            HasWork.Set();
    }
    bThreadActive = false;
    return 0;
}
}   // namespace ns_BSTextureStreamer_Manager_ThreadProc
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
