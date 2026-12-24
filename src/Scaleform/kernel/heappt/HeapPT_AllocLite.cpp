// Functions of Scaleform/kernel/heappt/HeapPT_AllocLite in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142121470
namespace ns_Scaleform_RadixTree_ctor_HeapPT_AllocLite {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_RadixTree_ctor_HeapPT_AllocLite(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_RadixTree_ctor_HeapPT_AllocLite

// @f4 0x142121480
namespace ns_Scaleform_RadixTree_ctor_HeapPT_AllocLite_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_RadixTree_ctor_HeapPT_AllocLite_2(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_RadixTree_ctor_HeapPT_AllocLite_2

// @f4 0x142121490
namespace ns_Scaleform_RadixTreeMulti_ctor_HeapPT_AllocLite {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_RadixTreeMulti_ctor_HeapPT_AllocLite(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_RadixTreeMulti_ctor_HeapPT_AllocLite

// @f4 0x1421214a0
namespace ns_Scaleform_HeapPT_AllocLite_ctor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Alg {
unsigned char UpperBit(uint64_t value);
}
}

namespace Scaleform {
namespace HeapPT {

struct AllocLite
{
    uint64_t field000;
    uint64_t field008;
    uint64_t field010;
    uint64_t field018;
    uint64_t field020;
    uint64_t field028;
};

AllocLite* Scaleform_HeapPT_AllocLite_ctor(AllocLite* object, uint64_t size)
{
    uint64_t upper = Scaleform::Alg::UpperBit(size);
    uint64_t power = 1ull << upper;
    object->field000 = upper;
    object->field008 = power;
    object->field010 = power - 1;
    object->field018 = 0;
    object->field020 = 0;
    object->field028 = 0;
    return object;
}

}
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_ctor

// @f4 0x1421214f0
namespace ns_Scaleform_HeapPT_DualTNode_AlignmentIsOK {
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

    bool AlignmentIsOK(unsigned __int64 blocks, unsigned __int64 shift, unsigned __int64 alignMask) const;
};

// src: PC_PDB_2019 0x1421214f0
bool DualTNode::AlignmentIsOK(unsigned __int64 blocks, unsigned __int64 shift, unsigned __int64 alignMask) const
{
    unsigned __int64 size = blocks << shift;
    unsigned __int64 start = (unsigned __int64)this;
    unsigned __int64 aligned = (start + alignMask) & ~alignMask;
    unsigned __int64 gap = aligned - start;
    while (gap != 0 && gap < 0x80)
    {
        aligned += alignMask + 1;
        gap += alignMask + 1;
    }
    unsigned __int64 end = start + (Size << shift);
    return aligned + size <= end;
}

}
}
}   // namespace ns_Scaleform_HeapPT_DualTNode_AlignmentIsOK

// @f4 0x142121550
namespace ns_Scaleform_HeapPT_AllocLite_Alloc {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocLite.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142121550
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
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
}
namespace Scaleform {
template<class T, class Accessor> class RadixTreeMulti
{
};
}
namespace Scaleform {
namespace HeapPT {
struct TreeSeg
{
};
struct DualTNode : ListNode<DualTNode>
{
    DualTNode* Parent;
    DualTNode* Child[2];
    DualTNode* AddrParent;
    DualTNode* AddrChild[2];
    TreeSeg*   ParentSeg;
    static inline UByte* GetAlignedPtr(UByte* start, UPInt alignMask)
    {
        UPInt aligned = (UPInt(start) + alignMask) & ~alignMask;
        UPInt head = aligned - UPInt(start);
        while (head && head < 16*sizeof(void*))
        {
            aligned += alignMask+1;
            head    += alignMask+1;
        }
        return (UByte*)aligned;
    }
};
class AllocLite
{
    typedef DualTNode FreeNode;
public:
    struct SizeAccessor
    {
    };
public:
    void* Alloc(UPInt size, UPInt alignSize, TreeSeg** allocSeg);
private:
    FreeNode*   pullBest(UPInt blocks, UPInt alignMask);
    void        splitNode(FreeNode* node, UByte* start, UPInt size);
    UPInt           MinShift;
    UPInt           MinSize;
};
}}
namespace Scaleform { namespace HeapPT {
void* AllocLite::Alloc(UPInt size, UPInt alignSize, TreeSeg** allocSeg)
{
    if (size < MinSize)
        size = MinSize;
    if (alignSize < MinSize)
        alignSize = MinSize;
    size = (size + alignSize-1) & ~(alignSize-1);
    FreeNode* best = pullBest(size >> MinShift, alignSize-1);
    if (best)
    {
        UByte* aligned = DualTNode::GetAlignedPtr((UByte*)best, alignSize-1);
        *allocSeg = best->ParentSeg;
        splitNode(best, aligned, size);
        return aligned;
    }
    return 0;
}
}}
}   // namespace ns_Scaleform_HeapPT_AllocLite_Alloc

// @f4 0x142121630
namespace ns_Scaleform_HeapPT_AllocLite_Extend {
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

    void Extend(TreeSeg* seg, unsigned __int64 incSize);
private:
    void pushNode(DualTNode* node, TreeSeg* seg, unsigned __int64 blocks);
public:

    unsigned __int64 MinShift;      // 0x00
    unsigned __int64 MinSize;       // 0x08
    unsigned __int64 MinMask;       // 0x10
    RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;   // 0x18
    RadixTree<DualTNode, AddrAccessor> AddrTree;        // 0x20
    unsigned __int64 FreeBlocks;    // 0x28
};

// src: PC_PDB_2019 0x142121630
void AllocLite::Extend(TreeSeg* seg, unsigned __int64 incSize)
{
    unsigned __int64 end = (unsigned __int64)seg->Buffer + seg->Size;
    DualTNode* node = (DualTNode*)AddrTree.FindLeEq(end - 1);
    if (node && node->ParentSeg == seg && ((node->Size << MinShift) + (unsigned __int64)node) == end)
    {
        FreeBlocks -= node->Size;
        SizeTree.Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(node);
        AddrTree.Remove(node);
        pushNode(node, seg, (incSize >> MinShift) + node->Size);
    }
    else
    {
        pushNode((DualTNode*)end, seg, incSize >> MinShift);
    }
    seg->Size += incSize;
}

}
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_Extend

// @f4 0x142121700
namespace ns_Scaleform_RadixTree_FindGrEq_HeapPT_AllocLite {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static const DualTNode* GetChild(const DualTNode* n, UPInt i) { return n->AddrChild[i]; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the smallest key >= key, or null.
        // src: PC_PDB_2019 0x142121700
        const T* FindGrEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* rst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* rt = Accessor::GetChild(node, 1);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (rt && rt != node)
                    {
                        rst = rt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = rst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }

        T* Root;
    };

    template const HeapPT::DualTNode* RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::AddrAccessor>::FindGrEq(UPInt key) const;
}
}   // namespace ns_Scaleform_RadixTree_FindGrEq_HeapPT_AllocLite

// @f4 0x1421217b0
namespace ns_Scaleform_RadixTree_FindGrEq_HeapPT_AllocLite_2 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static const DualTNode* GetChild(const DualTNode* n, UPInt i) { return n->AddrChild[i]; }
            };

            // Orders the size tree by the free block size.
            struct SizeAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return n->Size; }
                static const DualTNode* GetChild(const DualTNode* n, UPInt i) { return n->Child[i]; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the smallest key >= key, or null.
        // src: PC_PDB_2019 0x1421217b0
        const T* FindGrEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* rst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* rt = Accessor::GetChild(node, 1);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (rt && rt != node)
                    {
                        rst = rt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = rst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }

        T* Root;
    };

    template const HeapPT::DualTNode* RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::SizeAccessor>::FindGrEq(UPInt key) const;
}
}   // namespace ns_Scaleform_RadixTree_FindGrEq_HeapPT_AllocLite_2

// @f4 0x142121860
namespace ns_Scaleform_RadixTree_FindLeEq_HeapPT_AllocLite {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static const DualTNode* GetChild(const DualTNode* n, UPInt i) { return n->AddrChild[i]; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the largest key <= key, or null.
        // src: PC_PDB_2019 0x142121860
        const T* FindLeEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* lst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* lt = Accessor::GetChild(node, 0);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (lt && lt != node)
                    {
                        lst = lt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = lst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 1) != 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }

        T* Root;
    };

    template const HeapPT::DualTNode* RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::AddrAccessor>::FindLeEq(UPInt key) const;
}
}   // namespace ns_Scaleform_RadixTree_FindLeEq_HeapPT_AllocLite

// @f4 0x142121910
namespace ns_Scaleform_HeapPT_AllocLite_Free {
// src: PC_PDB_2019 0x142121910 (function name, class names, parameter names)
// src: PDB 1.10.155 (members, layouts, methods of the stand-in types)
namespace Scaleform
{
    namespace HeapPT
    {
        struct HdrPage;

        // src: PDB 1.10.155 (members and layout)
        struct TreeSeg
        {
            TreeSeg* AddrParent;
            TreeSeg* AddrChild[2];
            HdrPage* Headers;
            unsigned char* Buffer;
            unsigned __int64 Size;
            unsigned __int64 UseCount;
            unsigned long AlignShift;
            unsigned long HeadBytes;
        };

        struct DualTNode;
    }

    // src: PDB 1.10.155 (members)
    template <class Elem>
    struct ListNode
    {
        Elem* pPrev;
        Elem* pNext;
    };

    namespace HeapPT
    {
        // src: PDB 1.10.155 (base and members)
        struct DualTNode : public ListNode<DualTNode>
        {
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg* ParentSeg;
            unsigned __int64 Size;
        };
    }

    // src: PDB 1.10.155 (class template: the root, Remove, FindGrEq and FindLeEq)
    template <class Item, class Policy>
    class RadixTree
    {
    public:
        void Remove(Item* node);
        const Item* FindGrEq(unsigned __int64 key) const;
        const Item* FindLeEq(unsigned __int64 key) const;

        Item* Root;
    };

    // src: PDB 1.10.155 (class template: the tree and Remove)
    template <class Item, class Policy>
    class RadixTreeMulti
    {
    public:
        // src: PDB 1.10.155 RadixTreeMulti<DualTNode, SizeAccessor>::Remove (no name in the shared map)
        void Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(Item* node);

        RadixTree<Item, Policy> Tree;
    };

    namespace HeapPT
    {
        // src: PDB 1.10.155 (class: the members, Free, pushNode and pullNode)
        class AllocLite
        {
        public:
            struct SizeAccessor
            {
            };

            struct AddrAccessor
            {
            };

            void Free(TreeSeg* seg, void* ptr, unsigned __int64 size, unsigned __int64 alignSize);

        private:
            void pushNode(DualTNode* node, TreeSeg* seg, unsigned __int64 blocks);
            void pullNode(DualTNode* node);

            unsigned __int64 MinShift;
            unsigned __int64 MinSize;
            unsigned __int64 MinMask;
            RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;
            RadixTree<DualTNode, AddrAccessor> AddrTree;
            unsigned __int64 FreeBlocks;
        };

        // src: PDB 1.10.155 (AllocLite::pullNode: the body, proven at its own address)
        // @f4-second-body 0x1421224b0
        inline void AllocLite::pullNode(DualTNode* node)
        {
            FreeBlocks -= node->Size;
            SizeTree.Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(node);
            AddrTree.Remove(node);
        }

        void AllocLite::Free(TreeSeg* seg, void* ptr, unsigned __int64 size, unsigned __int64 alignSize)
        {
            if (size < MinSize)
                size = MinSize;

            if (alignSize < MinSize)
                alignSize = MinSize;

            size = (size + alignSize - 1) & ~(alignSize - 1);

            DualTNode* prev = (DualTNode*)AddrTree.FindLeEq((unsigned __int64)ptr);
            DualTNode* next = (DualTNode*)AddrTree.FindGrEq((unsigned __int64)ptr + size);

            if ((unsigned char*)prev == 0 || prev->ParentSeg != seg ||
                (unsigned char*)prev + (prev->Size << MinShift) != (unsigned char*)ptr)
            {
                prev = 0;
            }

            if ((unsigned char*)next == 0 || next->ParentSeg != seg ||
                (unsigned char*)next != (unsigned char*)ptr + size)
            {
                next = 0;
            }

            DualTNode* node = (DualTNode*)ptr;
            node->Size = size >> MinShift;
            node->ParentSeg = seg;

            unsigned __int64 mergeSize = node->Size;
            DualTNode* mergeNode = node;
            if (prev)
            {
                mergeNode = prev;
                mergeSize += prev->Size;
                pullNode(prev);
            }
            if (next)
            {
                mergeSize += next->Size;
                pullNode(next);
            }
            pushNode(mergeNode, seg, mergeSize);
        }
    }
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_Free

// @f4 0x142121b40
namespace ns_Scaleform_HeapPT_AllocLite_InitSegment {
namespace Scaleform
{
	namespace HeapPT
	{
		struct DualTNode;

		struct TreeSeg
		{
			uint8_t unk00[0x20];
			uint8_t* Buffer;  // 20
			size_t Size;      // 28
		};

		class AllocLite
		{
		public:
			void InitSegment(TreeSeg* seg);

		private:
			void pushNode(DualTNode* node, TreeSeg* seg, size_t blocks);

		public:
			size_t MinAlignShift;  // 00
		};

		// src: PC_PDB_2019 0x142121b40
		void AllocLite::InitSegment(TreeSeg* seg)
		{
			pushNode(reinterpret_cast<DualTNode*>(seg->Buffer), seg, seg->Size >> MinAlignShift);
		}
	}
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_InitSegment

// @f4 0x142121b60
namespace ns_Scaleform_RadixTree_Insert_HeapPT_AllocLite {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->AddrChild[i]; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->AddrParent = p; }
                static void ClearLinks(DualTNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
            };

            // Orders the size tree by the free block size.
            struct SizeAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return n->Size; }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->Child[i]; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->Parent = p; }
                static void ClearLinks(DualTNode* n) { n->Parent = n->Child[0] = n->Child[1] = 0; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // Links node in; returns the node already holding its key (node is then left out), or null.
        // src: PC_PDB_2019 0x142121b60
        T* Insert(T* node)
        {
            Accessor::ClearLinks(node);
            if (Root == 0)
            {
                Root = node;
                Accessor::SetParent(node, (T*)&Root);
                return 0;
            }
            UPInt key = Accessor::GetKey(node);
            UPInt bits = key;
            T* head = Root;
            while (Accessor::GetKey(head) != key)
            {
                T** link = Accessor::GetChildPtr(head, bits >> (8 * sizeof(UPInt) - 1));
                bits <<= 1;
                T* child = *link;
                if (child == 0)
                {
                    *link = node;
                    Accessor::SetParent(node, head);
                    return 0;
                }
                head = child;
            }
            return head;
        }

        T* Root;
    };

    template HeapPT::DualTNode* RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::AddrAccessor>::Insert(HeapPT::DualTNode* node);
}
}   // namespace ns_Scaleform_RadixTree_Insert_HeapPT_AllocLite

// @f4 0x142121bc0
namespace ns_Scaleform_RadixTree_Insert_HeapPT_AllocLite_2 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->AddrChild[i]; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->AddrParent = p; }
                static void ClearLinks(DualTNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
            };

            // Orders the size tree by the free block size.
            struct SizeAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return n->Size; }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->Child[i]; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->Parent = p; }
                static void ClearLinks(DualTNode* n) { n->Parent = n->Child[0] = n->Child[1] = 0; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // Links node in; returns the node already holding its key (node is then left out), or null.
        // src: PC_PDB_2019 0x142121bc0
        T* Insert(T* node)
        {
            Accessor::ClearLinks(node);
            if (Root == 0)
            {
                Root = node;
                Accessor::SetParent(node, (T*)&Root);
                return 0;
            }
            UPInt key = Accessor::GetKey(node);
            UPInt bits = key;
            T* head = Root;
            while (Accessor::GetKey(head) != key)
            {
                T** link = Accessor::GetChildPtr(head, bits >> (8 * sizeof(UPInt) - 1));
                bits <<= 1;
                T* child = *link;
                if (child == 0)
                {
                    *link = node;
                    Accessor::SetParent(node, head);
                    return 0;
                }
                head = child;
            }
            return head;
        }

        T* Root;
    };

    template HeapPT::DualTNode* RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::SizeAccessor>::Insert(HeapPT::DualTNode* node);
}
}   // namespace ns_Scaleform_RadixTree_Insert_HeapPT_AllocLite_2

// @f4 0x142121c20
namespace ns_Scaleform_RadixTreeMulti_Insert_Scaleform_HeapPT_DualTNode {
// src: reasoned name unknown; kept as the placeholder (Scaleform::RadixTreeMulti<HeapPT::DualTNode, ...>::Insert).
// Inserts a free-block node into the radix tree keyed by block size; equal sizes share a ring list.

struct DualTNode142121c20
{
    DualTNode142121c20* pPrev;
    DualTNode142121c20* pNext;
    DualTNode142121c20* Parent;
    DualTNode142121c20* Child[2];
    uint8_t unk28[0x48 - 0x28];
    size_t Size;
};

struct RadixTree
{
    void Scaleform_RadixTreeMulti_Insert(DualTNode142121c20* node);

    DualTNode142121c20* Root;
};

void RadixTree::Scaleform_RadixTreeMulti_Insert(DualTNode142121c20* node)
{
    node->pNext = node->pPrev = node;
    node->Parent = node->Child[0] = node->Child[1] = 0;
    DualTNode142121c20* parent = Root;
    if (parent == 0)
    {
        Root = node;
        node->Parent = (DualTNode142121c20*)&Root;
        return;
    }
    size_t size = node->Size;
    size_t key = size;
    while (parent->Size != size)
    {
        DualTNode142121c20** link = &parent->Child[key >> 63];
        key <<= 1;
        DualTNode142121c20* child = *link;
        if (child == 0)
        {
            *link = node;
            node->Parent = parent;
            return;
        }
        parent = child;
    }
    node->pNext = parent->pNext;
    node->pPrev = parent;
    parent->pNext = node;
    node->pNext->pPrev = node;
}
}   // namespace ns_Scaleform_RadixTreeMulti_Insert_Scaleform_HeapPT_DualTNode

// @f4 0x142121ca0
namespace ns_Scaleform_RadixTreeMulti_PullBestGrEq_HeapPT_AllocLite {
// Scaleform_RadixTreeMulti_PullBestGrEq_HeapPT_AllocLite: RadixTreeMulti::PullBestGrEq — pull the best node at or above a key.
extern "C"
{
    struct DualTNode;
    DualTNode const* Scaleform_RadixTree_FindGrEq_HeapPT_AllocLite(void const* tree, unsigned __int64 key);
    void Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(void* tree, DualTNode* node);
}

struct DualTNode
{
    void* unk00;
    void* unk08;
};

struct PullResult
{
    DualTNode* m_node;
};

PullResult Scaleform_RadixTreeMulti_PullBestGrEq_HeapPT_AllocLite(void* self, unsigned __int64 key)
{
    PullResult result;
    DualTNode const* found = Scaleform_RadixTree_FindGrEq_HeapPT_AllocLite(self, key);
    result.m_node = (DualTNode*)found;
    if (found != 0)
    {
        DualTNode* node = (DualTNode*)found->unk08;
        Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(self, node);
        result.m_node = node;
    }
    return result;
}
}   // namespace ns_Scaleform_RadixTreeMulti_PullBestGrEq_HeapPT_AllocLite

// @f4 0x142121ce0
namespace ns_Scaleform_HeapPT_AllocLite_ReallocInPlace {
// src: PC_PDB_2019 0x142121ce0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (FindGrEq)
    template <class NodeType, class KeyAccess>
    class RadixTree
    {
    public:
        const NodeType* FindGrEq(unsigned __int64 key) const;

        NodeType* Root;
    };

    // src: PDB 1.10.155 (layout)
    template <class NodeType, class KeyAccess>
    class RadixTreeMulti
    {
    public:
        NodeType* Root;
    };

    namespace HeapPT
    {
        struct HdrPage;

        // src: PDB 1.10.155 (members)
        struct TreeSeg
        {
            TreeSeg* AddrParent;
            TreeSeg* AddrChild[2];
            HdrPage* Headers;
            unsigned char* Buffer;
            unsigned __int64 Size;
            unsigned __int64 UseCount;
            unsigned long AlignShift;
            unsigned long HeadBytes;
        };

        // src: PDB 1.10.155 (members; the list node base as an offset gap)
        struct DualTNode
        {
            uint8_t unknown000[0x10];
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg* ParentSeg;
            unsigned __int64 Size;
        };

        // src: PDB 1.10.155 (members, ReallocResult, SizeAccessor, AddrAccessor, Free, pullNode, splitNode, ReallocInPlace)
        class AllocLite
        {
        public:
            enum ReallocResult
            {
                ReallocSucceeded = 0,
                ReallocShrinkedAtTail = 1,
                ReallocFailed = 2,
                ReallocFailedAtTail = 3
            };

            struct SizeAccessor;
            struct AddrAccessor;

            void Free(TreeSeg* seg, void* ptr, unsigned __int64 size, unsigned __int64 alignSize);
            ReallocResult ReallocInPlace(TreeSeg* seg, void* ptr, unsigned __int64 oldSize, unsigned __int64 newSize,
                                         unsigned __int64 alignSize);

        private:
            void pullNode(DualTNode* node);
            void splitNode(DualTNode* node, unsigned char* start, unsigned __int64 size);

            unsigned __int64 MinShift;
            unsigned __int64 MinSize;
            unsigned __int64 MinMask;
            RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;
            RadixTree<DualTNode, AddrAccessor> AddrTree;
            unsigned __int64 FreeBlocks;
        };

        // grows the block into the free block right after it, or gives back its tail when it shrinks
        AllocLite::ReallocResult AllocLite::ReallocInPlace(TreeSeg* seg, void* ptr, unsigned __int64 oldSize,
                                                           unsigned __int64 newSize, unsigned __int64 alignSize)
        {
            if (alignSize < MinSize)
            {
                alignSize = MinSize;
            }
            oldSize = (oldSize + alignSize - 1) & ~(alignSize - 1);
            newSize = (newSize + alignSize - 1) & ~(alignSize - 1);

            if (newSize == oldSize)
            {
                return ReallocSucceeded;
            }

            unsigned char* block = static_cast<unsigned char*>(ptr);
            if (newSize > oldSize)
            {
                DualTNode* next = const_cast<DualTNode*>(AddrTree.FindGrEq(reinterpret_cast<unsigned __int64>(block) + oldSize));
                if (next && next->ParentSeg == seg && reinterpret_cast<unsigned char*>(next) == block + oldSize)
                {
                    unsigned __int64 nextBytes = next->Size << MinShift;
                    if (block + newSize <= reinterpret_cast<unsigned char*>(next) + nextBytes)
                    {
                        pullNode(next);
                        splitNode(next, reinterpret_cast<unsigned char*>(next), newSize - oldSize);
                        return ReallocSucceeded;
                    }
                    if (reinterpret_cast<unsigned char*>(next) + nextBytes == seg->Buffer + seg->Size)
                    {
                        return ReallocFailedAtTail;
                    }
                }
                if (block + oldSize == seg->Buffer + seg->Size)
                {
                    return ReallocFailedAtTail;
                }
                return ReallocFailed;
            }

            Free(seg, block + newSize, oldSize - newSize, alignSize);

            unsigned __int64 tailBytes = reinterpret_cast<DualTNode*>(block + newSize)->Size << MinShift;
            unsigned char* segEnd = seg->Buffer + seg->Size;
            return (block + newSize + tailBytes == segEnd) ? ReallocShrinkedAtTail : ReallocSucceeded;
        }
    }
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_ReallocInPlace

// @f4 0x142121e30
namespace ns_Scaleform_HeapPT_AllocLite_ReleaseSegment {
extern void Scaleform_RadixTree_Remove_HeapPT_AllocLite(uint64_t, uint64_t);
extern void Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode(uint64_t, uint64_t);

void Scaleform_HeapPT_AllocLite_ReleaseSegment(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument2 + 0x20);
  *(int64_t *)(argument1 + 0x28) = *(int64_t *)(argument1 + 0x28) - *(int64_t *)(value1 + 0x48);
  Scaleform_RadixTreeMulti_Remove_Scaleform_HeapPT_DualTNode((uint64_t)(argument1 + 0x18), (uint64_t)(value1));
  Scaleform_RadixTree_Remove_HeapPT_AllocLite((uint64_t)(argument1 + 0x20), (uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_ReleaseSegment

// @f4 0x142121ed0
namespace ns_Scaleform_RadixTree_Remove_HeapPT_AllocLite {
namespace Scaleform {
template <class T> struct ListNode { T* pPrev; T* pNext; };
namespace HeapPT {
struct DualTNode : ListNode<DualTNode> {
    DualTNode* Parent;       // 10
    DualTNode* Child[2];     // 18
    DualTNode* AddrParent;   // 28
    DualTNode* AddrChild[2]; // 30
    uintptr_t Size;          // 40
    uintptr_t unk48;
};
class AllocLite {
public:
    struct AddrAccessor {
        static DualTNode* GetChild(DualTNode* n, uintptr_t i) { return n->AddrChild[i]; }
        static DualTNode** GetChildPtr(DualTNode* n, uintptr_t i) { return &n->AddrChild[i]; }
        static DualTNode* GetParent(DualTNode* n) { return n->AddrParent; }
        static void SetParent(DualTNode* n, DualTNode* p) { n->AddrParent = p; }
        static void SetChild(DualTNode* n, uintptr_t i, DualTNode* c) { n->AddrChild[i] = c; }
        static void ClearLinks(DualTNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
    };
};
}
template <class T, class Accessor>
class RadixTree {
public:
    void Remove(T* node);
    T* Root;
};
}

using namespace Scaleform;
using namespace Scaleform::HeapPT;

// src: PC_PDB_2019 0x142121ed0
template <>
void RadixTree<DualTNode, AllocLite::AddrAccessor>::Remove(DualTNode* node) {
    typedef AllocLite::AddrAccessor A;
    DualTNode* r;
    DualTNode** rp;
    if (((r = *(rp = A::GetChildPtr(node, 1))) != 0) ||
        ((r = *(rp = A::GetChildPtr(node, 0))) != 0)) {
        DualTNode** cp;
        while ((*(cp = A::GetChildPtr(r, 1)) != 0) ||
               (*(cp = A::GetChildPtr(r, 0)) != 0)) {
            r = *(rp = cp);
        }
        *rp = 0;
    }
    DualTNode* xp = A::GetParent(node);
    if (xp != 0) {
        if (node == Root)
            Root = r;
        else
            A::SetChild(xp, A::GetChild(xp, 0) != node, r);
        if (r != 0) {
            DualTNode* c0;
            DualTNode* c1;
            A::SetParent(r, xp);
            if ((c0 = A::GetChild(node, 0)) != 0) {
                A::SetChild(r, 0, c0);
                A::SetParent(c0, r);
            }
            if ((c1 = A::GetChild(node, 1)) != 0) {
                A::SetChild(r, 1, c1);
                A::SetParent(c1, r);
            }
        }
    }
    A::ClearLinks(node);
}
}   // namespace ns_Scaleform_RadixTree_Remove_HeapPT_AllocLite

// @f4 0x142121ff0
namespace ns_Scaleform_RadixTree_Remove_HeapPT_AllocLite_2 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->AddrChild[i]; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->AddrParent = p; }
                static void ClearLinks(DualTNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
            };

            // Orders the size tree by the free block size.
            struct SizeAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return n->Size; }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->Child[i]; }
                static DualTNode* GetChild(DualTNode* n, UPInt i) { return n->Child[i]; }
                static DualTNode* GetParent(DualTNode* n) { return n->Parent; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->Parent = p; }
                static void SetChild(DualTNode* n, UPInt i, DualTNode* c) { n->Child[i] = c; }
                static void ClearLinks(DualTNode* n) { n->Parent = n->Child[0] = n->Child[1] = 0; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // Unlinks node, moving a leaf of its subtree into its place.
        // src: PC_PDB_2019 0x142121ff0
        void Remove(T* node)
        {
            T** link = Accessor::GetChildPtr(node, 1);
            T* repl = *link;
            if (repl == 0)
            {
                link = Accessor::GetChildPtr(node, 0);
                repl = *link;
            }
            if (repl)
            {
                for (;;)
                {
                    T** next = Accessor::GetChildPtr(repl, 1);
                    T* child = *next;
                    if (child == 0)
                    {
                        next = Accessor::GetChildPtr(repl, 0);
                        child = *next;
                        if (child == 0)
                        {
                            break;
                        }
                    }
                    link = next;
                    repl = child;
                }
                *link = 0;
            }
            T* parent = Accessor::GetParent(node);
            if (parent)
            {
                if (node == Root)
                {
                    Root = repl;
                }
                else
                {
                    Accessor::SetChild(parent, Accessor::GetChild(parent, 0) != node, repl);
                }
                if (repl)
                {
                    Accessor::SetParent(repl, parent);
                    T* child = Accessor::GetChild(node, 0);
                    if (child)
                    {
                        Accessor::SetChild(repl, 0, child);
                        Accessor::SetParent(child, repl);
                    }
                    child = Accessor::GetChild(node, 1);
                    if (child)
                    {
                        Accessor::SetChild(repl, 1, child);
                        Accessor::SetParent(child, repl);
                    }
                }
            }
            Accessor::ClearLinks(node);
        }

        T* Root;
    };

    template void RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::SizeAccessor>::Remove(HeapPT::DualTNode* node);
}
}   // namespace ns_Scaleform_RadixTree_Remove_HeapPT_AllocLite_2
