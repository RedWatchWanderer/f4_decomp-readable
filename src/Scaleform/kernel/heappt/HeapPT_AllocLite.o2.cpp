// Functions of Scaleform/kernel/heappt/HeapPT_AllocLite in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1421220b0
namespace ns_Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode {
// src: PC_PDB_2019 0x1421220b0 (declaration types; members are read and written at byte offsets)

void Scaleform_RadixTree_Remove_HeapPT_AllocLite_2(uint8_t*, uint8_t*);

void Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    t0 = *(uint64_t*)(a1);
    if ((t0 != (uint64_t)a1)) {
        t1 = *(uint64_t*)(a1 + 0x8);
        *(uint64_t*)((uint8_t*)(uint8_t*)t1) = t0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = t1;
        t2 = *(uint64_t*)(a1 + 0x10);
        if ((t2 != (uint64_t)0)) {
            if (((uint64_t)a1 == *(uint64_t*)(a0))) {
                *(uint64_t*)(a0) = t0;
                v0 = t1;
            } else {
                t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x18);
                *(uint64_t*)(((uint8_t*)(uint8_t*)t2 + (t3 != (uint64_t)a1) * 8) + 0x18) = t0;
                v0 = (uint64_t)(t3 != (uint64_t)a1);
            }
            *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = t2;
            t4 = *(uint64_t*)(a1 + 0x18);
            if ((t4 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x18) = t4;
                *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x10) = t0;
                v1 = t4;
            } else {
                v1 = (uint64_t)0;
            }
            t5 = *(uint64_t*)(a1 + 0x20);
            if ((t5 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20) = t5;
                *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x10) = t0;
                v2 = t5;
            } else {
                v2 = (uint64_t)0;
            }
            v3 = v2;
        } else {
            v3 = t1;
        }
        *(uint64_t*)(a1 + 0x20) = (uint64_t)0;
        *(uint64_t*)(a1 + 0x18) = (uint64_t)0;
        *(uint64_t*)(a1 + 0x10) = (uint64_t)0;
        return;
    } else {
        Scaleform_RadixTree_Remove_HeapPT_AllocLite_2(a0, a1);
        return;
    }
}
}   // namespace ns_Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode

// @f4 0x142122120
namespace ns_Scaleform_HeapPT_AllocLite_AddrAccessor_SetChild {
struct SlotOwner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned long long slots[1];
};

void Scaleform_HeapPT_AllocLite_AddrAccessor_SetChild(SlotOwner* owner, unsigned long long index, unsigned long long value)
{
    owner->slots[index] = value;
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_AddrAccessor_SetChild

// @f4 0x142122130
namespace ns_Scaleform_HeapPT_AllocLite_SizeAccessor_SetChild {
namespace Scaleform { namespace HeapPT {
struct DualTNode { unsigned __int64 prefix[3]; DualTNode* children[2]; };
class AllocLite { public: class SizeAccessor { public: static void SetChild(DualTNode* n, unsigned __int64 i, DualTNode* c); }; };
// src: PC_PDB_2019 0x142122130
void AllocLite::SizeAccessor::SetChild(DualTNode* n, unsigned __int64 i, DualTNode* c) { n->children[i] = c; }
} }
}   // namespace ns_Scaleform_HeapPT_AllocLite_SizeAccessor_SetChild

// @f4 0x142122140
namespace ns_Scaleform_HeapPT_AllocLite_AddrAccessor_SetParent {
struct Obj
{
    char pad[40];
    __int64 f;
};

void Scaleform_HeapPT_AllocLite_AddrAccessor_SetParent(Obj* p, __int64 v)
{
    p->f = v;
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_AddrAccessor_SetParent

// @f4 0x142122150
namespace ns_Scaleform_HeapPT_AllocLite_SizeAccessor_SetParent {
// src: PC_PDB_2019 0x142122150
struct DualTNode
{
    void* pPrev;
    void* pNext;
    DualTNode* Parent;
};

void Scaleform_HeapPT_AllocLite_SizeAccessor_SetParent(DualTNode* n, DualTNode* p)
{
    n->Parent = p;
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_SizeAccessor_SetParent

// @f4 0x142122160
namespace ns_Scaleform_HeapPT_AllocLite_TrimAt {
namespace Scaleform {

namespace HeapPT {

struct TreeSeg;

struct DualTNode
{
    DualTNode* pNext;               // 0x00
    DualTNode* pPrev;               // 0x08
    DualTNode* Parent;              // 0x10
    DualTNode* Child[2];            // 0x18
    DualTNode* AddrParent;          // 0x28
    DualTNode* AddrChild[2];        // 0x30
    TreeSeg* ParentSeg;             // 0x40
    unsigned __int64 Size;          // 0x48
};

struct TreeSeg
{
    TreeSeg* AddrParent;            // 0x00
    TreeSeg* AddrChild[2];          // 0x08
    void* Headers;                  // 0x18
    unsigned char* Buffer;          // 0x20
    unsigned __int64 Size;          // 0x28
    unsigned __int64 UseCount;      // 0x30
    unsigned long AlignShift;       // 0x38
    unsigned long HeadBytes;        // 0x3c
};

class AllocLite;

}

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindLeEq(unsigned __int64 value) const;

    T* Root;
};

namespace HeapPT {

class AllocLite
{
public:
    struct SizeAccessor {};
    struct AddrAccessor {};

    bool TrimAt(TreeSeg* seg, unsigned char* ptrAt);
private:
    void pullNode(DualTNode* node);
    void pushNode(DualTNode* node, TreeSeg* seg, unsigned __int64 blocks);
public:

    unsigned __int64 MinShift;      // 0x00
    unsigned __int64 MinSize;       // 0x08
    unsigned __int64 MinMask;       // 0x10
    void* SizeTree;                 // 0x18
    RadixTree<DualTNode, AddrAccessor> AddrTree;        // 0x20
    unsigned __int64 FreeBlocks;    // 0x28
};

// src: PC_PDB_2019 0x142122160
bool AllocLite::TrimAt(TreeSeg* seg, unsigned char* ptrAt)
{
    DualTNode* node = (DualTNode*)AddrTree.FindLeEq((unsigned __int64)ptrAt);
    if (node && node->ParentSeg == seg && ptrAt >= (unsigned char*)node
        && ptrAt < (unsigned char*)node + (node->Size << MinShift))
    {
        pullNode(node);
        unsigned __int64 trimSize = (node->Size << MinShift) - (unsigned __int64)ptrAt + (unsigned __int64)node;
        if ((unsigned char*)node < ptrAt)
        {
            pushNode(node, seg, (ptrAt - (unsigned char*)node) >> MinShift);
            DualTNode* tail = (DualTNode*)ptrAt;
            tail->ParentSeg = seg;
            tail->Size = trimSize >> MinShift;
        }
        seg->Size -= trimSize;
        return true;
    }
    return false;
}

}
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_TrimAt

// @f4 0x142122230
namespace ns_Scaleform_HeapPT_AllocLite_VisitMem {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Heap
    {
        class MemVisitor
        {
        public:
            enum Category
            {
                Segment_Free = 0
            };

            virtual ~MemVisitor();
        };

        struct HeapSegment : public ListNode<HeapSegment>
        {
            UPInt  SelfSize;
            UPInt  Alignment;
            UPInt  UseCount;
            void*  pHeap;
            UPInt  DataSize;
            void*  pData;
        };
    }

    namespace HeapPT
    {
        struct DualTNode;
        struct AllocAddr;

        template<class T, class Accessor>
        struct RadixTreeMulti
        {
            T* Root;
        };

        template<class T, class Accessor>
        struct RadixTree
        {
            T* Root;
        };

        struct TreeSizeAccessor;
        struct TreeAddrAccessor;

        class AllocLite
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor, Heap::MemVisitor::Category cat) const;

        private:
            void visitTree(const DualTNode* root, Heap::HeapSegment* seg, Heap::MemVisitor* visitor, Heap::MemVisitor::Category cat) const;

            UPInt                                       MinShift;
            UPInt                                       MinSize;
            UPInt                                       MinMask;
            RadixTreeMulti<DualTNode, TreeSizeAccessor> SizeTree;
            RadixTree<DualTNode, TreeAddrAccessor>      AddrTree;
            UPInt                                       FreeBlocks;
        };

        // Reports the free blocks as one pseudo segment.
        // src: PC_PDB_2019 0x142122230
        void AllocLite::VisitMem(Heap::MemVisitor* visitor, Heap::MemVisitor::Category cat) const
        {
            Heap::HeapSegment seg;
            seg.SelfSize  = 0;
            seg.Alignment = 16;
            seg.UseCount  = 0;
            seg.pHeap     = 0;
            seg.DataSize  = 0;
            seg.pData     = 0;
            visitTree(SizeTree.Root, &seg, visitor, cat);
        }
    }
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_VisitMem

// @f4 0x142122270
namespace ns_Scaleform_HeapPT_AllocLite_VisitUnused {
// src: PC_PDB_2019 0x142122270
//
// Scaleform::HeapPT::AllocLite::VisitUnused: the allocator hands its size tree's
// root node to the walk that reports the unused blocks to the visitor.

namespace Scaleform
{
namespace Heap
{
class SegVisitor;
}

namespace HeapPT
{
struct DualTNode;

class AllocLite
{
public:
	void VisitUnused(Heap::SegVisitor* visitor, unsigned int cat) const;

private:
	void visitUnusedInTree(const DualTNode* proot, Heap::SegVisitor* pvisitor, unsigned int cat) const;

	unsigned __int64 MinShift;    // +0
	unsigned __int64 MinSize;     // +8
	unsigned __int64 MinMask;     // +0x10
	DualTNode* SizeTree;          // +0x18: root of the size tree
	DualTNode* AddrTree;          // +0x20: root of the address tree
	unsigned __int64 FreeBlocks;  // +0x28
};

void AllocLite::VisitUnused(Heap::SegVisitor* visitor, unsigned int cat) const
{
	visitUnusedInTree(SizeTree, visitor, cat);
}
}
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_VisitUnused

// @f4 0x142122450
namespace ns_Scaleform_HeapPT_AllocLite_pullBest_u_int64 {
namespace Scaleform {

namespace HeapPT {

struct TreeSeg;

template <class T>
struct ListNode_;

struct DualTNode
{
    DualTNode* pNext;               // 0x00
    DualTNode* pPrev;               // 0x08
    DualTNode* Parent;              // 0x10
    DualTNode* Child[2];            // 0x18
    DualTNode* AddrParent;          // 0x28
    DualTNode* AddrChild[2];        // 0x30
    TreeSeg* ParentSeg;             // 0x40
    unsigned __int64 Size;          // 0x48
};

class AllocLite;

}

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindGrEq(unsigned __int64 value) const;
    void Remove(T* node);

    T* Root;
};

template <class T, class Accessor>
class RadixTreeMulti : public RadixTree<T, Accessor>
{
public:
    void Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(T* node);       // removes node from its size list
};

namespace HeapPT {

class AllocLite
{
public:
    struct SizeAccessor {};
    struct AddrAccessor {};

    DualTNode* pullBest(unsigned __int64 blocks);

    unsigned __int64 MinShift;      // 0x00
    unsigned __int64 MinSize;       // 0x08
    unsigned __int64 MinMask;       // 0x10
    RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;   // 0x18
    RadixTree<DualTNode, AddrAccessor> AddrTree;        // 0x20
    unsigned __int64 FreeBlocks;    // 0x28
};

// src: PC_PDB_2019 0x142122450
DualTNode* AllocLite::pullBest(unsigned __int64 blocks)
{
    DualTNode* node = (DualTNode*)SizeTree.FindGrEq(blocks);
    if (node)
    {
        node = node->pPrev;
        SizeTree.Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(node);
        if (node)
        {
            AddrTree.Remove(node);
            FreeBlocks -= node->Size;
        }
    }
    return node;
}

}
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_pullBest_u_int64

// @f4 0x1421224b0
namespace ns_Scaleform_HeapPT_AllocLite_pullNode {
void Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(void* self);
void Scaleform_RadixTree_Remove_HeapPT_AllocLite(void* self, void* arg);

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void Scaleform_HeapPT_AllocLite_pullNode(Target* self, Source* source)
{
    uint64_t delta = source->unk48;
    self->unk28 -= delta;
    Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(&self->unk18);
    Scaleform_RadixTree_Remove_HeapPT_AllocLite(&self->unk20, source);
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_pullNode

// @f4 0x1421224f0
namespace ns_Scaleform_HeapPT_AllocLite_pushNode {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocLite.cpp, AllocLite::pushNode
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RadixTree.h, RadixTree::Insert and RadixTreeMulti::Insert
// src: PC_PDB_2019 0x1421224f0
namespace Scaleform {

typedef unsigned __int64 UPInt;

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};

namespace HeapPT {

struct TreeSeg;
struct DualTNode;
extern "C" void Scaleform_RadixTreeMulti_Insert(void* tree, DualTNode* node);

struct DualTNode : ListNode<DualTNode>
{
    DualTNode* Parent;
    DualTNode* Child[2];
    DualTNode* AddrParent;
    DualTNode* AddrChild[2];
    TreeSeg*   ParentSeg;
    UPInt      Size;
};

template<class T, class Accessor> class RadixTree
{
    enum { KeyBits  = 8*sizeof(UPInt) };

public:
    RadixTree() : Root(0) {}

    // Insert node. Returns NULL on success, or the pointer to the
    // node if the node with the same key already exists in the tree.
    T* Insert(T* node)
    {
        T** root = &Root;

        Accessor::ClearLinks(node);

        if (Root == 0)
        {
            *root = node;
            Accessor::SetParent(node, (T*)root);
        }
        else
        {
            UPInt key  = Accessor::GetKey(node);
            UPInt bits = key;
            T*    head = *root;
            for (;;)
            {
                if (Accessor::GetKey(head) == key)
                {
                    return head;
                }
                T** link = Accessor::GetChildPtr(head, (bits >> (KeyBits-1)) & 1);
                bits <<= 1;

                if (*link != 0)
                {
                    head = *link;
                }
                else
                {
                    *link = node;
                    Accessor::SetParent(node, head);
                    break;
                }
            }
        }
        return 0;
    }

private:
    T*  Root;
};

template<class T, class Accessor> class RadixTreeMulti
{
public:
    void Insert(T* node)
    {
        node->pPrev = node;
        node->pNext = node;
        T* head = Tree.Insert(node);
        if (head)
        {
            node->pNext = head->pNext;
            node->pPrev = head;
            head->pNext = node;
            node->pNext->pPrev = node;
        }
    }

private:
    RadixTree<T, Accessor> Tree;
};

class AllocLite
{
    typedef DualTNode FreeNode;
    struct SizeAccessor
    {
        static       UPInt      GetKey     (const FreeNode* n)          { return  n->Size;     }
        static       FreeNode*  GetChild   (      FreeNode* n, UPInt i) { return  n->Child[i]; }
        static const FreeNode*  GetChild   (const FreeNode* n, UPInt i) { return  n->Child[i]; }
        static       FreeNode** GetChildPtr(      FreeNode* n, UPInt i) { return &n->Child[i]; }
        static       FreeNode*  GetParent  (      FreeNode* n)          { return n->Parent; }
        static const FreeNode*  GetParent  (const FreeNode* n)          { return n->Parent; }
        static void SetParent (FreeNode* n, FreeNode* p)                { n->Parent   = p; }
        static void SetChild  (FreeNode* n, UPInt i, FreeNode* c)       { n->Child[i] = c; }
        static void ClearLinks(FreeNode* n) { n->Parent = n->Child[0] = n->Child[1] = 0; }
    };
    struct AddrAccessor
    {
        static       UPInt      GetKey     (const FreeNode* n)          { return  UPInt(n); }
        static       FreeNode*  GetChild   (      FreeNode* n, UPInt i) { return  n->AddrChild[i]; }
        static const FreeNode*  GetChild   (const FreeNode* n, UPInt i) { return  n->AddrChild[i]; }
        static       FreeNode** GetChildPtr(      FreeNode* n, UPInt i) { return &n->AddrChild[i]; }
        static       FreeNode*  GetParent  (      FreeNode* n)          { return n->AddrParent; }
        static const FreeNode*  GetParent  (const FreeNode* n)          { return n->AddrParent; }
        static void SetParent (FreeNode* n, FreeNode* p)                { n->AddrParent   = p; }
        static void SetChild  (FreeNode* n, UPInt i, FreeNode* c)       { n->AddrChild[i] = c; }
        static void ClearLinks(FreeNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
    };
    typedef RadixTreeMulti<FreeNode, SizeAccessor>   SizeTreeType;
    typedef RadixTree     <FreeNode, AddrAccessor>   AddrTreeType;

public:
    void pushNode(FreeNode* node, TreeSeg* seg, UPInt blocks);

private:
    UPInt           MinShift;
    UPInt           MinSize;
    UPInt           MinMask;
    SizeTreeType    SizeTree;
    AddrTreeType    AddrTree;
    UPInt           FreeBlocks;
};

void AllocLite::pushNode(FreeNode* node, TreeSeg* seg, UPInt blocks)
{
    node->Size = blocks;
    node->ParentSeg = seg;
    Scaleform_RadixTreeMulti_Insert(&SizeTree, node);
    AddrTree.Insert(node);
    FreeBlocks += blocks;
}

}}
}   // namespace ns_Scaleform_HeapPT_AllocLite_pushNode

// @f4 0x142122580
namespace ns_Scaleform_HeapPT_AllocLite_splitNode {
struct Context
{
    uint64_t shift;
};

struct Info
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

void Scaleform_HeapPT_AllocLite_pushNode(Context* context, void* location, uint64_t data, uint64_t count);

void Scaleform_HeapPT_AllocLite_splitNode(Context* context, Info* info, uintptr_t start, uintptr_t length)
{
    uint64_t capacity = info->unk48;
    uint64_t data = info->unk40;
    uint64_t shift = context->shift;
    uintptr_t infoAddress = reinterpret_cast<uintptr_t>(info);

    uintptr_t offset = start - infoAddress;
    uintptr_t tail = (capacity << shift) - start - length + infoAddress;

    if (offset != 0)
    {
        Scaleform_HeapPT_AllocLite_pushNode(context, info, data, offset >> shift);
    }

    if (tail != 0)
    {
        Scaleform_HeapPT_AllocLite_pushNode(context, reinterpret_cast<void*>(start + length), data, tail >> context->shift);
    }
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_splitNode

// @f4 0x142122610
namespace ns_Scaleform_HeapPT_AllocLite_visitTree {
// src: PC_PDB_2019 0x142122610
//
// Scaleform::HeapPT::AllocLite::visitTree: walks the size tree recursively and
// reports every block of the circular sibling list through the memory visitor.

class TreeSeg;
class HeapSegment;
class MemVisitor;

struct ListNodeBase {
    void* m_pPrev;
    void* m_pNext;
};

struct DualTNode : ListNodeBase {
    DualTNode* Parent;         // 0x10
    DualTNode* Child[2];       // 0x18
    DualTNode* AddrParent;     // 0x28
    DualTNode* AddrChild[2];   // 0x30
    TreeSeg* ParentSeg;        // 0x40
    unsigned long long Size;   // 0x48
};

class TreeSeg {
public:
    char m_pad[0x20];
    unsigned long long m_data;  // 0x20
    unsigned long long m_used;  // 0x28
};

class MemVisitor {
public:
    enum Category {
        CATEGORY_DEFAULT = 0
    };

    virtual void unused();
    virtual void visit(HeapSegment* pSegment, DualTNode const* pNode, unsigned long long size, Category cat);
};

class HeapSegment {
public:
    char m_pad0[0x10];              // 0x00
    unsigned long long SelfSize;    // 0x10
    unsigned long SegType;          // 0x18
    unsigned long Alignment;        // 0x1c
    unsigned long long UseCount;    // 0x20
    void* pHeap;                    // 0x28
    unsigned long long DataSize;    // 0x30
    unsigned char* pData;           // 0x38
};

class AllocLite {
public:
    unsigned long long MinShift;  // 0x00
};

void Scaleform_HeapPT_AllocLite_visitTree(AllocLite const* self, DualTNode const* root, HeapSegment* seg, MemVisitor* visitor, MemVisitor::Category cat)
{
    if (!root)
        return;

    do {
        Scaleform_HeapPT_AllocLite_visitTree(self, root->Child[0], seg, visitor, cat);

        DualTNode const* pNode = root;
        do {
            seg->DataSize = pNode->ParentSeg->m_used;
            seg->pData = (unsigned char*)pNode->ParentSeg->m_data;
            visitor->visit(seg, pNode, pNode->Size << self->MinShift, cat);
            pNode = (DualTNode const*)pNode->m_pNext;
        } while (pNode != root);

        root = root->Child[1];
    } while (root);
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_visitTree

// @f4 0x1421226d0
namespace ns_Scaleform_HeapPT_AllocLite_visitUnusedInTree {
// src: PC_PDB_2019 0x1421226d0
namespace Scaleform {

typedef unsigned __int64 UPInt;

enum { Heap_PageShift = 12, Heap_PageSize = 1 << Heap_PageShift, Heap_PageMask = Heap_PageSize - 1 };

namespace Heap {
class HeapSegment;
class SegVisitor
{
public:
    virtual ~SegVisitor() {}
    virtual void Visit(unsigned cat, HeapSegment* heap, UPInt addr, UPInt size) = 0;
};
}

template<class T> struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace HeapPT {

class TreeSeg;

struct DualTNode : public ListNode<DualTNode>
{
    DualTNode* Parent;
    DualTNode* Child[2];
    DualTNode* AddrParent;
    DualTNode* AddrChild[2];
    TreeSeg* ParentSeg;
    UPInt Size;
};

class AllocLite
{
    void visitUnusedInTree(const DualTNode* root, Heap::SegVisitor* visitor, unsigned cat) const;

    UPInt MinShift;
    UPInt MinSize;
    UPInt MinMask;
};

void AllocLite::visitUnusedInTree(const DualTNode* root, Heap::SegVisitor* visitor, unsigned cat) const
{
    if (root)
    {
        visitUnusedInTree(root->Child[0], visitor, cat);
        const DualTNode* node = root;
        do
        {
            UPInt start = (UPInt(node) + Heap_PageMask) & ~UPInt(Heap_PageMask);
            UPInt end   = (UPInt(node) + (node->Size << MinShift)) & ~UPInt(Heap_PageMask);
            if (start + Heap_PageSize <= end)
                visitor->Visit(cat, 0, start, end - start);
            node = node->pNext;
        }
        while (node != root);
        visitUnusedInTree(root->Child[1], visitor, cat);
    }
}

}
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_visitUnusedInTree

// @f4 0x1421227a0
namespace ns_Scaleform_HeapPT_AllocLite_visitUnusedNode {
struct ShiftArg {
    uint64_t shiftCount;
};

struct RangeSource {
    uint8_t unk00[0x48];
    uint64_t elementCount;
};

struct RangeTarget {
    virtual void unk00() = 0;
    virtual void unk08(uint32_t first, uint32_t second, void* begin, uint64_t length) = 0;
};

void Scaleform_HeapPT_AllocLite_visitUnusedNode(ShiftArg* shiftArg, RangeSource* source, RangeTarget* target, uint32_t first)
{
    uint64_t shift = shiftArg->shiftCount;
    uint64_t base = (uint64_t)source;
    uint64_t byteCount = source->elementCount << shift;
    uint64_t begin = (base + 0xfff) & ~0xfffULL;
    uint64_t end = (base + byteCount) & ~0xfffULL;
    if (begin + 0x1000 > end)
        return;
    target->unk08(first, 0, (void*)begin, end - begin);
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_visitUnusedNode
