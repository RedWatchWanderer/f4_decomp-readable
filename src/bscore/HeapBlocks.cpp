// Functions of bscore/HeapBlocks in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include "types/HeapBlock.h"

// @f4 0x141b1f5f0  bscore/HeapBlocks.cpp:25
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt0And10And18And8(HeapBlock* fields, uint64_t aiSize) {
    fields->uiMemSize = aiSize;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(fields) + 16) = 0;
    fields->pNextFree = nullptr;
    fields->pPrevious = nullptr;
}

// @f4 0x141b1f610  bscore/HeapBlocks.cpp:43
class Slot {
public:
    uint64_t uiMemSize;
    uint64_t pPrevious;
    uint64_t FreeOrUsed;
    uint64_t pNextFree;
};

void HeapBlock_InitAsFree(Slot* obj, uint64_t aiSize)
{
    obj->uiMemSize = aiSize | 0x4000000000000000ULL;
    obj->FreeOrUsed = 0;
    obj->pNextFree = 0;
    obj->pPrevious = 0;
}

// @f4 0x141b1f640  bscore/HeapBlocks.cpp:69
// Returns zero.
int HeapBlock_VerifyMemoryCommitted(const HeapBlock* apBlock, unsigned __int64 auiExpectedSize, unsigned int auiPageSize)
{
    return 0;
}

// @f4 0x141b1f650  bscore/HeapBlocks.cpp:533
namespace ns_HeapBlockFreeHead_TreeInsert {
class HeapBlock {
public:
    uint64_t uiMemSize;
    HeapBlock* pPrevious;
    union {
        HeapBlock* previousFree; // inferred from the equal-size list
    } FreeOrUsed;
    HeapBlock* pNextFree;
};

struct TaggedRBNode_141b1ffe0;
struct TaggedRBNode_141b20130;
bool FixupTaggedRBInsertLeft_141b1ffe0(TaggedRBNode_141b1ffe0*&, TaggedRBNode_141b1ffe0*&,
    TaggedRBNode_141b1ffe0*&, TaggedRBNode_141b1ffe0*);
bool FixupTaggedRBInsertRight_141b20130(TaggedRBNode_141b20130*&, TaggedRBNode_141b20130*&,
    TaggedRBNode_141b20130*&, TaggedRBNode_141b20130*);

class HeapBlockFreeHead : public HeapBlock {
public:
    uint64_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;
    HeapBlockFreeHead** ppRoot;

    static void TreeInsert(HeapBlockFreeHead*& arpTreeRoot, HeapBlock* apInsertBlock);
};

// src: PC_PDB_2019 0x141b1f650
void HeapBlockFreeHead::TreeInsert(HeapBlockFreeHead*& arpTreeRoot, HeapBlock* apInsertBlock)
{
    const uint64_t headBit = 1ULL << 63;
    const uint64_t sizeMask = (1ULL << 61) - 1;
    HeapBlockFreeHead* pcurrent = arpTreeRoot;
    if (!pcurrent) {
        HeapBlockFreeHead* head = static_cast<HeapBlockFreeHead*>(apInsertBlock);
        head->uiParentPtrAndBlackBit = 1;
        head->ppRoot = &arpTreeRoot;
        head->uiMemSize |= headBit;
        head->pLeftChild = 0;
        head->pRightChild = 0;
        arpTreeRoot = head;
        return;
    }

    const uint64_t size = apInsertBlock->uiMemSize & sizeMask;
    HeapBlockFreeHead* pparent;
    HeapBlockFreeHead* parentForFixup;
    bool linked = false;
    do {
        const uint64_t currentSize = pcurrent->uiMemSize & sizeMask;
        pparent = pcurrent;
        parentForFixup = pcurrent;
        if (size < currentSize)
            pcurrent = pcurrent->pLeftChild;
        else if (size > currentSize)
            pcurrent = pcurrent->pRightChild;
        else {
            apInsertBlock->FreeOrUsed.previousFree = pcurrent;
            HeapBlock* next = pcurrent->pNextFree;
            linked = true;
            apInsertBlock->pNextFree = next;
            if (apInsertBlock->pNextFree)
                apInsertBlock->pNextFree->FreeOrUsed.previousFree = apInsertBlock;
            pcurrent->pNextFree = apInsertBlock;
        }
    } while (pcurrent && !linked);
    if (linked)
        return;

    HeapBlockFreeHead* head = static_cast<HeapBlockFreeHead*>(apInsertBlock);
    HeapBlockFreeHead* headForFixup = head;
    head->uiMemSize |= headBit;
    head->pLeftChild = 0;
    head->pRightChild = 0;
    head->uiParentPtrAndBlackBit = reinterpret_cast<uint64_t>(pparent) & ~1ULL;
    headForFixup->ppRoot = &arpTreeRoot;
    if (size < (pparent->uiMemSize & sizeMask))
        pparent->pLeftChild = head;
    else
        pparent->pRightChild = head;

    if (~pparent->uiParentPtrAndBlackBit & 1) {
        for (;;) {
            HeapBlockFreeHead* pgrandparent = reinterpret_cast<HeapBlockFreeHead*>(pparent->uiParentPtrAndBlackBit & ~1ULL);
            bool done;
            if (pparent == pgrandparent->pLeftChild) {
                typedef TaggedRBNode_141b1ffe0 Node;
                done = FixupTaggedRBInsertLeft_141b1ffe0(reinterpret_cast<Node*&>(arpTreeRoot),
                    reinterpret_cast<Node*&>(headForFixup), reinterpret_cast<Node*&>(parentForFixup), reinterpret_cast<Node*>(pgrandparent));
            } else {
                typedef TaggedRBNode_141b20130 Node;
                done = FixupTaggedRBInsertRight_141b20130(reinterpret_cast<Node*&>(arpTreeRoot),
                    reinterpret_cast<Node*&>(headForFixup), reinterpret_cast<Node*&>(parentForFixup), reinterpret_cast<Node*>(pgrandparent));
            }
            if (done)
                break;
            pparent = parentForFixup;
        }
    }
}
}   // namespace ns_HeapBlockFreeHead_TreeInsert

// @f4 0x141b1f780  bscore/HeapBlocks.cpp:639
namespace ns_HeapBlockFreeHead_TreeRemove {
struct HeapBlock {
  size_t flags;
  HeapBlock *previous;
};
struct FreeListBlock : HeapBlock {
  FreeListBlock *FreeOrUsed, *pNextFree;
  void unlink() {
    FreeListBlock *p = FreeOrUsed, *n = pNextFree;
    if (p)
      p->pNextFree = n;
    if (n)
      n->FreeOrUsed = p;
    FreeOrUsed = 0;
    pNextFree = 0;
  }
};
struct HeapBlockFreeHead : FreeListBlock {
  unsigned __int64 uiParentPtrAndBlackBit;
  HeapBlockFreeHead *pLeftChild, *pRightChild;
  HeapBlockFreeHead **ppRoot;

  bool black() const { return (uiParentPtrAndBlackBit & 1) != 0; }
  void color(bool value) {
    if (value)
      uiParentPtrAndBlackBit |= 1;
    else
      uiParentPtrAndBlackBit &= ~1ull;
  }
  HeapBlockFreeHead *parent() const {
    return reinterpret_cast<HeapBlockFreeHead *>(uiParentPtrAndBlackBit & ~1ull);
  }
  void parent(HeapBlockFreeHead *p) {
    uiParentPtrAndBlackBit &= 1;
    uiParentPtrAndBlackBit |= reinterpret_cast<unsigned __int64>(p);
  }
};
extern void ReplaceTreeNode(HeapBlockFreeHead **, HeapBlockFreeHead *, HeapBlockFreeHead *);
extern bool RebalanceAfterRemove_LeftRight(HeapBlockFreeHead **, HeapBlockFreeHead *&, HeapBlockFreeHead *&);
extern bool RebalanceAfterRemove_RightLeft(HeapBlockFreeHead **, HeapBlockFreeHead *&, HeapBlockFreeHead *&);

// src: MemoryHeap teardown removes a free block from its list or tree.
void HeapBlockFreeHead_TreeRemove(FreeListBlock *apRemoveBlock) {
  if ((apRemoveBlock->flags & (3ull << 62)) != (3ull << 62)) {
    apRemoveBlock->unlink();
    return;
  }
  HeapBlockFreeHead *block = static_cast<HeapBlockFreeHead *>(apRemoveBlock);
  HeapBlockFreeHead **pptreeRoot = block->ppRoot;
  if (block->pNextFree) {
    ReplaceTreeNode(pptreeRoot, block, static_cast<HeapBlockFreeHead *>(block->pNextFree));
    block->unlink();
    return;
  }
  if (block->FreeOrUsed) {
    ReplaceTreeNode(pptreeRoot, block, static_cast<HeapBlockFreeHead *>(block->FreeOrUsed));
    block->unlink();
    return;
  }
  HeapBlockFreeHead *replacement = block;
  bool removedBlack = block->black();
  HeapBlockFreeHead *child, *parent;
  HeapBlockFreeHead *nextChild, *pparent;
  HeapBlockFreeHead *left = block->pLeftChild, *right;
  if (!left)
    nextChild = child = block->pRightChild;
  else if (!(right = block->pRightChild))
    nextChild = child = left;
  else {
    replacement = right;
    while (replacement->pLeftChild)
      replacement = replacement->pLeftChild;
    nextChild = child = replacement->pRightChild;
  }
  if (replacement == block) {
    pparent = parent = block->parent();
    if (child)
      child->parent(parent);
    if (parent) {
      if (block == parent->pLeftChild)
        parent->pLeftChild = child;
      else
        parent->pRightChild = child;
    } else
      *pptreeRoot = child;
  } else {
    left->parent(replacement);
    replacement->pLeftChild = left;
    if (right == replacement)
      pparent = parent = replacement;
    else {
      pparent = parent = replacement->parent();
      if (child)
        child->parent(parent);
      parent->pLeftChild = child;
      replacement->pRightChild = right;
      right->parent(replacement);
    }
    HeapBlockFreeHead *oldParent = block->parent();
    if (oldParent) {
      if (block == oldParent->pLeftChild)
        oldParent->pLeftChild = replacement;
      else
        oldParent->pRightChild = replacement;
    } else
      *pptreeRoot = replacement;
    replacement->parent(oldParent);
    bool wasBlack = replacement->black();
    replacement->color(removedBlack);
    removedBlack = wasBlack;
  }
  block->flags &= ~(1ull << 63);
  if (removedBlack) {
    // The fixup updates both cursors. On completion only the child needs
    // recoloring.
    bool done = false;
    while (!done && child != *pptreeRoot && (!child || child->black())) {
      if (child == parent->pLeftChild)
        done = RebalanceAfterRemove_LeftRight(pptreeRoot, nextChild, pparent);
      else
        done = RebalanceAfterRemove_RightLeft(pptreeRoot, nextChild, pparent);
      if (done)
        child = nextChild;
      else {
        parent = pparent;
        child = nextChild;
      }
    }
    if (child)
      child->color(true);
  }
}
}   // namespace ns_HeapBlockFreeHead_TreeRemove

// @f4 0x141b1f9f0  bscore/HeapBlocks.cpp:830
// A node of the free-block tree.  src: PDB 1.10.155 (name)
class HeapBlockFreeHead {
public:
    // Finds the smallest block whose key is at least `key`.  src: PC_PDB_2019 0x141b1f9f0
    static HeapBlockFreeHead* TreeSearch(HeapBlockFreeHead* apTreeRoot, uint64_t auiMinimumSize);

    uint64_t uiMemSize;            // +0x00
    uint8_t m_pad008[0x20];
    HeapBlockFreeHead* pLeftChild;    // +0x28
    HeapBlockFreeHead* pRightChild;   // +0x30
};

// Best-fit lookup: the smallest key at or above `key`.
HeapBlockFreeHead* HeapBlockFreeHead::TreeSearch(HeapBlockFreeHead* apTreeRoot, uint64_t auiMinimumSize)
{
    HeapBlockFreeHead* found = 0;
    uint64_t best = (uint64_t)-1;

    while (apTreeRoot)
    {
        if (best == auiMinimumSize)
            break;

        uint64_t k = apTreeRoot->uiMemSize & 0x1fffffffffffffffULL;

        if (auiMinimumSize <= k && k < best)
        {
            found = apTreeRoot;
            best = k;
        }

        if (auiMinimumSize < k)
            apTreeRoot = apTreeRoot->pLeftChild;
        else if (auiMinimumSize > k)
            apTreeRoot = apTreeRoot->pRightChild;
    }

    return found;
}

// @f4 0x141b1fa50  bscore/HeapBlocks.cpp:861
HeapBlockFreeHead* Iterate_RightLeft(HeapBlockFreeHead*);

HeapBlockFreeHead* HeapBlockFreeHead_GetPredecessor(HeapBlockFreeHead* apNode)
{
    return Iterate_RightLeft(apNode);
}

// @f4 0x141b1fa60  bscore/HeapBlocks.cpp:870
HeapBlockFreeHead* Iterate_LeftRight();

HeapBlockFreeHead* HeapBlockFreeHead_GetSuccessor(void)
{
    return Iterate_LeftRight();
}

// @f4 0x141b1fa70  bscore/HeapBlocks.cpp:478
namespace ns_ReplaceTreeNode {
struct Tree_141b1fa70;

struct HeapBlockFreeHead
{
    uint64_t uiMemSize;            // 0x00: top bit = linked flag
    char pad08[0x18];
    uint64_t uiParentPtrAndBlackBit;    // 0x20
    HeapBlockFreeHead* pLeftChild;       // 0x28
    HeapBlockFreeHead* pRightChild;      // 0x30
    Tree_141b1fa70* ppRoot;       // 0x38

    bool IsRed() const { return (uiParentPtrAndBlackBit & 1) != 0; }
    HeapBlockFreeHead* Parent() const { return (HeapBlockFreeHead*)(uiParentPtrAndBlackBit & ~(uint64_t)1); }
    void SetColor(bool red) { uiParentPtrAndBlackBit = red ? (uiParentPtrAndBlackBit | 1) : (uiParentPtrAndBlackBit & ~(uint64_t)1); }
    void SetParent(HeapBlockFreeHead* p) { uiParentPtrAndBlackBit = (uiParentPtrAndBlackBit & 1) | (uint64_t)p; }
};

struct Tree_141b1fa70
{
    HeapBlockFreeHead* root;
};

void ReplaceTreeNode(Tree_141b1fa70* arpTreeRoot, HeapBlockFreeHead* apOldNode, HeapBlockFreeHead* apNewBlock)
{
    apNewBlock->uiMemSize |= 0x8000000000000000ULL;
    apNewBlock->SetColor(apOldNode->IsRed());
    HeapBlockFreeHead* parent = apOldNode->Parent();
    apNewBlock->SetParent(parent);
    if (!parent)
        arpTreeRoot->root = apNewBlock;
    else if (parent->pLeftChild == apOldNode)
        parent->pLeftChild = apNewBlock;
    else
        parent->pRightChild = apNewBlock;
    apNewBlock->pLeftChild = apOldNode->pLeftChild;
    if (apNewBlock->pLeftChild)
        apNewBlock->pLeftChild->SetParent(apNewBlock);
    apNewBlock->pRightChild = apOldNode->pRightChild;
    if (apNewBlock->pRightChild)
        apNewBlock->pRightChild->SetParent(apNewBlock);
    apNewBlock->ppRoot = arpTreeRoot;
    apOldNode->uiMemSize &= 0x7fffffffffffffffULL;
}
}   // namespace ns_ReplaceTreeNode

// @f4 0x141b1fb10  bscore/BSCoreUtils.h:112
// src: PDB 1.10.155 name BSSwap; description (ours): exchanges the selected fields after reading both values.
void BSSwap_HeapBlockFreeHead_ptr(uint64_t* at1, uint64_t* at2) {
    const uint64_t first = at1[0];
    const uint64_t temp = at2[0];
    at2[0] = first;
    at1[0] = temp;
}

// @f4 0x141b1fb20  bscore/HeapBlocks.cpp:440
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt20(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[6]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[5]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[5]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[4] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[5] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[4] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x141b1fb90  bscore/HeapBlocks.cpp:440
namespace ns_Iterate_RightLeft {
// A node of a binary search tree. The parent link carries a flag in its lowest bit.
struct HeapBlockFreeHead
{
    uint64_t uiMemSize;
    uint64_t pPrevious;
    uint64_t FreeOrUsed;
    uint64_t pNextFree;
    uintptr_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;

    HeapBlockFreeHead* GetParent() const { return reinterpret_cast<HeapBlockFreeHead*>(uiParentPtrAndBlackBit & ~static_cast<uintptr_t>(1)); }
};

// Returns the node that comes just before this one in order: the rightmost node of the left subtree, or else the
// nearest ancestor reached from its right side.
HeapBlockFreeHead* Iterate_RightLeft(HeapBlockFreeHead* apNode)
{
    HeapBlockFreeHead* result = 0;
    if (apNode)
    {
        HeapBlockFreeHead* child = apNode->pLeftChild;
        if (child)
        {
            HeapBlockFreeHead* next = child->pRightChild;
            if (next)
            {
                do
                {
                    child = next;
                    next = next->pRightChild;
                } while (next);
                return child;
            }
            return child;
        }

        HeapBlockFreeHead* pparent = apNode->GetParent();
        while (pparent && result == 0)
        {
            if (pparent->pRightChild == apNode)
            {
                result = pparent;
            }
            else
            {
                apNode = pparent;
                pparent = pparent->GetParent();
            }
        }
    }
    return result;
}
}   // namespace ns_Iterate_RightLeft

// @f4 0x141b1fc00  bscore/HeapBlocks.cpp:380
class HeapBlockFreeHead_141b1fc00 {
public:
    uint8_t pad00[0x20];
    uint64_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead_141b1fc00* pLeftChild;
    HeapBlockFreeHead_141b1fc00* pRightChild;
    HeapBlockFreeHead_141b1fc00** ppRoot;

    __forceinline bool IsBlack() const {
        return (uiParentPtrAndBlackBit & 1ULL) != 0;
    }

    __forceinline bool IsRed() const {
        return !(uiParentPtrAndBlackBit & 1ULL);
    }

    __forceinline void SetBlack() {
        uiParentPtrAndBlackBit |= 1ULL;
    }

    __forceinline void SetRed() {
        uiParentPtrAndBlackBit &= ~1ULL;
    }

    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack
            ? (uiParentPtrAndBlackBit | 1ULL)
            : (uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline HeapBlockFreeHead_141b1fc00* GetParent() const {
        return reinterpret_cast<HeapBlockFreeHead_141b1fc00*>(uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline void SetParent(HeapBlockFreeHead_141b1fc00* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct LeftRight_141b1fc00 {
    static __forceinline HeapBlockFreeHead_141b1fc00*& Left(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pLeftChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fc00*& Right(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pRightChild;
    }
};

struct RightLeft_141b1fc00 {
    static __forceinline HeapBlockFreeHead_141b1fc00*& Left(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pRightChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fc00*& Right(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pLeftChild;
    }
};

template <typename Dir>
static __forceinline void Rotate_141b1fc00(HeapBlockFreeHead_141b1fc00*& arpTreeRoot, HeapBlockFreeHead_141b1fc00* apNode) {
    HeapBlockFreeHead_141b1fc00* pPivot = Dir::Right(apNode);
    HeapBlockFreeHead_141b1fc00* pParent = apNode->GetParent();
    HeapBlockFreeHead_141b1fc00* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// Rebalances the heap block free-head red-black tree after removing a node (LeftRight direction).
// src: PC_PDB_2019 0x141b1fc00
bool RebalanceAfterRemove_LeftRight_141b1fc00(
    HeapBlockFreeHead_141b1fc00*& arpTreeRoot,
    HeapBlockFreeHead_141b1fc00*& arpChild,
    HeapBlockFreeHead_141b1fc00*& arpParent) {
    HeapBlockFreeHead_141b1fc00* pSibling = LeftRight_141b1fc00::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        Rotate_141b1fc00<LeftRight_141b1fc00>(arpTreeRoot, arpParent);
        pSibling = LeftRight_141b1fc00::Right(arpParent);
    }
    HeapBlockFreeHead_141b1fc00* pNear = LeftRight_141b1fc00::Left(pSibling);
    HeapBlockFreeHead_141b1fc00* pFar = LeftRight_141b1fc00::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            Rotate_141b1fc00<RightLeft_141b1fc00>(arpTreeRoot, pSibling);
            pSibling = LeftRight_141b1fc00::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (LeftRight_141b1fc00::Right(pSibling)) {
            LeftRight_141b1fc00::Right(pSibling)->SetBlack();
        }
        Rotate_141b1fc00<LeftRight_141b1fc00>(arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}

// @f4 0x141b1fdf0  bscore/HeapBlocks.cpp:380
class HeapBlockFreeHead_141b1fdf0 {
public:
    uint8_t pad00[0x20];
    uint64_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead_141b1fdf0* pLeftChild;
    HeapBlockFreeHead_141b1fdf0* pRightChild;
    HeapBlockFreeHead_141b1fdf0** ppRoot;

    __forceinline bool IsBlack() const {
        return (uiParentPtrAndBlackBit & 1ULL) != 0;
    }

    __forceinline bool IsRed() const {
        return !(uiParentPtrAndBlackBit & 1ULL);
    }

    __forceinline void SetBlack() {
        uiParentPtrAndBlackBit |= 1ULL;
    }

    __forceinline void SetRed() {
        uiParentPtrAndBlackBit &= ~1ULL;
    }

    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack
            ? (uiParentPtrAndBlackBit | 1ULL)
            : (uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline HeapBlockFreeHead_141b1fdf0* GetParent() const {
        return reinterpret_cast<HeapBlockFreeHead_141b1fdf0*>(uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline void SetParent(HeapBlockFreeHead_141b1fdf0* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct LeftRight_141b1fdf0 {
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Left(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pLeftChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Right(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pRightChild;
    }
};

struct RightLeft_141b1fdf0 {
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Left(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pRightChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Right(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pLeftChild;
    }
};

template <typename Dir>
static __forceinline void Rotate_141b1fdf0(HeapBlockFreeHead_141b1fdf0*& arpTreeRoot, HeapBlockFreeHead_141b1fdf0* apNode) {
    HeapBlockFreeHead_141b1fdf0* pPivot = Dir::Right(apNode);
    HeapBlockFreeHead_141b1fdf0* pParent = apNode->GetParent();
    HeapBlockFreeHead_141b1fdf0* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// Rebalances the heap block free-head red-black tree after removing a node (RightLeft direction).
// src: PC_PDB_2019 0x141b1fdf0
bool RebalanceAfterRemove_RightLeft_141b1fdf0(
    HeapBlockFreeHead_141b1fdf0*& arpTreeRoot,
    HeapBlockFreeHead_141b1fdf0*& arpChild,
    HeapBlockFreeHead_141b1fdf0*& arpParent) {
    HeapBlockFreeHead_141b1fdf0* pSibling = RightLeft_141b1fdf0::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        Rotate_141b1fdf0<RightLeft_141b1fdf0>(arpTreeRoot, arpParent);
        pSibling = RightLeft_141b1fdf0::Right(arpParent);
    }
    HeapBlockFreeHead_141b1fdf0* pNear = RightLeft_141b1fdf0::Left(pSibling);
    HeapBlockFreeHead_141b1fdf0* pFar = RightLeft_141b1fdf0::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            Rotate_141b1fdf0<LeftRight_141b1fdf0>(arpTreeRoot, pSibling);
            pSibling = RightLeft_141b1fdf0::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (RightLeft_141b1fdf0::Right(pSibling)) {
            RightLeft_141b1fdf0::Right(pSibling)->SetBlack();
        }
        Rotate_141b1fdf0<RightLeft_141b1fdf0>(arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}

// @f4 0x141b1ffe0  bscore/HeapBlocks.cpp:318
namespace ns_ResolveInsertUpwards_LeftRight {
struct HeapBlockFreeHead {
    uint64_t uiMemSize;
    uint64_t pPrevious;
    uint64_t FreeOrUsed;
    uint64_t pNextFree;
    uintptr_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;

    HeapBlockFreeHead* GetParent() const {
        return reinterpret_cast<HeapBlockFreeHead*>(uiParentPtrAndBlackBit & ~static_cast<uintptr_t>(1));
    }
    void SetParent(HeapBlockFreeHead* p) {
        uiParentPtrAndBlackBit &= static_cast<uintptr_t>(1);
        uiParentPtrAndBlackBit |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~uiParentPtrAndBlackBit & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = uiParentPtrAndBlackBit;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        uiParentPtrAndBlackBit = v;
    }
};

static inline void RotateInner(HeapBlockFreeHead*& root, HeapBlockFreeHead* node) {
    HeapBlockFreeHead* y = node->pRightChild;
    HeapBlockFreeHead* p = node->GetParent();
    HeapBlockFreeHead* yl = y->pLeftChild;
    y->pLeftChild = node;
    node->SetParent(y);
    node->pRightChild = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pLeftChild == node) {
        p->pLeftChild = y;
    } else {
        p->pRightChild = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(HeapBlockFreeHead*& root, HeapBlockFreeHead* node) {
    HeapBlockFreeHead* y = node->pLeftChild;
    HeapBlockFreeHead* p = node->GetParent();
    HeapBlockFreeHead* yr = y->pRightChild;
    y->pRightChild = node;
    node->SetParent(y);
    node->pLeftChild = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pRightChild == node) {
        p->pRightChild = y;
    } else {
        p->pLeftChild = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, left case)
bool FixupTaggedRBInsertLeft_141b1ffe0(HeapBlockFreeHead*& arpTreeRoot, HeapBlockFreeHead*& apNode, HeapBlockFreeHead*& apParent, HeapBlockFreeHead* apGrandparent) {
    HeapBlockFreeHead* puncle = apGrandparent->pRightChild;
    if (puncle != 0 && puncle->IsRed()) {
        apParent->uiParentPtrAndBlackBit |= 1;
        puncle->uiParentPtrAndBlackBit |= 1;
        apParent = apGrandparent->GetParent();
        if (apParent == 0) {
            return true;
        }
        apNode = apGrandparent;
        apGrandparent->uiParentPtrAndBlackBit &= ~static_cast<uintptr_t>(1);
        return (apParent->uiParentPtrAndBlackBit & 1) ? true : false;
    } else {
        if (apNode == apParent->pRightChild) {
            RotateInner(arpTreeRoot, apParent);
            HeapBlockFreeHead* tmp = apParent;
            apParent = apNode;
            apNode = tmp;
        }
        apParent->uiParentPtrAndBlackBit |= 1;
        apGrandparent->SetBlackMasked(false);
        RotateOuter(arpTreeRoot, apGrandparent);
        return true;
    }
}
}   // namespace ns_ResolveInsertUpwards_LeftRight

// @f4 0x141b20130  bscore/HeapBlocks.cpp:318
namespace ns_ResolveInsertUpwards_RightLeft {
struct HeapBlockFreeHead {
    uint64_t uiMemSize;
    uint64_t pPrevious;
    uint64_t FreeOrUsed;
    uint64_t pNextFree;
    uintptr_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;

    HeapBlockFreeHead* GetParent() const {
        return reinterpret_cast<HeapBlockFreeHead*>(uiParentPtrAndBlackBit & ~static_cast<uintptr_t>(1));
    }
    void SetParent(HeapBlockFreeHead* p) {
        uiParentPtrAndBlackBit &= static_cast<uintptr_t>(1);
        uiParentPtrAndBlackBit |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~uiParentPtrAndBlackBit & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = uiParentPtrAndBlackBit;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        uiParentPtrAndBlackBit = v;
    }
};

static inline void RotateInner(HeapBlockFreeHead*& root, HeapBlockFreeHead* node) {
    HeapBlockFreeHead* y = node->pLeftChild;
    HeapBlockFreeHead* p = node->GetParent();
    HeapBlockFreeHead* yl = y->pRightChild;
    y->pRightChild = node;
    node->SetParent(y);
    node->pLeftChild = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pRightChild == node) {
        p->pRightChild = y;
    } else {
        p->pLeftChild = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(HeapBlockFreeHead*& root, HeapBlockFreeHead* node) {
    HeapBlockFreeHead* y = node->pRightChild;
    HeapBlockFreeHead* p = node->GetParent();
    HeapBlockFreeHead* yr = y->pLeftChild;
    y->pLeftChild = node;
    node->SetParent(y);
    node->pRightChild = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pLeftChild == node) {
        p->pLeftChild = y;
    } else {
        p->pRightChild = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, right case)
bool FixupTaggedRBInsertRight(HeapBlockFreeHead*& arpTreeRoot, HeapBlockFreeHead*& apNode, HeapBlockFreeHead*& apParent, HeapBlockFreeHead* apGrandparent) {
    HeapBlockFreeHead* uncle = apGrandparent->pLeftChild;
    if (uncle != 0 && uncle->IsRed()) {
        apParent->uiParentPtrAndBlackBit |= 1;
        uncle->uiParentPtrAndBlackBit |= 1;
        apParent = apGrandparent->GetParent();
        if (apParent == 0) {
            return true;
        }
        apNode = apGrandparent;
        apGrandparent->uiParentPtrAndBlackBit &= ~static_cast<uintptr_t>(1);
        return (apParent->uiParentPtrAndBlackBit & 1) ? true : false;
    } else {
        if (apNode == apParent->pLeftChild) {
            RotateInner(arpTreeRoot, apParent);
            HeapBlockFreeHead* tmp = apParent;
            apParent = apNode;
            apNode = tmp;
        }
        apParent->uiParentPtrAndBlackBit |= 1;
        apGrandparent->SetBlackMasked(false);
        RotateOuter(arpTreeRoot, apGrandparent);
        return true;
    }
}
}   // namespace ns_ResolveInsertUpwards_RightLeft
