// Functions of Scaleform/kernel/heapmh/HeapMH_FreeBin in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <errno.h>
#include <stdio.h>
#include <stdint.h>

// @f4 0x14241cc80
namespace ns_Scaleform_HeapMH_ListBinMH_ctor {
void memset_2(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* Scaleform_HeapMH_ListBinMH_ctor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = 0;
    memset_2((arg0 + 0x8), 0, 0x200);
    return arg0;
}
}   // namespace ns_Scaleform_HeapMH_ListBinMH_ctor

// @f4 0x14241ccf0
namespace ns_Scaleform_HeapMH_ListBinMH_GetAlignedPtr {
// src: reasoned - rounds up using the supplied alignment mask.
unsigned __int64 RoundUpByMask(unsigned __int64 value, unsigned __int64 mask)
{
    return (value + mask) & ~mask;
}
}   // namespace ns_Scaleform_HeapMH_ListBinMH_GetAlignedPtr

// @f4 0x14241cd00
namespace ns_Scaleform_HeapMH_BinNodeMH_GetNext {
struct Record
{
    unsigned __int64 field00;
    unsigned __int64 taggedValue;
};

// src: reasoned - removes the low four tag bits from the stored value.
unsigned __int64 GetValueWithoutLowTags(const Record* record)
{
    return record->taggedValue & ~15ULL;
}
}   // namespace ns_Scaleform_HeapMH_BinNodeMH_GetNext

// @f4 0x14241cd10
namespace ns_Scaleform_HeapMH_BinNodeMH_GetPrev {
// Returns the stored pointer with its low tag bits cleared, i.e. rounded down
// to a 16-byte boundary.
void* Scaleform_HeapMH_BinNodeMH_GetPrev(void* const* p)
{
    return (void*)((uintptr_t)*p & ~(uintptr_t)0xF);
}
}   // namespace ns_Scaleform_HeapMH_BinNodeMH_GetPrev

// @f4 0x14241cd20
namespace ns_Scaleform_HeapMH_BinNodeMH_GetPrevBlocks {
struct Source
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint32_t unknown008;
    uint8_t unknown00c[4];
};

uint64_t Scaleform_HeapMH_BinNodeMH_GetPrevBlocks(Source* source)
{
    uint64_t high = source[-1].unknown008 & 0xf;
    uint64_t low = source[-1].unknown000 & 0xf;
    return (high << 4) | low;
}
}   // namespace ns_Scaleform_HeapMH_BinNodeMH_GetPrevBlocks

// @f4 0x14241cd40
namespace ns_Scaleform_HeapMH_BinNodeMH_GetPrevBytes {
uint64_t Scaleform_HeapMH_BinNodeMH_GetPrevBytes(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 - 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 - 0x10);
    return (((static_cast<uint64_t>((value1 & 15)) << 4) | static_cast<uint64_t>((value2 & 15))) << 4);
}
}   // namespace ns_Scaleform_HeapMH_BinNodeMH_GetPrevBytes

// @f4 0x14241cd60
namespace ns_Scaleform_HeapMH_ListBinMH_Merge {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp, ListBinMH::Merge (SF_64BIT_POINTERS)
// src: PC_PDB_2019 0x14241cd60
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

namespace Scaleform {

namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
{
    return (a < b) ? a : b;
}
}

namespace HeapMH {

struct PageMH
{
    enum
    {
        PageSize    = 4096,
        PageMask    = PageSize-1,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
    };
    void* pPrev;
    void* pNext;
    void* pHeap;
    UByte* Start;
};

struct BinNodeMH
{
    enum { MinBlocks = 2 };
    UPInt   Prev;
    UPInt   Next;
    PageMH* Page;

    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }

    UPInt GetBytes() const
    {
        return GetBlocks() << PageMH::UnitShift;
    }

    UPInt GetPrevBlocks() const
    {
        const UPInt* tail  = ((const UPInt*)this) - 2;
        return (tail[0] & 0xF) | ((tail[1] & 0xF) << 4);
    }

    UPInt GetPrevBytes() const
    {
        return GetPrevBlocks() << PageMH::UnitShift;
    }

    void SetBlocks(UPInt blocks)
    {
        UPInt bytes = blocks << PageMH::UnitShift;
        UPInt* tail  = ((UPInt*)this) + bytes / sizeof(UPInt) - 2;
        tail[0] = Prev = (Prev & ~UPInt(0xF)) | (blocks & 0xF);
        tail[1] = Next = (Next & ~UPInt(0xF)) | (blocks >> 4);
    }

    void SetPage(PageMH* page)
    {
        if (GetBlocks() > MinBlocks)
            Page = page;
    }

    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }

    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};

struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };

    void        Pull(UByte* node);
    void        Merge(UByte* node, UPInt bytes, bool left, bool right, PageMH* page);

private:
    void        pushNode(UPInt idx, BinNodeMH* node);
    BinNodeMH*  getPrevAdjacent(UByte* node) const;
    BinNodeMH*  getNextAdjacent(UByte* node) const;

    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};

inline void ListBinMH::pushNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (root)
    {
        node->SetPrev(root);
        node->SetNext(root->GetNext());
        root->GetNext()->SetPrev(node);
        root->SetNext(node);
    }
    else
    {
        node->SetPrev(node);
        node->SetNext(node);
    }
    Roots[idx] = node;
    Mask |= UPInt(1) << idx;
}

inline BinNodeMH* ListBinMH::getPrevAdjacent(UByte* node) const
{
    return (BinNodeMH*)(node - ((BinNodeMH*)node)->GetPrevBytes());
}

inline BinNodeMH* ListBinMH::getNextAdjacent(UByte* node) const
{
    return (BinNodeMH*)(node + ((BinNodeMH*)node)->GetBytes());
}

void ListBinMH::Merge(UByte* node, UPInt bytes, bool left, bool right, PageMH* page)
{
    BinNodeMH* mergeNode = (BinNodeMH*)node;
    UPInt      mergeSize = bytes >> PageMH::UnitShift;

    mergeNode->SetBlocks(mergeSize);
    if (left)
    {
        mergeNode  = getPrevAdjacent(node);
        mergeSize += mergeNode->GetBlocks();
        Pull((UByte*)mergeNode);
    }
    if (right)
    {
        BinNodeMH* nextAdjacent = getNextAdjacent(node);
        mergeSize += nextAdjacent->GetBlocks();
        Pull((UByte*)nextAdjacent);
    }
    mergeNode->SetBlocks(mergeSize);
    mergeNode->SetPage(page);
    pushNode(Alg::Min<UPInt>(mergeSize-1, BinSize-1), mergeNode);
}

}}
}   // namespace ns_Scaleform_HeapMH_ListBinMH_Merge

// @f4 0x14241cf40
namespace ns_Scaleform_HeapMH_ListBinMH_Pull {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on pullNode (kernel/heapmh/heapmh_freebin.cpp:58).
// src: PC_PDB_2019 0x14241cf40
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
};
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    void        Pull(UByte* node);
private:
    void        pullNode(UPInt idx, BinNodeMH* node);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace HeapMH {
__forceinline void ListBinMH::pullNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (node != root)
    {
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    if (root != root->GetNext())
    {
        Roots[idx] = root->GetNext();
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
void ListBinMH::Pull(UByte* node)
{
    BinNodeMH* tn = (BinNodeMH*)node;
    UPInt blocks = tn->GetBlocks();
    pullNode(Alg::Min<UPInt>(blocks-1, BinSize-1), tn);
}
}}
}   // namespace ns_Scaleform_HeapMH_ListBinMH_Pull
