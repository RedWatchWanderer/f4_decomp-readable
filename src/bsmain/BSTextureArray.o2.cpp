// Functions of bsmain/BSTextureArray in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include <string.h>
#include <new>

// @f4 0x141cec150
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTextureArray_MasterTexture_GetVirtualIndex {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Names and layouts: PC_PDB_2019 (BSTextureArray::MasterTexture, BSResource::ID and the B+ tree of virtual indices).
namespace BSResource
{
    struct FileID
    {
        // the file and extension hashes are one 64-bit key
        FileID& operator=(const FileID& arRhs)
        {
            const uint64_t uiKey = (static_cast<uint64_t>(arRhs.uiExt) << 32) | arRhs.uiFile;
            uiFile = static_cast<uint32_t>(uiKey);
            uiExt = static_cast<uint32_t>(uiKey >> 32);
            return *this;
        }

        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        ID() { uiFile = 0; uiExt = 0; uiDir = 0; }
        ID(const ID& arRhs)
        {
            uiFile = arRhs.uiFile;
            uiExt = arRhs.uiExt;
            uiDir = arRhs.uiDir;
        }
        ID& operator=(const ID& arRhs)
        {
            uiDir = arRhs.uiDir;
            FileID::operator=(arRhs);
            return *this;
        }

        uint32_t uiDir;
    };
}

namespace BSTextureStreamer
{
    bool RequestPrefetch(const BSResource::ID& arID, uint32_t auiMinLOD, uint32_t auiPriority);
}

// the renderer's frame counter
extern uint32_t BSGraphics_gState_uiFrameID;

namespace BSBTreeFile
{
    class MemoryPager
    {
    public:
        bool AllocatePage(void*& page, uint64_t& index);
        uint32_t uiPageSize;
    };
}

namespace BSTextureArray
{
    class PagerType : public BSBTreeFile::MemoryPager
    {
    };
}


namespace BSBTreeFile
{
// The final word of each 2048-byte page holds its active count and leaf flag.
template<class Key, unsigned int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        uint32_t QActiveCount() const { return uiFlags; }

        template<class PagePtr> bool GetLeft(uint32_t auiPos, PagePtr& arLeft) const
        {
            return auiPos ? (arLeft.pV = reinterpret_cast<void*>(uiPageIndexA[auiPos - 1]), true) : false;
        }

        template<class PagePtr> bool GetRight(uint32_t auiPos, PagePtr& arRight) const
        {
            return auiPos + 1 <= QActiveCount() ? (arRight.pV = reinterpret_cast<void*>(uiPageIndexA[auiPos + 1]), true) : false;
        }

        Key KeyA[100];
        uint64_t uiPageIndexA[101];
        uint64_t unk7D8, unk7E0, unk7E8, unk7F0;
        uint32_t unk7F8, uiFlags;
    };

};

template<class EntryType, class Key, unsigned int PageSize>
struct PGFSEDL
{
    typedef EntryType Value;
    typedef typename PageBasics<Key, PageSize>::InteriorNode InteriorNode;
    struct LeafNode
    {
        uint32_t QActiveCount() const { return uiFlags & 0x7fffffff; }
        void SetActiveCount(uint32_t auiCount) { uiFlags = auiCount | 0x80000000; }

        EntryType EntryA[126];
        uint64_t unk7E0, unk7E8, unk7F0;
        uint32_t unk7F8, uiFlags;
    };

    static bool BalancedInsert(LeafNode* __restrict left, LeafNode* __restrict right, LeafNode* __restrict node,
                               const Value& entry, uint32_t pos, InteriorNode* __restrict parent,
                               uint32_t parentPos, uint32_t& dirtyFlags);
    static void InsertSplit(LeafNode* __restrict left, LeafNode* __restrict right, const Value& entry,
                            uint32_t pos, Key& key);
};

template<class Pager, class Pages, unsigned int Depth>
class BPTree
{
public:
    typedef typename Pages::Value IDToVirtualEntry;
    typedef typename Pages::LeafNode LeafNode;
    typedef typename Pages::InteriorNode InteriorNode;
    struct PagePtr
    {
        PagePtr() : pV(0) {}

        union
        {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };

        PageEntry PageA[Depth];
        uint32_t uiPosA[Depth];
        uint32_t uiDepth;
    };


    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;

    bool CursorGoto(Cursor& cursor, const BSResource::ID& id) const;

private:
    bool CursorInsertSplitNonRoot(Cursor& cursor, LeafNode* page, const IDToVirtualEntry& entry,
                                  uint32_t pos, uint32_t parentPos);
    void NewRoot(const BSResource::ID& key, uint64_t pageIndex);

public:
    bool GetVirtualIndex(const Cursor& arCursor, uint32_t& aruiVirtualIndex) const
    {
        if (arCursor.uiDepth == uiDepth)
        {
            const uint32_t uiLevel = uiDepth - 1;
            const LeafNode* pPage = arCursor.PageA[uiLevel].pPage.pLN;
            const uint32_t uiPos = arCursor.uiPosA[uiLevel];
            const bool bFound = uiPos < pPage->QActiveCount();
            if (bFound)
                aruiVirtualIndex = pPage->EntryA[uiPos].uiVirtualIndex;
            return bFound;
        }
        return false;
    }

    __forceinline bool BalancedInsert(const Cursor& arCursor, uint32_t auiParentLevel, LeafNode* apPage, const IDToVirtualEntry& arEntry,
                        uint32_t auiPos) const
    {
        PagePtr Left;
        PagePtr Right;
        InteriorNode* pParent = arCursor.PageA[auiParentLevel].pPage.pIN;
        const uint32_t uiParentPos = arCursor.uiPosA[auiParentLevel];
        bool bInserted = false;
        const uint32_t uiSiblings = pParent->GetLeft(uiParentPos, Left);
        const uint32_t bHasRight = pParent->GetRight(uiParentPos, Right);
        if (uiSiblings + bHasRight)
        {
            uint32_t uiDirtyFlags;
            bInserted = Pages::BalancedInsert(Left.pLN, Right.pLN, apPage, arEntry, auiPos, pParent, uiParentPos, uiDirtyFlags);
        }
        return bInserted;
    }

    __forceinline bool CursorInsertNonRoot(Cursor& arCursor, LeafNode* apPage, const IDToVirtualEntry& arEntry, uint32_t auiPos,
                                           uint32_t auiLevel)
    {
        const uint32_t uiParentLevel = auiLevel - 1;
        bool bInserted = BalancedInsert(arCursor, uiParentLevel, apPage, arEntry, auiPos);
        if (!bInserted)
            bInserted = CursorInsertSplitNonRoot(arCursor, apPage, arEntry, auiPos, uiParentLevel);
        return bInserted;
    }

    __forceinline void CursorInsert(Cursor& arCursor, const BSResource::ID& arID, uint32_t auiVirtualIndex)
    {
        const IDToVirtualEntry Entry(arID, auiVirtualIndex);
        const BSResource::ID ID(arID);
        if (arCursor.uiDepth != uiDepth)
            return;

        const uint32_t uiLevel = arCursor.uiDepth - 1;
        const uint32_t uiPos = arCursor.uiPosA[uiLevel];
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        const uint32_t uiCount = pPage.pLN->QActiveCount();
        bool bInserted = false;
        if (uiCount < 126)
        {
            const uint32_t uiMove = uiCount - uiPos;
            if (uiMove)
            {
                IDToVirtualEntry* pSlot = &pPage.pLN->EntryA[uiPos];
                const uint32_t uiBytes = uiMove * static_cast<uint32_t>(sizeof(IDToVirtualEntry));
                memmove_s(pSlot + 1, uiBytes, pSlot, uiBytes);
            }
            if (&pPage.pLN->EntryA[uiPos])
            {
                if (IDToVirtualEntry* pEntry = &pPage.pLN->EntryA[uiPos])
                    new (pEntry) IDToVirtualEntry(ID, auiVirtualIndex);
            }
            pPage.pLN->SetActiveCount(uiCount + 1);
            bInserted = true;
        }
        else if (uiLevel)
        {
            bInserted = CursorInsertNonRoot(arCursor, pPage.pLN, Entry, uiPos, uiLevel);
        }
        else
        {
            BSResource::ID NewKey;
            uint64_t uiNewPageIndex = 0;
            void* pNewPage = 0;
            if (pFPol->AllocatePage(pNewPage, uiNewPageIndex))
            {
                Pages::InsertSplit(static_cast<LeafNode*>(pNewPage), pPage.pLN, Entry, uiPos, NewKey);
                NewRoot(NewKey, uiNewPageIndex);
                bInserted = true;
            }
        }
        if (bInserted)
            ++uiActive;
    }
};

}
template <class T>
struct VirtualArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    void RemoveLast() { --size; }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> Functor(this);
        return BSTArrayBase::AddUninitialized(Functor, QAllocSize(), sizeof(T));
    }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

namespace BSTextureArray
{
    struct Info
    {
        uint32_t uiWidth;
        uint32_t uiHeight;
        uint32_t uiFormat;
        uint32_t uiUserKey;
    };

    // stand-in for NiTexture (its NiObject part is the vtable and the reference count)
    class NiTextureBase
    {
    public:
        virtual ~NiTextureBase();

        uint32_t m_uiRefCount;
        const char* m_kName;
        uint32_t uiFlags;
        NiTextureBase* m_pkPrev;
        NiTextureBase* m_pkNext;
        void* spStream;
        void* pRendererTexture;
        uint8_t DesiredDegradeLevel;
        uint8_t SavedDegradeLevel;
        bool m_bIsDDX : 1;
        bool m_bIsSRGB : 1;
    };

    class Texture : public NiTextureBase
    {
    public:
        float* pfLODLevel;
        void* pLODLevelsBuffer;
        bool bDirty;
    };

    class MasterTexture : public Texture
    {
    public:
        struct IDToVirtualEntry
        {
            IDToVirtualEntry(const BSResource::ID& arID, uint32_t auiVirtualIndex) : ID(arID), uiVirtualIndex(auiVirtualIndex) {}

            BSResource::ID ID;
            uint32_t uiVirtualIndex;
        };

        typedef BSBTreeFile::PGFSEDL<IDToVirtualEntry, BSResource::ID, 2048> PageLayout;
        typedef BSBTreeFile::BPTree<PagerType, PageLayout, 7> Tree;
        typedef Tree::Cursor TreeCursor;

        struct PhysicalEntry;

        struct VirtualToPhysicalEntry
        {
            VirtualToPhysicalEntry(const BSResource::ID& arID)
                : ID(arID), uiRefCount(0), pEntry(0), uiPriority(0x7fffffff), uiLastPrefetchFrame(0) {}

            BSResource::ID ID;
            uint32_t uiRefCount;
            PhysicalEntry* pEntry;
            uint32_t uiPriority;
            uint32_t uiLastPrefetchFrame;
        };

    private:
        uint32_t GetVirtualIndex(const BSResource::ID& arID, bool abPrefetch) throw();

        TreeCursor Cursor;
        Info CreationInfo;
        PagerType Pg;
        Tree IDToVirtualTree;
        VirtualArray<VirtualToPhysicalEntry> VirtualToPhysicalA;
        VirtualArray<uint32_t> VirtualPriorizedA;
        VirtualArray<uint32_t> VirtualAvailableA;
        PhysicalEntry* PhysicalEntryA;
        PhysicalEntry* pFree;
        PhysicalEntry* pLRU;
        MasterTexture* pNext;
        BSReadWriteLock Lock;
        uint32_t uiTotalEntry;
        uint32_t uiUsedSlices;
        bool bMappingPending;
    };
}

static_assert(sizeof(BSTextureArray::MasterTexture) == 424, "Master texture size");

// src: PC_PDB_2019 0x141cec150
uint32_t BSTextureArray::MasterTexture::GetVirtualIndex(const BSResource::ID& arID, bool abPrefetch) throw()
{
    uint32_t uiVirtualIndex;
    if (!IDToVirtualTree.CursorGoto(Cursor, arID) || !IDToVirtualTree.GetVirtualIndex(Cursor, uiVirtualIndex))
    {
        VirtualArray<uint32_t>& rAvailable = VirtualAvailableA;
        if (rAvailable.size)
        {
            uiVirtualIndex = rAvailable[rAvailable.size - 1];
            VirtualAvailableA.RemoveLast();
            VirtualToPhysicalA[uiVirtualIndex].ID = arID;
            VirtualToPhysicalA[uiVirtualIndex].uiRefCount = 0;
            VirtualToPhysicalA[uiVirtualIndex].pEntry = 0;
            VirtualToPhysicalA[uiVirtualIndex].uiPriority = 0x7fffffff;
            VirtualToPhysicalA[uiVirtualIndex].uiLastPrefetchFrame = 0;
        }
        else
        {
            uiVirtualIndex = VirtualToPhysicalA.Add(VirtualToPhysicalEntry(arID));
        }
        IDToVirtualTree.CursorInsert(Cursor, arID, uiVirtualIndex);
        if (abPrefetch)
        {
            VirtualToPhysicalA[uiVirtualIndex].uiLastPrefetchFrame = BSGraphics_gState_uiFrameID;
            BSTextureStreamer::RequestPrefetch(arID, 0, 2);
        }
    }
    ++VirtualToPhysicalA[uiVirtualIndex].uiRefCount;
    return uiVirtualIndex;
}
}   // namespace ns_BSTextureArray_MasterTexture_GetVirtualIndex
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141cf04d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTextureArray_MasterTexture_UpdateVirtualPriority {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// a lock with many readers and one writer
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // +0x00
    volatile uint32_t uiLock;   // +0x04
};

// holds a write lock for a scope
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    void Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(QBuffer()) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

namespace BSBTreeFile
{
    // a B+ tree over pages (layout only)
    template <class Pager, class PageType, uint32_t Order>
    class BPTree
    {
    public:
        // a position in the tree (layout only)
        struct Cursor
        {
            uint64_t uiPage00, uiPage08, uiPage10, uiPage18, uiPage20, uiPage28, uiPage30;
            uint64_t uiPage38, uiPage40, uiPage48, uiPage58, uiPage60, uiPage68, uiPage70;
            uint32_t uiPos70, uiPos74, uiPos78, uiPos7c, uiPos80, uiPos84, uiPos88;
            uint32_t uiDepth;
        };

        Pager* pFPol;               // +0x00
        void* pRoot;                // +0x08
        uint64_t uiRootPageIndex;   // +0x10
        uint32_t uiActive;          // +0x18
        uint32_t uiDepth;           // +0x1c
    };

    template <class Entry, class Key, uint32_t PageSize>
    struct PGFSEDL;
}

namespace BSResource
{
    struct ID;
}

namespace BSTextureArray
{
    struct Info
    {
        uint32_t uiWidth;       // +0x00
        uint32_t uiHeight;      // +0x04
        uint32_t uiFormat;      // +0x08
        uint32_t uiUserKey;     // +0x0c
    };

    // pages the tree in and out (layout only)
    class PagerType
    {
    public:
        void* pFile;
    };

    // a texture of the array (layout only)
    class Texture
    {
    public:
        virtual ~Texture();

        uint64_t uiUnk08;
        uint64_t uiUnk10;
        uint64_t uiUnk18;
        uint64_t uiUnk20;
        uint64_t uiUnk28;
        uint64_t uiUnk30;
        uint64_t uiUnk38;
        uint64_t uiUnk40;
        uint64_t uiUnk48;
        uint64_t uiUnk50;
        uint64_t uiUnk58;
    };

    class MasterTexture;

    class MasterTextureDB
    {
    public:
        void AddToPendingMappings(MasterTexture* apTexture);
    };

    class MasterTexture : public Texture
    {
    public:
        struct IDToVirtualEntry;

        // where one virtual texture lives (layout only)
        struct VirtualToPhysicalEntry
        {
            uint64_t uiUnk00;
            uint64_t uiUnk08;
            uint64_t uiUnk10;
            uint32_t uiPriority;    // +0x18 (high bit: queued)
            uint32_t uiUnk1C;
        };

        struct PhysicalEntry;

        virtual void UpdateVirtualPriority(uint32_t auiPriority, const uint32_t* apIndexArray, uint32_t auiCount);

        typedef BSBTreeFile::BPTree<PagerType, BSBTreeFile::PGFSEDL<IDToVirtualEntry, BSResource::ID, 2048>, 7> IDToVirtualTreeType;

        IDToVirtualTreeType::Cursor Cursor;                                         // +0x60
        Info CreationInfo;                                                          // +0xf0
        PagerType Pg;                                                               // +0x100
        IDToVirtualTreeType IDToVirtualTree;                                        // +0x108
        BSTArray<VirtualToPhysicalEntry, BSTArrayHeapAllocator> VirtualToPhysicalA; // +0x128
        BSTArray<uint32_t, BSTArrayHeapAllocator> VirtualPriorizedA;                // +0x140
        BSTArray<uint32_t, BSTArrayHeapAllocator> VirtualAvailableA;                // +0x158
        PhysicalEntry* PhysicalEntryA;                                              // +0x170
        PhysicalEntry* pFree;                                                       // +0x178
        PhysicalEntry* pLRU;                                                        // +0x180
        MasterTexture* pNext;                                                       // +0x188
        BSReadWriteLock Lock;                                                       // +0x190
        uint32_t uiTotalEntry;                                                      // +0x198
        uint32_t uiUsedSlices;                                                      // +0x19c
        bool bMappingPending;                                                       // +0x1a0
    };
}

// the texture database singleton (MasterTextureDB::pinstanceS)
extern BSTextureArray::MasterTextureDB* BSTSingletonSDMBase_pinstanceS_349;

// src: PC_PDB_2019 0x141cf04d0
void BSTextureArray::MasterTexture::UpdateVirtualPriority(uint32_t auiPriority, const uint32_t* apIndexArray, uint32_t auiCount) throw()
{
    if (auiCount)
    {
        bool bWasPending;
        {
            BSAutoWriteLock kLock(&Lock);
            for (uint32_t i = 0; i < auiCount; ++i)
            {
                uint32_t uiIndex = apIndexArray[i];
                VirtualToPhysicalEntry& rEntry = VirtualToPhysicalA[uiIndex];
                if ((rEntry.uiPriority & 0x7fffffff) > auiPriority)
                {
                    if (!(rEntry.uiPriority & 0x80000000))
                        VirtualPriorizedA.Add(uiIndex);
                    rEntry.uiPriority = auiPriority | 0x80000000;
                }
            }
            bWasPending = bMappingPending;
            bMappingPending = true;
        }
        if (!bWasPending)
            BSTSingletonSDMBase_pinstanceS_349->AddToPendingMappings(this);
    }
}
}   // namespace ns_BSTextureArray_MasterTexture_UpdateVirtualPriority
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
