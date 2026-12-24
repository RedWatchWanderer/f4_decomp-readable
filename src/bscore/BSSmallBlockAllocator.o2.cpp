// Functions of bscore/BSSmallBlockAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x141b1bec0
namespace ns_BSSmallBlockAllocator_ctor {
struct CriticalSection {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owner;
  void *semaphore;
  size_t spinCount;
};
extern "C" __declspec(dllimport) void
InitializeCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void *
VirtualAlloc(void *, size_t, unsigned long, unsigned long);
enum { MEM_RESERVE = 0x2000, MEM_COMMIT = 0x1000, PAGE_READWRITE = 4 };
struct SmallBlockPage {
  unsigned char storage[0x1fffe0];
  SmallBlockPage *previous, *next;
  void *freeBlocks;
  unsigned short freeCount, nextUnused;
  unsigned char sizeClass;
};
struct SizeClassPool {
  void *active;
  void *retired;
  void *freeList;
  unsigned freeCount, blockSize;
  CriticalSection lock;
  SizeClassPool()
      : active(0), retired(0), freeList(0), freeCount(0), blockSize(0) {
    InitializeCriticalSection(&lock);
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
  SizeClassPool pools[64];
  CriticalSection lock;
  unsigned capacity;
  SmallBlockPage *base, *nextPage, *committedEnd, *available, *current;
  unsigned freeCount;
  bool enabled;
};

static size_t pageBytes(unsigned size) {
  return size < sizeof(SmallBlockPage)
             ? sizeof(SmallBlockPage)
             : (static_cast<size_t>(size) + sizeof(SmallBlockPage) - 1) &
                   ~(sizeof(SmallBlockPage) - 1);
}
// src: RTTI identifies the allocator initialized here.
BSSmallBlockAllocator::BSSmallBlockAllocator(unsigned capacityBytes,
                                             unsigned initial) {

  InitializeCriticalSection(&lock);
  capacity = capacityBytes;
  base = 0;
  nextPage = 0;
  committedEnd = 0;
  available = 0;
  current = 0;
  freeCount = 0;
  enabled = true;
  size_t reserve = pageBytes(capacityBytes), commit = pageBytes(initial);
  base = static_cast<SmallBlockPage *>(
      VirtualAlloc(0, reserve, MEM_RESERVE, PAGE_READWRITE));
  if (base && VirtualAlloc(base, commit, MEM_COMMIT, PAGE_READWRITE)) {
    const unsigned short pageCapacity = 255;
    SmallBlockPage *page = base;
    page->previous = page->next = page;
    page->freeBlocks = 0;
    page->freeCount = pageCapacity;
    page->nextUnused = 0;
    page->sizeClass = 0;
    freeCount += page->freeCount;
    available = page;
    nextPage = committedEnd = reinterpret_cast<SmallBlockPage *>(
        reinterpret_cast<char *>(base) + commit);
    for (++page; page < committedEnd; ++page) {
      page->freeBlocks = 0;
      page->freeCount = pageCapacity;
      page->nextUnused = 0;
      page->sizeClass = 0;
      freeCount += page->freeCount;
      page->next = available;
      page->previous = available->previous;
      available->previous->next = page;
      available->previous = page;
    }
    current = available;
  }
  for (unsigned i = 0; i < 64; ++i)
    pools[i].blockSize = (i + 1) * 8;
}
}   // namespace ns_BSSmallBlockAllocator_ctor
