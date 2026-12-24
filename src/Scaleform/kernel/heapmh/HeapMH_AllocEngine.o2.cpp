// Functions of Scaleform/kernel/heapmh/HeapMH_AllocEngine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <new>
#include <stdint.h>
#include <Windows.h>

// @f4 0x14211ebe0
namespace ns_Scaleform_HeapMH_AllocEngineMH_ctor {
namespace Scaleform
{
class SysAlloc
{
public:
    unsigned char m_pad_0000[8];
};

class MemoryHeapMH
{
public:
    unsigned char m_pad_0000[216];
};

namespace HeapMH
{
class PageMH
{
public:
    unsigned char m_pad_0000[8];
};

// An empty intrusive list points at itself in both directions.
template <class T>
class List
{
public:
    List() : m_pNext(this), m_pPrev(this)
    {
    }

    List* m_pNext;                                          // +0x00
    List* m_pPrev;                                          // +0x08
};

class AllocBitSet2MH
{
public:
    AllocBitSet2MH();

    unsigned char m_pad_0000[520];
};

class AllocEngineMH
{
public:
    AllocEngineMH(SysAlloc* sysAlloc, MemoryHeapMH* heap, unsigned __int64 minAlignSize, unsigned __int64 limit);

    SysAlloc* pSysAlloc;                                    // +0x000
    MemoryHeapMH* pHeap;                                    // +0x008
    unsigned __int64 MinAlignSize;                          // +0x010
    AllocBitSet2MH Allocator;                               // +0x018
    List<PageMH> Pages;                                     // +0x220
    unsigned __int64 Footprint;                             // +0x230
    unsigned __int64 UsedSpace;                             // +0x238
    unsigned __int64 Limit;                                 // +0x240
    void* pLimHandler;                                      // +0x248
    unsigned __int64 UseCount;                              // +0x250
};
}
}

// src: PC_PDB_2019 0x14211ebe0
Scaleform::HeapMH::AllocEngineMH::AllocEngineMH(Scaleform::SysAlloc* sysAlloc, Scaleform::MemoryHeapMH* heap,
                                               unsigned __int64 minAlignSize, unsigned __int64 limit)
    : pSysAlloc(sysAlloc)
    , pHeap(heap)
    , MinAlignSize(minAlignSize < 8 ? 8 : minAlignSize)
    , Allocator()
    , Pages()
    , Footprint(0)
    , UsedSpace(0)
    , Limit(limit)
    , pLimHandler(0)
    , UseCount(0)
{
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_ctor

// @f4 0x14211ec50
namespace ns_Scaleform_LockSafe_TmpUnlocker_ctor {
// Reference: saved FNV scoped-critical-section holder pattern. Target specifically calls LeaveCriticalSection, not enter.
struct UnlockScope {CRITICAL_SECTION* section;UnlockScope* Scaleform_LockSafe_TmpUnlocker_ctor(CRITICAL_SECTION*);};
UnlockScope* UnlockScope::Scaleform_LockSafe_TmpUnlocker_ctor(CRITICAL_SECTION* value){section=value;LeaveCriticalSection(section);return this;}
}   // namespace ns_Scaleform_LockSafe_TmpUnlocker_ctor

// @f4 0x14211ec90
namespace ns_Scaleform_HeapMH_RootMH_AddToGlobalTree {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class SysAlloc;
class MemoryHeapMH;

template <class T, class Accessor>
class RadixTree {
public:
    bool Insert(T* node)
    {
        T** pRoot = &Root;
        if (Root == 0) {
            *pRoot = node;
            Accessor::SetParent(node, (T*)pRoot);
            return true;
        }
        UPInt key = Accessor::GetKey(node);
        T* pn = *pRoot;
        for (; Accessor::GetKey(pn) != Accessor::GetKey(node);) {
            T** pp = &Accessor::GetChildRef(pn, key >> (sizeof(UPInt) * 8 - 1));
            key <<= 1;
            if (*pp == 0) {
                *pp = node;
                Accessor::SetParent(node, pn);
                return true;
            }
            pn = *pp;
        }
        return false;
    }

    T* Root;
};

namespace HeapMH {

    struct NodeMH {
        NodeMH* Parent;
        NodeMH* Child[2];
        UPInt pHeap;
        UPInt Align;
    };

    struct TreeNodeAccessor {
        static UPInt GetKey(const NodeMH* n) { return UPInt(n); }
        static NodeMH*& GetChildRef(NodeMH* n, UPInt i) { return n->Child[i]; }
        static void SetChild(NodeMH* n, UPInt i, NodeMH* c) { n->Child[i] = c; }
        static void SetParent(NodeMH* n, NodeMH* p) { n->Parent = p; }
    };

    class RootMH {
    public:
        NodeMH* AddToGlobalTree(UByte* ptr, UPInt size, UPInt align, MemoryHeapMH* heap);

        SysAlloc* pSysAlloc;
        uint64_t RootLock0, RootLock1, RootLock2, RootLock3, RootLock4;
        uint64_t FreePages0, FreePages1;
        unsigned int TableCount;
        RadixTree<NodeMH, TreeNodeAccessor> HeapTree;
    };

    // src: PC_PDB_2019 0x14211ec90
    NodeMH* RootMH::AddToGlobalTree(UByte* ptr, UPInt size, UPInt align, MemoryHeapMH* heap)
    {
        NodeMH* node = (NodeMH*)(ptr + size);
        switch (align) {
        case 1:
        case 2:
        case 4:
            node->pHeap = UPInt(heap);
            break;
        case 8:
            node->pHeap = UPInt(heap) | 1;
            break;
        case 16:
            node->pHeap = UPInt(heap) | 2;
            break;
        default:
            node->pHeap = UPInt(heap) | 3;
            node->Align = align;
            break;
        }
        node->Parent = node->Child[0] = node->Child[1] = 0;
        HeapTree.Insert(node);
        return node;
    }

}
}
}   // namespace ns_Scaleform_HeapMH_RootMH_AddToGlobalTree

// @f4 0x14211ef80
namespace ns_Scaleform_HeapMH_AllocEngineMH_Free_Scaleform_HeapMH_NodeMH_void_bool {
namespace Scaleform {

class SysAlloc
{
public:
    virtual ~SysAlloc();
    virtual bool InitHeapEngine(const void* heapDesc);
    virtual void ShutdownHeapEngine();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align);
    virtual bool Free(void* ptr, unsigned __int64 size, unsigned __int64 align);
};

template<class T, class Accessor> class RadixTree
{
public:
    void Remove(T* node);
};

namespace HeapMH {

struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    unsigned __int64 pHeap;
    unsigned __int64 Align;

    unsigned __int64 GetAlign() const
    {
        if ((pHeap & 3) < 3)
            return unsigned __int64(1) << ((pHeap & 3) + 2);
        return Align;
    }
};

struct TreeNodeAccessor;

struct RootMH
{
    void* pSysAlloc;
    unsigned char Lock[0x40];
    RadixTree<NodeMH, TreeNodeAccessor> TreeNodes;

    void RemoveNode(NodeMH* node) { TreeNodes.Remove(node); }
};

struct AllocBitSet2MH
{
    unsigned char Storage[0x208];
};

struct PageList
{
    void* pFirst;
    void* pLast;
};

class AllocEngineMH
{
public:
    SysAlloc* pSysAlloc;
    void* pHeap;
    unsigned __int64 MinAlignSize;
    AllocBitSet2MH Allocator;
    PageList Pages;
    unsigned __int64 Footprint;
    unsigned __int64 UsedSpace;
    unsigned __int64 Limit;
    void* pLimHandler;
    unsigned __int64 UseCount;

    void Free(NodeMH* node, void* ptr, bool);
};

}
}

extern Scaleform::HeapMH::RootMH* Scaleform_HeapMH_GlobalRootMH;

// src: PC_PDB_2019 0x14211ef80
void Scaleform::HeapMH::AllocEngineMH::Free(NodeMH* node, void* ptr, bool)
{
    Scaleform_HeapMH_GlobalRootMH->RemoveNode(node);
    unsigned __int64 align = node->GetAlign();
    unsigned __int64 headerSize = (align <= 16) ? 0x20 : 0x28;
    unsigned __int64 size = (unsigned char*)node + headerSize - (unsigned char*)ptr;
    UseCount--;
    Footprint -= size;
    UsedSpace -= size - headerSize;
    pSysAlloc->Free(ptr, size, align);
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_Free_Scaleform_HeapMH_NodeMH_void_bool
