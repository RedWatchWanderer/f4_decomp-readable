// Functions of bsmain/BSTextureArray in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141cf0030
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTextureArray_MasterTexture_UpdateMapping {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
struct TextureNode {
  TextureNode *prev, *next;
  unsigned references, index, state;
};
struct NodeList {
  TextureNode *head;
  TextureNode *pop() {
    TextureNode *n = head;
    if (n) {
      TextureNode *next = n->next;
      if (next == n)
        head = 0;
      else {
        head = next;
        next->prev = n->prev;
        n->prev->next = next;
      }
      n->references = 0;
      n->next = 0;
      n->prev = 0;
      n->state = 1;
    }
    return n;
  }
};
struct TextureSlot {
  char textureInfo[16];
  TextureNode *node;
  unsigned priority, flags;
};
struct TextureIndices : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned &operator[](unsigned i) { return static_cast<unsigned *>(QBuffer())[i]; }
};
struct SlotArray : BSTArrayHeapAllocator, BSTArrayBase {
  TextureSlot &operator[](unsigned i) { return static_cast<TextureSlot *>(QBuffer())[i]; }
};
struct BSReadWriteLock {
  unsigned owner, count;
};
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
struct WriteGuard {
  BSReadWriteLock *ptr;
  WriteGuard(BSReadWriteLock &mutex) : ptr(&mutex) { BSReadWriteLock_LockForWrite(ptr); }
  void unlock() {
    if (ptr)
      BSReadWriteLock_UnlockWrite(ptr);
  }
};
struct BSTextureArray {
  struct MasterTexture;
};
typedef BSTextureArray::MasterTexture MasterTexture;
struct TextureOrder {
  MasterTexture *owner;
};
extern unsigned ArrayPartitionRecursive_BSTextureArray(TextureIndices *, const TextureOrder &, unsigned,
                              unsigned);
extern void ArrayQuickSortRecursive_BSTextureArray(TextureIndices *, const TextureOrder &, unsigned,
                          unsigned);
extern void BSTextureArray_MasterTexture_AddDataToPhysicalEntry(MasterTexture *, TextureSlot *, TextureNode *);
extern TextureNode *BSTextureArray_MasterTexture_GetFromLRU(MasterTexture *, unsigned);
struct BSTextureArray::MasterTexture {
  struct Methods {
    void *preceding[45];
    void (*discard)(MasterTexture *, unsigned, unsigned);
  } *methods;
  char renderer[0x120];
  SlotArray slots;
  TextureIndices pending;
  char poolState[0x20];
  NodeList freeList;
  TextureNode *active;
  char listState[8];
  BSReadWriteLock lock;
  unsigned maxNodes, allocations;
  bool dirty;
  void UpdateMapping();
  static void sortRange(TextureIndices &list, const TextureOrder &order,
                        unsigned first, unsigned last) {
    if (first < last) {
      unsigned mid = ArrayPartitionRecursive_BSTextureArray(&list, order, first, last);
      if (mid > first)
        ArrayQuickSortRecursive_BSTextureArray(&list, order, first, mid - 1);
      if (mid < list.size - 1)
        ArrayQuickSortRecursive_BSTextureArray(&list, order, mid + 1, last);
    }
  }
  void unlink(TextureNode *n) {
    TextureNode *next = n->next;
    if (!next)
      return;
    if (next == n)
      active = 0;
    else {
      if (active == n)
        active = next;
      next->prev = n->prev;
      n->prev->next = next;
    }
    n->next = 0;
    n->prev = 0;
  }
  TextureNode *takeFree() {
    TextureNode *n = freeList.pop();
    if (n)
      ++allocations;
    return n;
  }
  void attach(unsigned index, TextureNode *n) {
    n->index = index;
    n->references = 0;
    n->state = 0;
    slots[index].node = n;
    BSTextureArray_MasterTexture_AddDataToPhysicalEntry(this, &slots[index], n);
  }
  void append(TextureNode *n) {
    if (active) {
      n->next = active;
      n->prev = active->prev;
      active->prev->next = n;
      active->prev = n;
    } else {
      n->next = n;
      n->prev = n;
      active = n;
    }
  }
};

// src: PC_PDB_2019 0x141cf0030
void MasterTexture::UpdateMapping() {
  WriteGuard guard(lock);
  if (pending.size) {
    TextureIndices &list = pending;
    TextureOrder order = {this};
    if (list.size > 1)
      sortRange(list, order, 0, list.size - 1);
    unsigned total = pending.size;
    unsigned i = 0;
    bool exhausted = false;
    while (!exhausted && i < total) {
      unsigned index = list[i];
      TextureNode *n = slots[index].node;
      if (n)
        unlink(n);
      else if ((n = takeFree()) != 0)
        attach(index, n);
      else
        exhausted = true;
      ++i;
    }
    for (; i < total && active; ++i) {
      unsigned index = list[i];
      TextureNode *n = slots[index].node;
      if (n)
        unlink(n);
      else if ((n = BSTextureArray_MasterTexture_GetFromLRU(this, slots[index].priority &
                                               0x7fffffff)) != 0)
        attach(index, n);
    }
    while (total) {
      unsigned index = list[--total];
      TextureSlot &slot = slots[index];
      if (slot.node) {
        if (!slot.node->references) {
          unlink(slot.node);
          append(slot.node);
        }
      } else
        methods->discard(this, index, 2);
      slot.priority = 0x7fffffff;
    }
    if (list.data)
      list.size = 0;
  }
  dirty = false;
  guard.unlock();
}
}   // namespace ns_BSTextureArray_MasterTexture_UpdateMapping
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
