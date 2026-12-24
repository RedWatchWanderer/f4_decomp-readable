// Functions of bsgraphics/win32/BSD3DResourceCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <stdint.h>
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x141d4e070
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator_2 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4e070
template <>
void TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator_2

// @f4 0x141d4e130
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator_3 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4e130
template <>
void TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator_3

// @f4 0x141d4e200
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_DeallocateBlock {
namespace {
struct StoreBlock {
  StoreBlock *left, *right;
  void *tree;
  size_t parentAndColor;
  char sizeIndex[0x30];
  unsigned offset, flagsAndSize;
  unsigned size() const { return flagsAndSize & 0x1fffffff; }
  unsigned allocated() const { return flagsAndSize & 0x80000000; }
  StoreBlock *parent() const {
    return reinterpret_cast<StoreBlock *>(parentAndColor & ~size_t(1));
  }
  template <bool next> static StoreBlock *adjacent(StoreBlock *node) {
    StoreBlock *result = 0;
    if (node) {
      StoreBlock *child = next ? node->right : node->left;
      if (child) {
        result = child;
        while (next ? result->left : result->right)
          result = next ? result->left : result->right;
      } else {
        StoreBlock *parent = node->parent();
        while (parent && !result) {
          if ((next ? parent->left : parent->right) == node)
            result = parent;
          else {
            node = parent;
            parent = parent->parent();
          }
        }
      }
    }
    return result;
  }
};
} // namespace
extern StoreBlock *BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator_2(StoreBlock *);
extern void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(void *, StoreBlock *);
extern void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(StoreBlock *);
extern void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator(void *, StoreBlock *);
extern StoreBlock *BSTIntrusiveRBTree_GetSuccessor_BSD3DResourceCreator(StoreBlock *);
extern void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(void *, StoreBlock *);
class BSD3DResourceCreator {
  class BufferAllocator {
    class D3DBufferHeap {
      StoreBlock *pSmallBlockA[16];
      unsigned SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
      void *pStoreBlockAllocator;
      StoreBlock *pFreeList, *pActiveList, *pLastBlock;
      void *pBuffer;
      unsigned TotalFree, TotalAllocated;
      StoreBlock *DeallocateBlock(StoreBlock *);
    };
  };
};
// src: PC_PDB_2019 0x141d4e200
StoreBlock *
BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::DeallocateBlock(
    StoreBlock *apStoreBlock) {
  unsigned size = apStoreBlock->size();
  TotalFree += size;
  TotalAllocated -= size;
  unsigned bucket = (size >> 8) - 1;
  if (bucket >= 16 ||
      SmallBlockFreeeCountA[bucket] > SmallBlockMaxFreeCountA[bucket]) {
    StoreBlock *previous = BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator_2(apStoreBlock);
    while (previous && !previous->allocated()) {
      BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(this, previous);
      previous->flagsAndSize += apStoreBlock->size();
      previous->flagsAndSize |= apStoreBlock->flagsAndSize & 0x20000000;
      if (apStoreBlock == pLastBlock)
        pLastBlock = BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator_2(apStoreBlock);
      BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(apStoreBlock);
      BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator(pStoreBlockAllocator, apStoreBlock);
      apStoreBlock = previous;
      previous = StoreBlock::adjacent<false>(apStoreBlock);
    }
    StoreBlock *next = StoreBlock::adjacent<true>(apStoreBlock);
    while (next && !next->allocated()) {
      BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(this, next);
      apStoreBlock->flagsAndSize += next->size();
      apStoreBlock->flagsAndSize |= next->flagsAndSize & 0x20000000;
      if (next == pLastBlock)
        pLastBlock = StoreBlock::adjacent<false>(next);
      BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(next);
      BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator(pStoreBlockAllocator, next);
      next = BSTIntrusiveRBTree_GetSuccessor_BSD3DResourceCreator(apStoreBlock);
    }
  }
  apStoreBlock->flagsAndSize &= 0x7fffffff;
  BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, apStoreBlock);
  return apStoreBlock;
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_DeallocateBlock

// @f4 0x141d4e470
namespace ns_BSD3DResourceCreator_BufferAllocator_DeallocateFor {
struct ID3D11Buffer;
namespace BSGraphics {
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        unsigned char resourceFields[0x40];
        unsigned int DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
}
struct StoreBlock {
    StoreBlock* left;
    StoreBlock* right;
    unsigned char bookkeeping[0x40];
    unsigned int offset;
};
namespace BSD3DResourceCreator {
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            unsigned char storage[0x110];
            StoreBlock* root;
            void* treeState;
            ID3D11Buffer* buffer;
            unsigned char tail[8];
            bool TryFree(BSGraphics::Buffer* __restrict apBuffer);
            StoreBlock* DeallocateBlock(StoreBlock* block);
            bool TryFreeInHeap(BSGraphics::Buffer* apBuffer) {
                const bool owns = apBuffer->pBuffer == buffer;
                if (owns) {
                    StoreBlock* node = root;
                    const unsigned int offset = apBuffer->DataOffset;
                    StoreBlock* best = 0;
                    unsigned int bestOffset = ~0u;
                    while (node && bestOffset != offset) {
                        unsigned int key = node->offset;
                        if (offset <= key && key < bestOffset) {
                            best = node;
                            bestOffset = key;
                        }
                        if (offset < key) node = node->left;
                        else if (offset > key) node = node->right;
                    }
                    if (best) DeallocateBlock(best);
                }
                return owns;
            }
        };
        D3DBufferHeap HeapA[8];
        unsigned char StoreBlockAllocator[64];
        unsigned int CurrAllocHeap, HeapsInUse;
        void DeallocateFor(BSGraphics::Buffer* __restrict apBuffer);
    };
}
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator) == 2504, "buffer allocator layout");
static_assert(sizeof(BSGraphics::Buffer) == 80, "buffer layout");
// src: PC_PDB_2019 0x141d4e470
void BSD3DResourceCreator::BufferAllocator::DeallocateFor(BSGraphics::Buffer* __restrict apBuffer)
{
    unsigned int i = 0;
    bool found = HeapA[i].TryFree(apBuffer);
    while (!found && ++i < 8) {
        found = HeapA[i].TryFreeInHeap(apBuffer);
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_DeallocateFor

// @f4 0x141d4e520
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_DeleteActiveStoreBlock {
extern "C" void* BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator_2(void* self);
extern "C" void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(void* self);
extern "C" void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator(void* self, void* ptr);

struct Cls {
    uint8_t unk00[0x100];
    void* ptr100;
    uint8_t unk108[0x10];
    void* ptr118;
};

extern "C" void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_DeleteActiveStoreBlock(Cls* self, void* ptr)
{
    if (ptr == self->ptr118) {
        self->ptr118 = BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator_2(ptr);
    }
    BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(ptr);
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator(self->ptr100, ptr);
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_DeleteActiveStoreBlock

// @f4 0x141d4e5d0
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_FindBestBlock {
// src: PC_PDB_2019 0x141d4e5d0

struct Node {
    char f00[0x20];
    Node* left;   // 0x20
    Node* right;  // 0x28
    char f30[0x08];
    unsigned long long parent; // 0x38
    char f40[0x08];
    Node* next;   // 0x48
    unsigned int addr;     // 0x50
    unsigned int capFlags; // 0x54
};

struct Heap {
    Node* buckets[16]; // 0x00..0x80
    char f80[0x88];
    Node* root;        // 0x108
};

static __forceinline Node* findTreeCand(Node* tree, unsigned int sizeAndBucket) {
    Node* cand = 0;
    unsigned int bestCap = 0xffffffffu;
    while (tree != 0 && bestCap != sizeAndBucket) {
        unsigned int cap = tree->capFlags & 0x1fffffff;
        if (sizeAndBucket <= cap && cap < bestCap) {
            cand = tree;
            bestCap = cap;
        }
        if (sizeAndBucket < cap) {
            tree = tree->left;
        } else if (sizeAndBucket > cap) {
            tree = tree->right;
        }
    }
    return cand;
}

Node* fn_141d4e5d0(Heap* self, unsigned int alignMask, unsigned int alignAdd, unsigned int sizeAndBucket) {
    unsigned int bucketIdx = (sizeAndBucket >> 8) - 1;
    Node* best = 0;
    if (bucketIdx < 16) {
        Node** bucket = &self->buckets[bucketIdx];
        do {
            if (best != 0) {
                break;
            }
            Node* head = *bucket;
            if (head != 0) {
                Node* cur = head;
                do {
                    unsigned int addr = cur->addr;
                    unsigned int off = ((addr + alignAdd) & alignMask) - addr;
                    if ((off & 0xff) == 0) {
                        unsigned int cap = cur->capFlags & 0x1fffffff;
                        if (cap >= off + sizeAndBucket) {
                            best = cur;
                        }
                    }
                    cur = cur->next;
                } while (best == 0 && cur != head);
            }
            ++bucketIdx;
            ++bucket;
        } while (bucketIdx < 16);
        if (best != 0) {
            return best;
        }
    }

    Node* cand = findTreeCand(self->root, sizeAndBucket);

    while (cand != 0 && best == 0) {
        Node* cur = cand;
        unsigned int bestScore = 0xffffffffu;
        do {
            unsigned int addr = cur->addr;
            unsigned int off = ((addr + alignAdd) & alignMask) - addr;
            if ((off & 0xff) == 0) {
                unsigned int cap = cur->capFlags & 0x1fffffff;
                if (cap >= off + sizeAndBucket) {
                    unsigned int score;
                    if (cand->capFlags & 0x20000000) {
                        score = 0xfffffffeu;
                    } else {
                        score = off + (cand == cur ? 1 : 0);
                    }
                    if (score < bestScore) {
                        best = cur;
                        bestScore = score;
                    }
                }
            }
            cur = cur->next;
        } while (cur != cand);

        Node* succ = 0;
        if (cand != 0) {
            Node* right = cand->right;
            if (right != 0) {
                succ = right;
                while (succ->left != 0) {
                    succ = succ->left;
                }
            } else {
                Node* p = (Node*)(cand->parent & ~1ULL);
                while (p != 0 && succ == 0) {
                    if (p->left == cand) {
                        succ = p;
                    } else {
                        cand = p;
                        p = (Node*)(p->parent & ~1ULL);
                    }
                }
            }
        }
        cand = succ;
    }
    return best;
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_FindBestBlock

// @f4 0x141d4e830
namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Get {
namespace BSGraphics {
// A constant buffer that does not change.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ImmutableConstantBuffer {
    ImmutableConstantBuffer() : buffer(0), data(0), size(0), slot(0) {}

    void* buffer;
    void* data;
    uint64_t size;
    uint64_t slot;
};

// The pool new cache entries come from.  src: modding community (Buffout 4 PDB)
struct ResourcePool {
    // TLockingUserPool<32,...>::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer();
};

// A cache of graphics resources.  src: modding community (Buffout 4 PDB)
template <class T>
class ResourceCache {
public:
    T* Get();

    uint8_t pad00[0x40];
    ResourcePool* pool;  // src: reasoned
};

// A new, empty entry.  src: modding community (Buffout 4 PDB, name); body src: reasoned
template <>
ImmutableConstantBuffer* ResourceCache<ImmutableConstantBuffer>::Get()
{
    void* memory = pool->BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer();
    return memory ? new (memory) ImmutableConstantBuffer : 0;
}
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Get

// @f4 0x141d4e870
namespace ns_BSGraphics_ResourceCache_BSGraphics_Buffer_Get {
extern void *BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator(void *p);

void *BSGraphics_ResourceCache_BSGraphics_Buffer_Get(char *self) {
    char *p = (char *)BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator(*(void **)(self + 0x40));
    uint64_t zero = 0;
    char *r = (char *)zero;
    if (p) {
        r = p;
        *(uint64_t *)(p + 0x00) = zero;
        *(uint64_t *)(p + 0x08) = zero;
        *(uint64_t *)(p + 0x10) = zero;
        *(uint64_t *)(p + 0x18) = zero;
        *(uint64_t *)(p + 0x20) = zero;
        *(uint64_t *)(p + 0x28) = zero;
        *(int32_t *)(p + 0x30) = -1;
        *(uint64_t *)(p + 0x34) = zero;
        *(uint64_t *)(p + 0x3c) = zero;
        *(uint64_t *)(p + 0x44) = zero;
        *(uint16_t *)(p + 0x4c) = (uint16_t)zero;
        *(uint8_t *)(p + 0x4e) = (uint8_t)zero;
    }
    return r;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Buffer_Get

// @f4 0x141d4e8d0
namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Get {
// src: PC_PDB_2019 0x141d4e8d0

class BSNonReentrantSpinLock;
class ID3D11Buffer;
class ID3D11ShaderResourceView;
class ID3D11UnorderedAccessView;
class ID3D11Query;
class BSEventFlag;

template <class Item>
class BSTAtomicValue
{
public:
    volatile Item Value;
};

namespace BSSmallBlockAllocatorUtil
{
template <unsigned int Size, class Allocator, class Lock>
class TLockingUserPool
{
public:
    void* Allocate();
};
}

namespace BSGraphics
{
struct ResourceCacheAllocator
{
};

class StructuredBuffer
{
public:
    ID3D11Buffer* pBuffer;                        // +0x00
    ID3D11ShaderResourceView* pShaderResource;    // +0x08
    ID3D11UnorderedAccessView* pUnorderedAccess;  // +0x10
    ID3D11Buffer* pReadBackBuffer;                // +0x18
    ID3D11Query* pQuery;                          // +0x20
    BSEventFlag* pRequestEventToWait;             // +0x28
    struct HeaderType
    {
        unsigned int uiElements;     // +0x30
        unsigned int uiPendingCount; // +0x34
    };

    HeaderType Header;          // +0x30
    unsigned int uiRefCount;    // +0x38
    unsigned int uiUnknown;     // +0x3c
};

template <class Item>
class ResourceCache
{
public:
    Item* Get() const;

    char cAllocInstanceBuffer[64];   // +0x00
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pAlloc;   // +0x40
};

template <class Item>
Item* ResourceCache<Item>::Get() const
{
    Item* pNew = (Item*)pAlloc->Allocate();
    if (pNew)
    {
        pNew->pBuffer = 0;
    pNew->pShaderResource = 0;
    pNew->pUnorderedAccess = 0;
    pNew->pReadBackBuffer = 0;
    pNew->pQuery = 0;
    pNew->pRequestEventToWait = 0;
    pNew->Header.uiElements = 0;
    pNew->Header.uiPendingCount = 0;
        pNew->uiRefCount = 0;
        return pNew;
    }
    return 0;
}
}

// The renderer reaches this cache; keeping the call emits the body.
BSGraphics::StructuredBuffer* GetCachedStructuredBuffer(const BSGraphics::ResourceCache<BSGraphics::StructuredBuffer>& rCache)
{
    return rCache.Get();
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Get

// @f4 0x141d4e930
namespace ns_BSTIntrusiveRBTree_GetSuccessor_BSD3DResourceCreator {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt18(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[1]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[0]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[0]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[3] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[0] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[3] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_GetSuccessor_BSD3DResourceCreator

// @f4 0x141d4e9a0
namespace ns_BSTIntrusiveRBTree_GetSuccessor_BSD3DResourceCreator_2 {
void BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator();

void BSTIntrusiveRBTree_GetSuccessor_BSD3DResourceCreator_2(void)
{
    BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator();
    return;
}
}   // namespace ns_BSTIntrusiveRBTree_GetSuccessor_BSD3DResourceCreator_2

// @f4 0x141d4e9b0
namespace ns_BSGraphics_ResourceCache_BSGraphics_DeferredTextureCopyInfo_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class DeferredTextureCopyInfo {
    char resourceStorage[40];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d4e9b0
template <>
void BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DeferredTextureCopyInfo_Init

// @f4 0x141d4ea30
namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class ImmutableConstantBuffer {
    char resourceStorage[32];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d4ea30
template <>
void BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Init

// @f4 0x141d4eab0
namespace ns_BSGraphics_ResourceCache_BSGraphics_Buffer_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class Buffer {
    char resourceStorage[80];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d4eab0
template <>
void BSGraphics::ResourceCache<BSGraphics::Buffer>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Buffer_Init

// @f4 0x141d4eb30
namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Init {
class BSSmallBlockAllocator;

class MemoryManager {
public:
	static MemoryManager& GetSingleton();
	BSSmallBlockAllocator* GetSmallBlockAllocator() const { return pSmallBlockAllocator; }
protected:
	static void UpdateInitState(char* buffer, uint32_t* fence);

	char pad000[0x430];
	BSSmallBlockAllocator* pSmallBlockAllocator;   // 0x430
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton() {
	if (MemoryManager_Instance_uiinitFence != 2)
		UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSNonReentrantSpinLock {
public:
	BSNonReentrantSpinLock() : uiLock(0) {}
	uint32_t uiLock;
};

namespace BSSmallBlockAllocatorUtil {

class UserPoolBase {
public:
	virtual ~UserPoolBase();
protected:
	UserPoolBase(BSSmallBlockAllocator* apAllocator, uint64_t auiBlockSize, uint32_t auiSize);

	char pad008[0x30];
};

template <uint32_t BLOCK_SIZE, class TAG, class LOCK>
class TLockingUserPool : public UserPoolBase {
public:
	__forceinline TLockingUserPool(uint32_t auiSize)
		: UserPoolBase(MemoryManager::GetSingleton().GetSmallBlockAllocator(), BLOCK_SIZE, auiSize)
	{
	}
	virtual ~TLockingUserPool();

	LOCK kLock;   // 0x38
};

}

namespace BSGraphics {

struct ResourceCacheAllocator;
class StructuredBuffer;

template <class T>
class ResourceCache {
public:
	void Init(uint32_t auiSize);

	typedef BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock> Allocator;

	char cAllocInstanceBuffer[64];
	Allocator* pAlloc;
};

// src: PC_PDB_2019 0x141d4eb30
template <class T>
void ResourceCache<T>::Init(uint32_t auiSize)
{
	if (!pAlloc)
		pAlloc = new (cAllocInstanceBuffer) Allocator(auiSize);
}

template void ResourceCache<StructuredBuffer>::Init(uint32_t auiSize);

}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Init

// @f4 0x141d4ebb0
namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Init {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* cbuffer_1072;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*);

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

class __declspec(novtable) BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
{
public:
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(void* manager, uint32_t size, uint32_t count);
    virtual void Dummy() = 0;
    char pad[0x30];
    uint32_t extra;
};

namespace BSSmallBlockAllocatorUtil
{
    template <int N, class A, class L>
    class TLockingUserPool : public BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
    {
    public:
        TLockingUserPool(void* manager, uint32_t count)
            : BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(manager, N, count) { extra = 0; }
        virtual void Dummy();
    };
    template <int N, class A, class L>
    void TLockingUserPool<N, A, L>::Dummy() {}
}

template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;
typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool40;

inline void* GetManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return cbuffer_1072;
}

namespace BSGraphics {
class Texture;
template <class T> class ResourceCache
{
public:
    void Init(unsigned int auiSize);
    char cAllocInstanceBuffer[64];
    Pool40* pAlloc;
};

// src: PC_PDB_2019 0x141d4ebb0
template <class T>
void ResourceCache<T>::Init(unsigned int auiSize)
{
    if (!pAlloc)
    {
        new (cAllocInstanceBuffer) Pool40(GetManager(), auiSize);
        pAlloc = (Pool40*)cAllocInstanceBuffer;
    }
}
template void ResourceCache<Texture>::Init(unsigned int);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Init

// @f4 0x141d4ec30
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_Init {
// src: PDB 1.10.155 (BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_Init)
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::Init

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

class BSNonReentrantSpinLock {};

namespace BSSmallBlockAllocatorUtil {
template <unsigned int N, class Allocator, class Lock>
struct TLockingUserPool {
    void* Allocate();
};
}

struct StoreBlock {
    uint8_t reserved[0x50];
    uint32_t freeSize;
    uint32_t totalSize;
};

typedef BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> BlockPool;

void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(void* tree, StoreBlock* block, uint32_t* result);
void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(void* heap, StoreBlock* block);

namespace BSD3DResourceCreator {
namespace BufferAllocator {

struct D3DBufferHeap {
    uint8_t reserved[0x100];
    BlockPool* pool;
    uint64_t reserved1;
    void* tree;
    StoreBlock* current;

    void Init(BlockPool* pool);
};

void D3DBufferHeap::Init(BlockPool* pool) {
    this->pool = pool;
    StoreBlock* block = static_cast<StoreBlock*>(pool->Allocate());
    current = block;
    block->totalSize = 0x8000000;
    current->freeSize = 0;
    StoreBlock* previous = current;
    {
        uint32_t result;
        BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(&tree, previous, &result);
        if (previous->freeSize > current->freeSize)
            current = previous;
    }
    BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, current);
}

}  // namespace BufferAllocator
}  // namespace BSD3DResourceCreator
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_Init

// @f4 0x141d4ecc0
namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert {
extern "C" bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSD3DResourceCreator(__int64 a0, __int64 a1, __int64 a2, __int64 a3);
extern "C" bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSD3DResourceCreator_3(__int64 a0, __int64 a1, __int64 a2, __int64 a3);

void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(__int64 arpTreeRoot, __int64 apInsertNode, __int64 arpCurrent)
{
    __int64 pcurrent;
    __int64 pparent;
    unsigned int uKey;
    unsigned int uCurKey;
    unsigned char bFound;
    unsigned char cRed;
    __int64 pcurrentLocal;
    __int64 pInsertLocal;

    pcurrent = *(__int64*)arpTreeRoot;
    if (pcurrent == 0)
    {
        *(__int64*)apInsertNode = 0;
        *(__int64*)(apInsertNode + 8) = 0;
        *(__int64*)(apInsertNode + 0x18) = 1;
        *(__int64*)(apInsertNode + 0x10) = arpTreeRoot;
        *(__int64*)arpTreeRoot = apInsertNode;
        *(__int64*)arpCurrent = apInsertNode;
        return;
    }

    uKey = *(unsigned int*)(apInsertNode + 0x50);
    bFound = 0;

    while (1)
    {
        uCurKey = *(unsigned int*)(pcurrent + 0x50);
        pparent = pcurrent;
        pcurrentLocal = pcurrent;

        if (uKey < uCurKey)
        {
            pcurrent = *(__int64*)pcurrent;
        }
        else if (uKey > uCurKey)
        {
            pcurrent = *(__int64*)(pcurrent + 8);
        }
        else
        {
            *(__int64*)arpCurrent = pcurrent;
            bFound = 1;
        }

        if (pcurrent == 0)
            break;

        if (bFound)
            return;
    }

    if (!bFound)
    {
        pInsertLocal = apInsertNode;
        *(__int64*)apInsertNode = 0;
        *(__int64*)(apInsertNode + 8) = 0;
        *(__int64*)(apInsertNode + 0x18) = pparent & ~1;
        (&(*(unsigned long long**)((char*)apInsertNode + 0x10)))[0] = (unsigned __int64 *)(arpTreeRoot);

        if (uKey < *(unsigned int*)(pparent + 0x50))
            *(__int64*)pparent = apInsertNode;
        else
            *(__int64*)(pparent + 8) = apInsertNode;

        cRed = (unsigned char)(~*(__int64*)(pparent + 0x18));
        if (cRed & 1)
        {
            while (1)
            {
                __int64 pGrand = *(__int64*)(pparent + 0x18) & ~1;

                if (pparent == *(__int64*)pGrand)
                {
                    if (BSTIntrusiveRBTree_ResolveInsertUpwards_BSD3DResourceCreator(arpTreeRoot, (__int64)&pInsertLocal, (__int64)&pcurrentLocal, pGrand))
                        break;
                }
                else
                {
                    if (BSTIntrusiveRBTree_ResolveInsertUpwards_BSD3DResourceCreator_3(arpTreeRoot, (__int64)&pInsertLocal, (__int64)&pcurrentLocal, pGrand))
                        break;
                }

                pparent = pcurrentLocal;
            }
        }

        *(__int64*)arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert

// @f4 0x141d4ede0
namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Insert {
// The PDB name is a static member of a red-black tree template over anonymous-namespace types, which this
// file cannot spell; the function keeps its address placeholder.

struct StoreBlock {
    uint64_t uiStart;
    uint64_t uiSize;
    uint64_t pPrevBlock;
    uint64_t pNextBlock;
    StoreBlock* pLeft;
    StoreBlock* pRight;
    StoreBlock** ppTreeRoot;
    uint64_t uiParentAndColor;
    uint64_t uiUser40;
    uint64_t uiUser48;
    uint32_t uiUser50;
    uint32_t uiKeyAndFlags;
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSD3DResourceCreator_2(StoreBlock** arpTreeRoot, StoreBlock** apNode, StoreBlock** apParent, StoreBlock* apGrandParent);
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSD3DResourceCreator_4(StoreBlock** arpTreeRoot, StoreBlock** apNode, StoreBlock** apParent, StoreBlock* apGrandParent);

static inline bool IsRed(const StoreBlock* apNode)
{
    return ((uint8_t)~(uint8_t)apNode->uiParentAndColor & 1) != 0;
}

void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Insert(StoreBlock** arpTreeRoot, StoreBlock* apInsertNode, StoreBlock** arpCurrent)
{
    StoreBlock* pcurrent = *arpTreeRoot;
    if (!pcurrent) {
        apInsertNode->pLeft = nullptr;
        apInsertNode->pRight = nullptr;
        apInsertNode->uiParentAndColor = 1;
        apInsertNode->ppTreeRoot = arpTreeRoot;
        *arpTreeRoot = apInsertNode;
        *arpCurrent = apInsertNode;
        return;
    }
    uint32_t uiKey = apInsertNode->uiKeyAndFlags & 0x1fffffff;
    StoreBlock* pparent;
    StoreBlock* plast;
    bool bFound = false;
    do {
        uint32_t uiCurrentKey = pcurrent->uiKeyAndFlags;
        plast = pcurrent;
        pparent = pcurrent;
        uiCurrentKey &= 0x1fffffff;
        if (uiKey < uiCurrentKey) {
            pcurrent = pcurrent->pLeft;
        } else if (uiKey > uiCurrentKey) {
            pcurrent = pcurrent->pRight;
        } else {
            *arpCurrent = pcurrent;
            bFound = true;
        }
    } while (pcurrent && !bFound);
    if (bFound) {
        return;
    }
    StoreBlock* pnode = apInsertNode;
    apInsertNode->pLeft = nullptr;
    apInsertNode->pRight = nullptr;
    apInsertNode->uiParentAndColor = (uint64_t)plast & ~1ull;
    (&apInsertNode->ppTreeRoot)[0] = arpTreeRoot;
    if (uiKey < (plast->uiKeyAndFlags & 0x1fffffff)) {
        plast->pLeft = apInsertNode;
    } else {
        plast->pRight = apInsertNode;
    }
    if (IsRed(plast)) {
        for (;;) {
            StoreBlock* pgrandparent = (StoreBlock*)(plast->uiParentAndColor & ~1ull);
            bool bDone;
            if (plast == pgrandparent->pLeft) {
                bDone = BSTIntrusiveRBTree_ResolveInsertUpwards_BSD3DResourceCreator_2(arpTreeRoot, &pnode, &pparent, pgrandparent);
            } else {
                bDone = BSTIntrusiveRBTree_ResolveInsertUpwards_BSD3DResourceCreator_4(arpTreeRoot, &pnode, &pparent, pgrandparent);
            }
            if (bDone) {
                break;
            }
            plast = pparent;
        }
    }
    *arpCurrent = apInsertNode;
}
}   // namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Insert

// @f4 0x141d4ef20
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertActiveStoreBlock {
extern "C" void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(void* self, void* param, void* out);

struct Obj {
    uint8_t unk00[0x110];
    void* unk110;
    void* unk118;
};

extern "C" void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertActiveStoreBlock(Obj* self, Obj* other)
{
    uint64_t local;
    BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(reinterpret_cast<uint8_t*>(self) + 0x110, other, &local);
    void* current = self->unk118;
    uint32_t currentVal = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(current) + 0x50);
    uint32_t otherVal = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(other) + 0x50);
    if (otherVal > currentVal) {
        self->unk118 = other;
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertActiveStoreBlock

// @f4 0x141d4ef70
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock {
// A scatter-table entry: the tree links at 0x20, the bucket-list links at 0x40
// and the key in bits 8..28 of the word at 0x54.  src: reasoned name
struct ScatterNode {
    char pad00[0x20];
    ScatterNode* left;      // +0x20
    ScatterNode* right;     // +0x28
    ScatterNode* parent;    // +0x30
    uint64_t color;         // +0x38
    ScatterNode* prev;      // +0x40
    ScatterNode* next;      // +0x48
    char pad50[4];
    uint32_t keyAndFlags;   // +0x54
};

// The overflow tree.  src: reasoned name
struct ScatterTree {
    ScatterNode* root;      // +0x00
};

// The table: sixteen direct buckets at 0x00, their counts at 0x80, and the
// overflow tree at 0x108.  src: reasoned name
struct ScatterTable {
    ScatterNode* buckets[16];  // +0x000
    uint32_t counts[16];       // +0x080
    char padC0[0x48];
    ScatterTree tree;          // +0x108
};

// Inserts the entry into the overflow tree and reports the entry it found.
// src: reasoned name
extern "C" void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Insert(ScatterTree* tree, ScatterNode* node, ScatterNode** found);

// Adds an entry to its bucket, or to the overflow tree when its key has no
// direct bucket.  src: reasoned name
void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(ScatterTable* self, ScatterNode* node)
{
    uint32_t index = ((node->keyAndFlags >> 8) & 0x1FFFFF) - 1;

    if (index < 16)
    {
        if (self->buckets[index] == 0)
        {
            node->next = node;
            node->prev = node;
            self->buckets[index] = node;
        }
        else
        {
            node->next = self->buckets[index];
            node->prev = self->buckets[index]->prev;
            self->buckets[index]->prev->next = node;
            self->buckets[index]->prev = node;
            self->buckets[index] = node;
        }
        self->counts[index]++;
    }
    else
    {
        ScatterNode* found = 0;
        BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Insert(&self->tree, node, &found);

        ScatterNode* link = found;
        if (link == node)
        {
            node->keyAndFlags |= 0x40000000;
            node->next = node;
            node->prev = node;
        }
        else
        {
            node->next = link;
            node->prev = link->prev;
            link->prev->next = node;
            link->prev = node;
        }
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock

// @f4 0x141d4f0c0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator {
struct LockFreeQueue {
    void* items[0x2000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator();
};

// src: reasoned name
void* LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x1fff];
            items[head & 0x1fff] = nullptr;
            _mm_mfence();
            long tail = readTail;
            if (!items[readTail & 0x1fff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x1fff]);
            }
            return item;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator

// @f4 0x141d4f180
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator_2 {
// Lock-free ring of 64 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[64];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x3f];
    ring->slots[reserved & 0x3f] = 0;
    _mm_mfence();
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x3f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator_2

// @f4 0x141d4f240
namespace ns_BSTLocklessQueue_PtrSingleProdCons_Next_BSD3DResourceCreator {
// A single-reader ring of 0x8000 pointers.
struct Ring
{
    void* BSTLocklessQueue_PtrSingleProdCons_Next_BSD3DResourceCreator(); // pop

    void*             items[0x8000]; // 0x00000
    volatile uint32_t read;          // 0x40000
    uint8_t           unk40004[0x7c];
    volatile uint32_t write;         // 0x40080
};

void* Ring::BSTLocklessQueue_PtrSingleProdCons_Next_BSD3DResourceCreator()
{
    uint32_t w = write;
    if (read == w)
    {
        return NULL;
    }
    void* item = items[read];
    read = (read + 1) & 0x7fff;
    _mm_mfence();
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrSingleProdCons_Next_BSD3DResourceCreator

// @f4 0x141d4f280
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSD3DResourceCreator_Request {
struct Object;

struct Object
{
    uint8_t pad0[0x38000];
    unsigned char m38000; // +0x38000
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_BSD3DResourceCreator_Request(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(&apArg1->m38000);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSD3DResourceCreator_Request

// @f4 0x141d4f290
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSD3DResourceCreator_ResourceToEscalatePriority {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_ResourceToEscalatePriority(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_BSD3DResourceCreator_ResourceToEscalatePriority(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_ResourceToEscalatePriority(&apArg1->m200);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSD3DResourceCreator_ResourceToEscalatePriority

// @f4 0x141d4f2a0
namespace ns_AddrAccess_QKey {
struct Object
{
    uint8_t unk00[0x50];
    uint32_t value; // 0x50
};

// Returns the 32-bit field at offset 0x50.
uint32_t AddrAccess_QKey(const Object* object)
{
    return object->value;
}
}   // namespace ns_AddrAccess_QKey

// @f4 0x141d4f2b0
namespace ns_FreeAccess_QKey {
struct Object {
    char pad00[0x54];
    uint32_t packed;  // 54 (low 29 bits: value, top 3 bits: flags)

    uint32_t FreeAccess_QKey() const;
};

// The low 29 bits of the packed word at +0x54.
uint32_t Object::FreeAccess_QKey() const
{
    return packed & 0x1fffffff;
}
}   // namespace ns_FreeAccess_QKey

// @f4 0x141d4f2c0
namespace ns_TAccess_AddrAccessNode_QLeftChild {
__int64 TAccess_AddrAccessNode_QLeftChild(const __int64* value)
{
    return *value;
}
}   // namespace ns_TAccess_AddrAccessNode_QLeftChild

// @f4 0x141d4f2d0
namespace ns_TAccess_FreeAccessNode_QLeftChild {
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* TAccess_FreeAccessNode_QLeftChild(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}
}   // namespace ns_TAccess_FreeAccessNode_QLeftChild

// @f4 0x141d4f2e0
namespace ns_RBTNode_QLeftChild {
__int64 RBTNode_QLeftChild(const __int64* value)
{
    return *value;
}
}   // namespace ns_RBTNode_QLeftChild

// @f4 0x141d4f2f0
namespace ns_AddrAccess_QMaxKeyValue {
int AddrAccess_QMaxKeyValue()
{
    return -1;
}
}   // namespace ns_AddrAccess_QMaxKeyValue

// @f4 0x141d4f300
namespace ns_FreeAccess_QMaxKeyValue {
// Always returns -1.
int32_t FreeAccess_QMaxKeyValue()
{
    return -1;
}
}   // namespace ns_FreeAccess_QMaxKeyValue

// @f4 0x141d4f310
namespace ns_AddrAccessNode_QNode_BSD3DResourceCreator {
void* AddrAccessNode_QNode_BSD3DResourceCreator(void* value)
{
    return value;
}
}   // namespace ns_AddrAccessNode_QNode_BSD3DResourceCreator

// @f4 0x141d4f320
namespace ns_AddrAccessNode_QNode_BSD3DResourceCreator_2 {
void* AddrAccessNode_QNode_BSD3DResourceCreator_2(void* value)
{
    return value;
}
}   // namespace ns_AddrAccessNode_QNode_BSD3DResourceCreator_2

// @f4 0x141d4f330
namespace ns_FreeAccessNode_QNode_BSD3DResourceCreator {
// lea rax, [rcx + 0x20]. // src: reasoned name

void* FreeAccessNode_QNode_BSD3DResourceCreator(void* self)
{
    return (char*)self + 0x20;
}
}   // namespace ns_FreeAccessNode_QNode_BSD3DResourceCreator

// @f4 0x141d4f340
namespace ns_FreeAccessNode_QNode_BSD3DResourceCreator_2 {
// lea rax, [rcx + 0x20]. // src: reasoned name

void* FreeAccessNode_QNode_BSD3DResourceCreator_2(void* self)
{
    return (char*)self + 0x20;
}
}   // namespace ns_FreeAccessNode_QNode_BSD3DResourceCreator_2

// @f4 0x141d4f350
namespace ns_BSTIntrusiveRBTree_LeftRight_QOtherSide_BSD3DResourceCreator {
// Answers the block's secondary link.
void* BSTIntrusiveRBTree_LeftRight_QOtherSide_BSD3DResourceCreator(void** block)
{
    return block[1];
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_QOtherSide_BSD3DResourceCreator

// @f4 0x141d4f360
namespace ns_BSTIntrusiveRBTree_LeftRight_QOtherSide_BSD3DResourceCreator_2 {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* BSTIntrusiveRBTree_LeftRight_QOtherSide_BSD3DResourceCreator_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_QOtherSide_BSD3DResourceCreator_2

// @f4 0x141d4f370
namespace ns_BSTIntrusiveRBTree_RightLeft_QOtherSide_BSD3DResourceCreator {
__int64 BSTIntrusiveRBTree_RightLeft_QOtherSide_BSD3DResourceCreator(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_QOtherSide_BSD3DResourceCreator

// @f4 0x141d4f380
namespace ns_BSTIntrusiveRBTree_RightLeft_QOtherSide_BSD3DResourceCreator_2 {
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* BSTIntrusiveRBTree_RightLeft_QOtherSide_BSD3DResourceCreator_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_QOtherSide_BSD3DResourceCreator_2

// @f4 0x141d4f390
namespace ns_TAccess_AddrAccessNode_QParent {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt18ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[3]) & 0xfffffffffffffffe;
}
}   // namespace ns_TAccess_AddrAccessNode_QParent

// @f4 0x141d4f3a0
namespace ns_TAccess_FreeAccessNode_QParent {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt38ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[7]) & 0xfffffffffffffffe;
}
}   // namespace ns_TAccess_FreeAccessNode_QParent

// @f4 0x141d4f3b0
namespace ns_RBTNode_QParent {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt18ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[3]) & 0xfffffffffffffffe;
}
}   // namespace ns_RBTNode_QParent

// @f4 0x141d4f3c0
namespace ns_TAccess_AddrAccessNode_QRightChild {
// Answers the block's secondary link.
void* TAccess_AddrAccessNode_QRightChild(void** block)
{
    return block[1];
}
}   // namespace ns_TAccess_AddrAccessNode_QRightChild

// @f4 0x141d4f3d0
namespace ns_TAccess_FreeAccessNode_QRightChild {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* TAccess_FreeAccessNode_QRightChild(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace ns_TAccess_FreeAccessNode_QRightChild

// @f4 0x141d4f3e0
namespace ns_RBTNode_QRightChild {
// Answers the block's secondary link.
void* RBTNode_QRightChild(void** block)
{
    return block[1];
}
}   // namespace ns_RBTNode_QRightChild

// @f4 0x141d4f3f0
namespace ns_TAccess_AddrAccessNode_QRootPtr {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* TAccess_AddrAccessNode_QRootPtr(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace ns_TAccess_AddrAccessNode_QRootPtr

// @f4 0x141d4f400
namespace ns_TAccess_FreeAccessNode_QRootPtr {
// mov rax, qword ptr [rcx + 0x30]. // src: reasoned name

void* TAccess_FreeAccessNode_QRootPtr(void* self, void* a2)
{
    return *(void**)((char*)self + 0x30);
}
}   // namespace ns_TAccess_FreeAccessNode_QRootPtr

// @f4 0x141d4f410
namespace ns_RBTNode_QRootPtr {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* RBTNode_QRootPtr(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace ns_RBTNode_QRootPtr

// @f4 0x141d4f420
namespace ns_BSTIntrusiveRBTree_LeftRight_QThisSide_BSD3DResourceCreator {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTIntrusiveRBTree_LeftRight_QThisSide_BSD3DResourceCreator(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_QThisSide_BSD3DResourceCreator

// @f4 0x141d4f430
namespace ns_BSTIntrusiveRBTree_LeftRight_QThisSide_BSD3DResourceCreator_2 {
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* BSTIntrusiveRBTree_LeftRight_QThisSide_BSD3DResourceCreator_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_QThisSide_BSD3DResourceCreator_2

// @f4 0x141d4f440
namespace ns_BSTIntrusiveRBTree_RightLeft_QThisSide_BSD3DResourceCreator {
// Answers the block's secondary link.
void* BSTIntrusiveRBTree_RightLeft_QThisSide_BSD3DResourceCreator(void** block)
{
    return block[1];
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_QThisSide_BSD3DResourceCreator

// @f4 0x141d4f450
namespace ns_BSTIntrusiveRBTree_RightLeft_QThisSide_BSD3DResourceCreator_2 {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* BSTIntrusiveRBTree_RightLeft_QThisSide_BSD3DResourceCreator_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_QThisSide_BSD3DResourceCreator_2

// @f4 0x141d4f460
namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove {
struct TaggedRBNode {
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator_3(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* xParent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator_3(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove

// @f4 0x141d4f5f0
namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Remove {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator_2(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator_4(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* xParent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator_2(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator_4(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Remove

// @f4 0x141d4f790
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock {
struct ID3D11Buffer;
namespace {
    class StoreBlockAlloc;
    struct StoreBlock {
        unsigned char activeTreeNode[0x20];
        StoreBlock* left;
        StoreBlock* right;
        StoreBlock** tree;
        uintptr_t parentAndColor;
        StoreBlock* previous;
        StoreBlock* next;
        unsigned int offset;
        unsigned int sizeAndFlags;
        enum { sizeMask = 0x1fffffff, inFreeTree = 0x40000000 };
        StoreBlock* Parent() const {
            return reinterpret_cast<StoreBlock*>(parentAndColor & ~uintptr_t(1));
        }
        void SetParent(StoreBlock* parent) {
            parentAndColor = (parentAndColor & 1) | reinterpret_cast<uintptr_t>(parent);
        }
    };
}
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            void RemoveFreeBlock(StoreBlock* apFreeBlock);
            StoreBlock* pSmallBlockA[16];
            unsigned int SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
            StoreBlockAlloc* pStoreBlockAllocator;
            StoreBlock* pFreeList;
            StoreBlock* pActiveList;
            StoreBlock* pLastBlock;
            ID3D11Buffer* pBuffer;
            unsigned int TotalFree, TotalAllocated;
        };
    };
};
extern "C" void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Remove(StoreBlock*);

// src: PC_PDB_2019 0x141d4f790
void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::RemoveFreeBlock(StoreBlock* apFreeBlock)
{
    const unsigned int bucket = ((apFreeBlock->sizeAndFlags & StoreBlock::sizeMask) >> 8) - 1;
    if (bucket < 16) {
        StoreBlock* next = apFreeBlock->next;
        if (next == apFreeBlock) {
            pSmallBlockA[bucket] = 0;
        } else {
            next->previous = apFreeBlock->previous;
            apFreeBlock->previous->next = apFreeBlock->next;
            if (pSmallBlockA[bucket] == apFreeBlock)
                pSmallBlockA[bucket] = next;
        }
        --SmallBlockFreeeCountA[bucket];
    } else if (apFreeBlock->sizeAndFlags & StoreBlock::inFreeTree) {
        StoreBlock* next = apFreeBlock->next;
        if (next != apFreeBlock) {
            StoreBlock** root = &pFreeList;

            next->parentAndColor = (apFreeBlock->parentAndColor & 1)
                ? next->parentAndColor | 1 : next->parentAndColor & ~uintptr_t(1);
            StoreBlock* parent = apFreeBlock->Parent();
            next->SetParent(parent);
            if (!parent)
                *root = next;
            else if (parent->left == apFreeBlock)
                parent->left = next;
            else
                parent->right = next;
            next->left = apFreeBlock->left;
            if (next->left)
                next->left->SetParent(next);
            next->right = apFreeBlock->right;
            if (next->right)
                next->right->SetParent(next);
            next->tree = root;
            next->sizeAndFlags |= StoreBlock::inFreeTree;
            next->previous = apFreeBlock->previous;
            apFreeBlock->previous->next = next;
        } else {
            BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Remove(apFreeBlock);
        }
        apFreeBlock->sizeAndFlags &= ~StoreBlock::inFreeTree;
    } else {
        apFreeBlock->next->previous = apFreeBlock->previous;
        apFreeBlock->previous->next = apFreeBlock->next;
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock

// @f4 0x141d4fc20
namespace ns_BSGraphics_ResourceCache_BSGraphics_DeferredTextureCopyInfo_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_DeferredTextureCopyInfo_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DeferredTextureCopyInfo_Shutdown

// @f4 0x141d4fc50
namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Shutdown

// @f4 0x141d4fc80
namespace ns_BSGraphics_ResourceCache_BSGraphics_Buffer_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_Buffer_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Buffer_Shutdown

// @f4 0x141d4fcb0
namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Shutdown

// @f4 0x141d4fce0
namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_Texture_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Shutdown

// @f4 0x141d4fd30
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryAlloc {
struct Block
{
    char pad00[0x50];
    uint32_t field50;           // 0x50
    uint32_t sizeAndFlags;      // 0x54
};

struct Request
{
    void* owner;                // 0x00
    char pad08[0x28];
    uint32_t size;              // 0x30
    char pad34[0x14];
    uint32_t field48;           // 0x48
    char pad4c;
    bool flag4d;                // 0x4d
};

struct Pool
{
    char pad00[0x120];
    void* current;              // 0x120
    uint32_t limit;             // 0x128

    void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateD3DBuffer();
    Block* BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock(uint32_t size, uint32_t alignment);
    bool BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryAlloc(Request* req);
};

bool Pool::BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryAlloc(Request* req)
{
    bool result = false;
    if (req->size < 0x8000000 && limit >= req->size)
    {
        if (!current)
            BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateD3DBuffer();
        Block* block = BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock(req->size, 0x10);
        if (block)
        {
            req->owner = current;
            req->flag4d = true;
            req->size = block->sizeAndFlags & 0x1fffffff;
            req->field48 = block->field50;
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryAlloc

// @f4 0x141d4fdc0
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryFree {
namespace BSGraphics
{
    class Buffer
    {
    public:
        void* pBuffer;
        void* pData;
        Buffer* pNext;
        void* pShaderResource;
        void* pUnorderedAccess;
        void* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        unsigned int SRAcquire;
        unsigned int UAVAcquire;
        unsigned int PendingRequests;
        unsigned int DataOffset;
    };
}

struct StoreBlock
{
    StoreBlock* pLeft;
    StoreBlock* pRight;
    void* unk10[8];
    unsigned int uiOffset;
};

namespace BSD3DResourceCreator
{
    namespace BufferAllocator
    {
        class D3DBufferHeap
        {
        public:
            bool TryFree(BSGraphics::Buffer* apBuffer);
            void DeallocateBlock(StoreBlock* apBlock);

            StoreBlock* pSmallBlockA[16];
            unsigned int SmallBlockFreeeCountA[16];
            unsigned int SmallBlockMaxFreeCountA[16];
            void* pStoreBlockAllocator;
            StoreBlock* pFreeList;
            StoreBlock* pActiveList;
            StoreBlock* pLastBlock;
            void* pBuffer;
            unsigned int TotalFree;
            unsigned int TotalAllocated;
        };

        // src: PC_PDB_2019 0x141d4fdc0
        bool D3DBufferHeap::TryFree(BSGraphics::Buffer* apBuffer)
        {
            bool bOwned = apBuffer->pBuffer == pBuffer;
            if (bOwned)
            {
                StoreBlock* pNode = pActiveList;
                unsigned int uiKey = apBuffer->DataOffset;
                StoreBlock* pBest = 0;
                unsigned int uiBestKey = 0xFFFFFFFF;
                while (pNode)
                {
                    if (uiBestKey == uiKey)
                        break;
                    unsigned int uiNodeKey = pNode->uiOffset;
                    if (uiNodeKey >= uiKey)
                    {
                        if (uiNodeKey < uiBestKey)
                        {
                            pBest = pNode;
                            uiBestKey = uiNodeKey;
                        }
                    }
                    if (uiKey < uiNodeKey)
                        pNode = pNode->pLeft;
                    else if (uiKey > uiNodeKey)
                        pNode = pNode->pRight;
                }
                if (pBest)
                    DeallocateBlock(pBest);
            }
            return bOwned;
        }
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryFree

// @f4 0x142bff900
namespace ns_atexit_iMaxNumberOfCopiesPerFrame {
// src: placeholder name atexit_iMaxNumberOfCopiesPerFrame (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff900)

extern SettingT<INISettingCollection> iMaxNumberOfCopiesPerFrame_2;

void atexit_iMaxNumberOfCopiesPerFrame()
{
    iMaxNumberOfCopiesPerFrame_2.~SettingT();
}
}   // namespace ns_atexit_iMaxNumberOfCopiesPerFrame

// @f4 0x142bff950
namespace ns_atexit_pDeviceProxy {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_pDeviceProxy()
{
}
}   // namespace ns_atexit_pDeviceProxy
