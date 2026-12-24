// Functions of bsmain/BSTextureStreamer in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141cb0790
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSBTreeFile_BPTree_CursorClearEach_BSTextureStreamer {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSGraphics {
struct TextureHeader;
}

namespace BSResource {
struct ID;
}

namespace BSTextureStreamer {
template <class Header>
struct NativeDesc;
}

namespace BSBTreeFile {

class MemoryPager {
public:
    void DeallocatePage(void* page);
};

template <class Value, class Key, int PageSize>
struct PGFSEDL;

template <int PageSize>
struct PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, PageSize> {
    struct Record {
        unsigned char descriptor[0x78];
        BSFixedString name;
    };

    enum : unsigned {
        PayloadSize = PageSize - 2 * sizeof(unsigned),
        KeySize = 12,  // The branch stores one resource ID per separator.
        BranchCapacity = (PayloadSize - sizeof(uint64_t)) / (KeySize + sizeof(uint64_t))
    };
};

template <class FilePolicy, class Layout, int MaxDepth>
class BPTree : public Layout {
    typedef typename Layout::Record Record;

    struct Page {
        enum : unsigned {
            LeafFlag = 0x80000000u,
            CountMask = LeafFlag - 1
        };

        union {
            unsigned char records[Layout::PayloadSize];
            struct {
                unsigned char keys[Layout::BranchCapacity][Layout::KeySize];
                uint64_t children[Layout::BranchCapacity + 1];
            } branch;
        } data;
        unsigned pageState;
        unsigned countFlags;

        // Only occupied leaf slots contain live records.
        Record& RecordAt(unsigned index)
        {
            return *reinterpret_cast<Record*>(&data.records[index * sizeof(Record)]);
        }

        Page* AsBranch()
        {
            return (countFlags & LeafFlag) ? nullptr : this;
        }
    };

    typedef Page* PagePtr;
    FilePolicy* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;

public:
    struct Cursor {
        struct PageEntry {
            PagePtr page;
            uint64_t pageIndex;

            void Assign(const uint64_t& child)
            {
                // This in-memory tree uses page addresses as child indices.
                page = reinterpret_cast<PagePtr>(child);
                pageIndex = child;
            }

            void Release(FilePolicy& pager)
            {
                pager.DeallocatePage(page);
                pageIndex = 0;
                page = nullptr;
            }
        };

        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    struct NOOPFunctor {};

    template <class Functor>
    void CursorClearEach(Cursor& arCursor, Functor& arFunctor);
};

}

namespace BSTextureStreamer {

class Pager : public BSBTreeFile::MemoryPager {};

}

typedef BSBTreeFile::PGFSEDL<
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>
    NativeTextureTreeLayout;
typedef BSBTreeFile::BPTree<BSTextureStreamer::Pager, NativeTextureTreeLayout, 16>
    NativeTextureTree;

// src: PC_PDB_2019 0x141cb0790
template <>
template <>
void NativeTextureTree::CursorClearEach<NativeTextureTree::NOOPFunctor>(
    Cursor& arCursor, NOOPFunctor& arFunctor)
{
    static_assert(sizeof(NativeTextureTree) == 32, "Texture streamer tree size");
    static_assert(sizeof(Record) == 128, "Texture record size");
    static_assert(sizeof(Page) == 4096, "Texture streamer page size");
    static_assert(sizeof(Cursor) == 328, "Texture streamer cursor size");

    if (uiDepth > 1) {
        unsigned level = 0;
        if (arCursor.PageA[0].page != pRoot) {
            arCursor.PageA[0].page = pRoot;
            arCursor.PageA[0].pageIndex = uiRootPageIndex;
        }

        // Follow the leftmost path, reusing pages already held by the cursor.
        do {
            Cursor::PageEntry& entry = arCursor.PageA[level];
            Page* branch = entry.page->AsBranch();
            if (!branch) {
                arCursor.uiPosA[level] = 0;
                ++level;
                continue;
            }

            arCursor.uiPosA[level] = 0;
            ++level;
            if (arCursor.PageA[level].pageIndex != branch->data.branch.children[0]) {
                arCursor.PageA[level].Assign(branch->data.branch.children[0]);
            }
        } while (level < uiDepth);
        --level;

        bool finished = false;
        while (!finished) {
            Cursor::PageEntry& leaf = arCursor.PageA[level];
            Page* pLeaf = leaf.page;
            const unsigned count = pLeaf->countFlags & Page::CountMask;
            for (unsigned i = 0; i < count; ++i) {
                pLeaf->RecordAt(i).~Record();
            }
            pLeaf->countFlags = Page::LeafFlag;
            leaf.Release(*pFPol);

            // Release exhausted ancestors until a sibling is available or we reach the root.
            bool descended = false;
            --level;
            do {
                unsigned next = arCursor.uiPosA[level] + 1;
                Page* page = arCursor.PageA[level].page;
                if (next <= page->countFlags) {
                    Page* branch = page->AsBranch();
                    do {
                        arCursor.uiPosA[level] = next;
                        ++level;
                        arCursor.PageA[level].Assign(branch->data.branch.children[next]);
                        branch = arCursor.PageA[level].page->AsBranch();
                        next = 0;
                    } while (branch);
                    descended = true;
                } else {
                    if (level == 0) {
                        finished = true;
                        break;
                    }
                    Cursor::PageEntry& parent = arCursor.PageA[level];
                    page->countFlags = 0;
                    parent.Release(*pFPol);
                    --level;
                }
            } while (!descended);
        }

        unsigned i = 1;
        do {
            arCursor.PageA[i].pageIndex = 0;
            arCursor.uiPosA[i] = 0;
        } while (++i < uiDepth);
    } else {
        Page* pLeaf = pRoot;
        const unsigned count = pLeaf->countFlags & Page::CountMask;
        for (unsigned i = 0; i < count; ++i) {
            pLeaf->RecordAt(i).~Record();
        }
        pLeaf->countFlags = Page::LeafFlag;
    }

    // Keep the root page as the only leaf of the empty tree.
    pRoot->countFlags = Page::LeafFlag;
    arCursor.uiDepth = 1;
    uiDepth = 1;
    uiActive = 0;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorClearEach_BSTextureStreamer
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141cb4150
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_AllocRequest {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class NiTexture : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc {
    void* Allocate(unsigned int size) const;
    void Deallocate(void* ptr) const;
};

namespace BSTextureStreamer {
    struct TextureModifyBatchNoLimit;
}

template <class T, class TAlloc, unsigned int N>
class BSTObjectArena : public TAlloc {
    friend struct BSTextureStreamer::TextureModifyBatchNoLimit;

public:
    struct Page {
        T items[N];
        Page* pNext;
    };

    void RemoveHeadPage(Page* pPage, Page*& rpNextPage, bool bDeallocate) {
        Page* pNext = rpNextPage;
        if (pPage == pAllocPage) {
            pCurAlloc = NULL;
            pFront = NULL;
            ppTailNext = &pHead;
            pAllocPage = NULL;
        } else {
            pFront = pNext->items;
        }
        if (bDeallocate) {
            TAlloc::Deallocate(pPage);
            pHead = pNext;
        } else {
            rpNextPage = pFreePages;
            pFreePages = pHead;
            pHead = pNext;
        }
    }

    __forceinline void Clear(bool bDeallocate) {
        if (uiSize != 0) {
            do {
                pFront->~T();
                Page* pPage = pHead;
                ++pFront;
                if (pFront >= pPage->items + N) {
                    RemoveHeadPage(pPage, pPage->pNext, bDeallocate);
                }
            } while (--uiSize != 0);
        }
        while (pHead != NULL) {
            Page* pNext = pHead->pNext;
            if (pHead == pAllocPage) {
                pCurAlloc = NULL;
                pFront = NULL;
                ppTailNext = &pHead;
                pAllocPage = NULL;
            } else {
                pFront = (T*)pNext;
            }
            pHead->pNext = pFreePages;
            pFreePages = pHead;
            pHead = pNext;
        }
        ppTailNext = &pHead;
        pAllocPage = NULL;
        pCurAlloc = NULL;
        pFront = NULL;
        if (bDeallocate) {
            while (pFreePages) {
                Page* pNext = pFreePages->pNext;
                TAlloc::Deallocate(pFreePages);
                pFreePages = pNext;
            }
        }
    }

private:
    void* Reserve();

public:
    Page* pHead;
    Page** ppTailNext;
    Page* pAllocPage;
    Page* pFreePages;
    T* pCurAlloc;
    T* pFront;
    unsigned int uiSize;
};

namespace BSTextureDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    template <class T, class TArgs>
    class Entry : public EntryBase {
    };

    template <class T>
    class EntryQueue {
    public:
        void Push(T* pEntry);
        uint64_t queueWords[3];
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class TTraits>
    class EntryDB {
    public:
        typedef Entry<NiPointer<NiTexture>, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs> EntryType;

        enum { kQueueCount = 64 };

        void Release(EntryType* pEntry) {
            if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
                unsigned int uiIndex = uiActiveQueue + 63;
                uiIndex &= 0x3F;
                ReleaseQueues[uiIndex].Push(pEntry);
            }
        }

        EntryQueue<EntryType>& GetReleaseQueue(const unsigned int& ruiIndex) {
            return ReleaseQueues[ruiIndex];
        }

        uint8_t baseStorage[0x22700];
        EntryQueue<EntryType> ReleaseQueues[64];
        volatile unsigned int uiActiveQueue;
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        ~RHandleType();
        TEntry* pEntry;
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_23;

namespace BSResource {
    template <class TEntry, class TDB>
    inline RHandleType<TEntry, TDB>::~RHandleType() {
        if (pEntry) {
            BSTSingletonSDMBase_pinstanceS_23->Release(pEntry);
        }
    }
}

namespace BSGraphics {
    struct TextureHeader {
        uint8_t headerStorage[0x78];
    };
}

namespace BSTextureStreamer {
    enum TextureRequestType {
        TRT_LOAD = 0
    };

    template <class T>
    struct NativeDesc {
        T Header;
        BSFixedString Name;
    };

    struct TextureRequest {
        TextureRequest(bool bEscalated) throw();   // Q14: no-throw keeps the placement-new tail call
        __forceinline ~TextureRequest() throw() {}   // Q14: no-throw keeps the inlined arena destruction free of an exception frame

        NativeDesc<BSGraphics::TextureHeader> Desc;
        unsigned int uiUncompressedSizesA[4];
        unsigned __int64 uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        BSResource::RHandleType<
            BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
            BSResource::EntryDB<BSTextureDB::DBTraits>
        > Handle;
        NiPointer<NiTexture> spTexture;
        BSFixedString Name;
        volatile unsigned int* puiUserTag;
        void* pInputBuffer;
        unsigned int uiMinLODOrSlice;
        unsigned int uiPriority;
        unsigned int uiReqID;
        unsigned int uiTotalLoadSize;
        volatile unsigned int uiIoTag;
        unsigned int uiIoTagValue;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
        TextureRequestType eType;
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bEscalated;
        bool bQueueAllocated;
        bool bNeedTagSignal;
        bool bDegradeInProgress;
    };

    struct TextureModifyBatch {
        virtual ~TextureModifyBatch();
        uint64_t batchMembers[2];
    };

    struct TextureModifyBatchNoLimit : public TextureModifyBatch {
    private:
        virtual TextureRequest* AllocRequest();

    public:
        BSTObjectArena<TextureRequest, BSTObjectArenaHeapAlloc, 512> TextureRequestArena;
        TextureRequest* pAvailRequests;
        TextureRequest* pPendingDegradeRequests;
        bool bCleanupPassPending;
    };
}

// src: PC_PDB_2019 0x141cb4150
BSTextureStreamer::TextureRequest* BSTextureStreamer::TextureModifyBatchNoLimit::AllocRequest() {
    TextureRequest* pResult = NULL;
    if (bCleanupPassPending) {
        TextureRequest* pRequest = pPendingDegradeRequests;
        while (pRequest && !pRequest->bDegradeInProgress) {
            pPendingDegradeRequests = pRequest->pAuxBatchLink;
            pRequest->pAuxBatchLink = NULL;
            pRequest = pPendingDegradeRequests;
        }
        if (!pPendingDegradeRequests) {
            TextureRequestArena.Clear(false);
            pAvailRequests = NULL;
        }
        bCleanupPassPending = false;
    }

    if (pPendingDegradeRequests && !pPendingDegradeRequests->bDegradeInProgress) {
        pResult = pPendingDegradeRequests;
        pPendingDegradeRequests = pResult->pAuxBatchLink;
    } else if (pAvailRequests) {
        pResult = pAvailRequests;
        pAvailRequests = pResult->pAuxBatchLink;
    } else {
        void* pMem = TextureRequestArena.Reserve();
        if (pMem) {
            pResult = new (pMem) TextureRequest(false);
        }
    }
    return pResult;
}
}   // namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_AllocRequest
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
