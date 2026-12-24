// Functions of bscore/AbstractHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141b1f110
namespace ns_AbstractHeap_CleanEnd {
class HeapBlock {
public:
    unsigned __int64 GetSize() const { return uiHeader & 0x1fffffffffffffffull; }
    bool IsFree() const { return (uiHeader >> 62) & 1; }

    unsigned __int64 uiHeader;
    HeapBlock* pPrev;
    HeapBlock* pNext;
    void* pUnk18;
};

struct HeapBlockFreeHead;

struct BSCriticalSection {
    char data[40];
};

class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
    virtual void Vfn01();  virtual void Vfn02();  virtual void Vfn03();
    virtual void Vfn04();  virtual void Vfn05();  virtual void Vfn06();  virtual void Vfn07();
    virtual void Vfn08();  virtual void Vfn09();  virtual void Vfn10();  virtual void Vfn11();
    virtual void Vfn12();  virtual void Vfn13();  virtual void Vfn14();  virtual void Vfn15();
    virtual void Vfn16();  virtual void Vfn17();
    virtual unsigned __int64 Vfn18(char* apBase, unsigned __int64 auiCurrentSize, unsigned __int64 auiAmount);
};

class AbstractHeap : public IMemoryHeap {
protected:
    void RemoveBlockFromFreeList(HeapBlock* apBlock);
    void CleanEnd();

    BSCriticalSection CriticalSectionO;
    const char* pName;
    unsigned __int64 MinFreeBlockSize;
    unsigned int iPageSize;
    unsigned int iPageSizeFlag;
    unsigned __int64 MemHeapSize;
    unsigned __int64 iInitialSize;
    unsigned __int64 iCurrentSize;
    unsigned __int64 iWastedMemory;
    unsigned __int64 iMemAllocated;
    unsigned __int64 iMemAllocatedHigh;
    unsigned __int64 iBlockMemAllocated;
    char* pMemHeap;
    int iNumBlocks;
    HeapBlock* pBlockHead;
    HeapBlock* pBlockTail;
    int iNumFreeBlocks;
    bool bAllowDecommits;
    bool bSupportsSwapping;
    HeapBlock* SmallFreeListsA[32];
    HeapBlockFreeHead* LargeFreeTreeA[32];
};

// src: PC_PDB_2019 0x141b1f110
void AbstractHeap::CleanEnd()
{
    char* pEnd = pMemHeap + iMemAllocated;
    HeapBlock* pBlock = pBlockTail;
    HeapBlock* pFirst = pBlockHead;
    while (pBlock) {
        if (!pBlock->IsFree() || (char*)(pBlock + 1) + pBlock->GetSize() != pEnd)
            break;
        RemoveBlockFromFreeList(pBlock);
        pEnd -= sizeof(HeapBlock) + ((pBlock->GetSize() + 15) & ~15ull);
        --iNumBlocks;
        if (pFirst == pBlock) {
            pBlock = 0;
            pBlockHead = 0;
            break;
        }
        pBlock = pBlock->pPrev;
    }
    pBlockTail = pBlock;
    iMemAllocated = pEnd - pMemHeap;

    if (iPageSize) {
        unsigned __int64 uiExcess = iCurrentSize - iMemAllocated;
        if (iCurrentSize - uiExcess < iInitialSize)
            uiExcess = iCurrentSize - iInitialSize;
        if (uiExcess >= iPageSize && bAllowDecommits)
            iCurrentSize -= Vfn18(pMemHeap, iCurrentSize, uiExcess);
    }
}
}   // namespace ns_AbstractHeap_CleanEnd

// @f4 0x141b1f270
namespace ns_AbstractHeap_AddBlockToFreeList {
class HeapBlock
{
public:
    unsigned __int64 uiMemSize;     // 0x00
    HeapBlock* pPrevious;           // 0x08
    union
    {
        HeapBlock* pPrevFree;
    } FreeOrUsed;                   // 0x10
    HeapBlock* pNextFree;           // 0x18

    unsigned __int64 GetSize() const { return uiMemSize & 0x1fffffffffffffffull; }
};

class HeapBlockFreeHead
{
public:
    static void TreeInsert(HeapBlockFreeHead*& arpRoot, HeapBlock* apBlock);
};

class AbstractHeap
{
public:
    void* vtable;                           // 0x00 (IMemoryHeap)
    char CriticalSectionO[0x28];            // 0x08
    const char* pName;                      // 0x30
    unsigned __int64 MinFreeBlockSize;      // 0x38
    unsigned int iPageSize;                 // 0x40
    unsigned int iPageSizeFlag;             // 0x44
    unsigned __int64 MemHeapSize;           // 0x48
    unsigned __int64 iInitialSize;          // 0x50
    unsigned __int64 iCurrentSize;          // 0x58
    unsigned __int64 iWastedMemory;         // 0x60
    unsigned __int64 iMemAllocated;         // 0x68
    unsigned __int64 iMemAllocatedHigh;     // 0x70
    unsigned __int64 iBlockMemAllocated;    // 0x78
    char* pMemHeap;                         // 0x80
    int iNumBlocks;                         // 0x88
    HeapBlock* pBlockHead;                  // 0x90
    HeapBlock* pBlockTail;                  // 0x98
    int iNumFreeBlocks;                     // 0xA0
    bool bAllowDecommits;                   // 0xA4
    bool bSupportsSwapping;                 // 0xA5
    HeapBlock* SmallFreeListsA[32];         // 0xA8
    HeapBlockFreeHead* LargeFreeTreeA[32];  // 0x1A8

protected:
    void AddBlockToFreeList(HeapBlock* apBlock);
};

// src: PC_PDB_2019 0x141b1f270
void AbstractHeap::AddBlockToFreeList(HeapBlock* apBlock)
{
    apBlock->uiMemSize |= 0x4000000000000000ull;
    unsigned __int64 size = apBlock->GetSize();
    apBlock->pNextFree = 0;
    apBlock->FreeOrUsed.pPrevFree = 0;
    unsigned __int64 units = (size + 0xf) >> 4;
    unsigned __int64 index = (units > 1 ? units : 1) - 1;
    if (index < 32)
    {
        HeapBlock* pHead = SmallFreeListsA[index];
        if (pHead)
        {
            apBlock->pNextFree = pHead;
            HeapBlock* pPrev = pHead->FreeOrUsed.pPrevFree;
            apBlock->FreeOrUsed.pPrevFree = pPrev;
            if (pPrev)
                pPrev->pNextFree = apBlock;
            pHead->FreeOrUsed.pPrevFree = apBlock;
        }
        SmallFreeListsA[index] = apBlock;
    }
    else
    {
        unsigned long bit = 0;
        _BitScanReverse64(&bit, (size + 0x3ff) >> 10);
        HeapBlockFreeHead::TreeInsert(LargeFreeTreeA[bit], apBlock);
    }
    ++iNumFreeBlocks;
}
}   // namespace ns_AbstractHeap_AddBlockToFreeList

// @f4 0x141b1f330
namespace ns_AbstractHeap_RemoveBlockFromFreeList {
extern "C" void HeapBlockFreeHead_TreeRemove(void* node);

struct Cls_141b1f330 {
    uint8_t unk00[0xa0];
    uint32_t count;
    uint8_t unk_a4[4];
    void* buckets[0x20];
};

struct Node_141b1f330 {
    uint64_t flags;
    uint8_t unk08[8];
    Node_141b1f330* prev;
    Node_141b1f330* next;
};

extern "C" void AbstractHeap_RemoveBlockFromFreeList(Cls_141b1f330* self, Node_141b1f330* node)
{
    uint64_t rax = node->flags;
    uint64_t rcx = 0x1fffffffffffffffULL;
    rax &= rcx;
    rcx = 1;
    if (((rax + 0xf) >> 4) > rcx) {
        rcx = (rax + 0xf) >> 4;
    }
    --rcx;
    if (rcx < 0x20) {
        if (self->buckets[rcx] == node) {
            self->buckets[rcx] = node->next;
        }
        Node_141b1f330* prev = node->prev;
        Node_141b1f330* next = node->next;
        if (prev != nullptr) {
            prev->next = next;
        }
        if (next != nullptr) {
            next->prev = prev;
        }
        node->prev = nullptr;
        node->next = nullptr;
    } else {
        HeapBlockFreeHead_TreeRemove(node);
    }
    node->flags &= 0xbfffffffffffffffULL;
    --self->count;
}
}   // namespace ns_AbstractHeap_RemoveBlockFromFreeList

// @f4 0x141b1f3e0
namespace ns_AbstractHeap_GetLargeFreeTreeForSize {
// src: reasoned; the index of the highest set bit of the size in KB (rounded up), a size class. Name unknown.
unsigned long AbstractHeap_GetLargeFreeTreeForSize(unsigned long long size)
{
    unsigned long index = 0;
    _BitScanReverse64(&index, (size + 0x3ff) >> 10);
    return index;
}
}   // namespace ns_AbstractHeap_GetLargeFreeTreeForSize

// @f4 0x141b1f400
namespace ns_AbstractHeap_AllocateAlignImpl {
// Allocates an aligned block from the heap.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (IMemoryStore, IMemoryHeap); slots 00-09 after CommonLibF4 MemoryManager.h
class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* block) const;
    virtual void GetMemoryStats(void* stats);
    virtual bool ContainsBlockImpl(const void* block) const;
    virtual void* AllocateAlignImpl(size_t size, uint32_t alignment);
    virtual void DeallocateAlignImpl(void*& block);
    virtual void* TryAllocateImpl(size_t size, uint32_t alignment);
    virtual const char* GetName() const;
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void Deallocate(void* memory, uint32_t);
};

// src: RTTI (AbstractHeap)
class AbstractHeap : public IMemoryHeap
{
public:
    void* AbstractHeap_AllocateAlignImpl(size_t size, uint32_t alignment);   // AbstractHeap's AllocateAlignImpl (slot 04)
    void* AbstractHeap_BaseAllocate(size_t size, size_t alignment, bool);   // the heap's own allocation
};

void* AbstractHeap::AbstractHeap_AllocateAlignImpl(size_t size, uint32_t alignment)
{
    return AbstractHeap_BaseAllocate(size, alignment, true);
}
}   // namespace ns_AbstractHeap_AllocateAlignImpl

// @f4 0x141b1f420
namespace ns_AbstractHeap_TryAllocateImpl {
void* AbstractHeap_BaseAllocate(void* heap, void* memory, unsigned long long size, bool flag);

// src: reasoned; AbstractHeap_BaseAllocate with the 32-bit size widened and the flag clear. Name unknown.
void* AbstractHeap_TryAllocateImpl(void* heap, void* memory, unsigned int size)
{
    return AbstractHeap_BaseAllocate(heap, memory, size, false);
}
}   // namespace ns_AbstractHeap_TryAllocateImpl

// @f4 0x141b1f430
namespace ns_AbstractHeap_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char AbstractHeap_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* IMemoryHeap_dtor(void*);

void* AbstractHeap_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = AbstractHeap_vftable;
    DeleteCriticalSection(&apArg1->m8);
    IMemoryHeap_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AbstractHeap_scalar_deleting_dtor
