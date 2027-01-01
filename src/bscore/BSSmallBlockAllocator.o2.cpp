// Functions of bscore/BSSmallBlockAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stddef.h>
#include "shared/CriticalSection.h"

// @f4 0x141b1bec0  bscore/BSSmallBlockAllocator.cpp:442
extern "C" __declspec(dllimport) void
InitializeCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void *
VirtualAlloc(void *, size_t, unsigned long, unsigned long);
enum { MEM_RESERVE = 0x2000, MEM_COMMIT = 0x1000, PAGE_READWRITE = 4 };
struct MegaBlockPage {
  unsigned char storage[0x1fffe0];
  MegaBlockPage *previous, *next;
  void *freeBlocks;
  unsigned short freeCount, nextUnused;
  unsigned char sizeClass;
};
struct Pool {
  void *pPageList;
  void *pCurrAlloc;
  void *freeList;
  unsigned TotalBytes, ElementSize;
  CriticalSection Lock;
  Pool()
      : pPageList(0), pCurrAlloc(0), freeList(0), TotalBytes(0), ElementSize(0) {
    InitializeCriticalSection(&Lock);
  }
};
struct IMemoryStore;
extern void IMemoryStore_ctor(IMemoryStore *);
struct __declspec(novtable) IMemoryStore {
  IMemoryStore() { IMemoryStore_ctor(this); }
  virtual ~IMemoryStore() {}
  virtual size_t Size(const void *) const = 0;
  virtual void GetMemoryStats(struct MemoryStats *) = 0;
  virtual bool ContainsBlockImpl(const void *) const = 0;
  virtual void *AllocateAlignImpl(size_t, unsigned) = 0;
  virtual void DeallocateAlignImpl(void *&) = 0;
  virtual void *TryAllocateImpl(size_t, unsigned) = 0;
};
struct BSSmallBlockAllocator : IMemoryStore {
  BSSmallBlockAllocator(unsigned capacityBytes, unsigned initialBytes);
  virtual ~BSSmallBlockAllocator();
  virtual size_t Size(const void *) const;
  virtual void GetMemoryStats(MemoryStats *);
  virtual bool ContainsBlockImpl(const void *) const;
  virtual void *AllocateAlignImpl(size_t, unsigned);
  virtual void DeallocateAlignImpl(void *&);
  virtual void *TryAllocateImpl(size_t, unsigned);
  Pool PoolA[64];
  CriticalSection Lock;
  unsigned AddressSpaceSize;
  MegaBlockPage *pAllocBase, *pBlockPageCommitMin, *pBlockPageCommit, *pMegaBlockPageList, *pMegaBlockCurrAlloc;
  unsigned TotalFreeBlockPages;
  bool bAllowDecommits;
};

static size_t pageBytes(unsigned size) {
  return size < sizeof(MegaBlockPage)
             ? sizeof(MegaBlockPage)
             : (static_cast<size_t>(size) + sizeof(MegaBlockPage) - 1) &
                   ~(sizeof(MegaBlockPage) - 1);
}
// src: RTTI identifies the allocator initialized here.
BSSmallBlockAllocator::BSSmallBlockAllocator(unsigned auiReserve,
                                             unsigned auiPrecommit) {

  InitializeCriticalSection(&Lock);
  AddressSpaceSize = auiReserve;
  pAllocBase = 0;
  pBlockPageCommitMin = 0;
  pBlockPageCommit = 0;
  pMegaBlockPageList = 0;
  pMegaBlockCurrAlloc = 0;
  TotalFreeBlockPages = 0;
  bAllowDecommits = true;
  size_t reserve = pageBytes(auiReserve), realCommit = pageBytes(auiPrecommit);
  pAllocBase = static_cast<MegaBlockPage *>(
      VirtualAlloc(0, reserve, MEM_RESERVE, PAGE_READWRITE));
  if (pAllocBase && VirtualAlloc(pAllocBase, realCommit, MEM_COMMIT, PAGE_READWRITE)) {
    const unsigned short pageCapacity = 255;
    MegaBlockPage *ppage = pAllocBase;
    ppage->previous = ppage->next = ppage;
    ppage->freeBlocks = 0;
    ppage->freeCount = pageCapacity;
    ppage->nextUnused = 0;
    ppage->sizeClass = 0;
    TotalFreeBlockPages += ppage->freeCount;
    pMegaBlockPageList = ppage;
    pBlockPageCommitMin = pBlockPageCommit = reinterpret_cast<MegaBlockPage *>(
        reinterpret_cast<char *>(pAllocBase) + realCommit);
    for (++ppage; ppage < pBlockPageCommit; ++ppage) {
      ppage->freeBlocks = 0;
      ppage->freeCount = pageCapacity;
      ppage->nextUnused = 0;
      ppage->sizeClass = 0;
      TotalFreeBlockPages += ppage->freeCount;
      ppage->next = pMegaBlockPageList;
      ppage->previous = pMegaBlockPageList->previous;
      pMegaBlockPageList->previous->next = ppage;
      pMegaBlockPageList->previous = ppage;
    }
    pMegaBlockCurrAlloc = pMegaBlockPageList;
  }
  for (unsigned i = 0; i < 64; ++i)
    PoolA[i].ElementSize = (i + 1) * 8;
}
