// Functions of bsmain/IOManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <Windows.h>

// @f4 0x141ca70e0
namespace ns_BSTIntrusiveRBTree_IOTask_unsigned_int64_IOManagerScheduleAccess_Remove {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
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

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_IOManager(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_IOManager_2(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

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
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_IOManager(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_IOManager_2(rootPtr, x, xParent);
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
}   // namespace ns_BSTIntrusiveRBTree_IOTask_unsigned_int64_IOManagerScheduleAccess_Remove

// @f4 0x141ca7280
namespace ns_BSTArray_RemoveFast_IOManager {
// Element type for this array of task-cycle event sinks.
template <class EventType>
class BSTEventSink;

class BSTaskManagerTaskCycleComleteEvent;

// Layout for BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>.
// The allocator block is at offset 0x00, the base element count at 0x10.
// src: PDB 1.10.155 class layout
struct BSTArray_EventSinkPtr {
    BSTArrayHeapAllocator allocator; // offset 0x00
    BSTArrayBase base;               // offset 0x10
};

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::RemoveFast
// src: PDB 1.10.155
void BSTArray_RemoveFast_IOManager(BSTArray_EventSinkPtr *array,
                   unsigned int aiIndex, unsigned int aiHowMany)
{
    unsigned int auiCount = aiHowMany;

    if (array->base.size - aiIndex - aiHowMany < aiHowMany)
        auiCount = array->base.size - aiIndex - aiHowMany;

    array->base.MoveItems(array->allocator.data, aiIndex, array->base.size - auiCount, auiCount, 8u);
    array->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_IOManager

// @f4 0x141ca72e0
namespace ns_BSTArray_RemoveFast_IOManager_2 {
void BSTArray_RemoveFast_IOManager_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_IOManager_2

// @f4 0x141ca79d0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd {
// src: PC_PDB_2019 0x141ca79d0

class IOTask;

typedef volatile long LongAtomic;

struct IOTaskQueue
{
    IOTask* m_data[512];                // 0x0000
    unsigned char m_pad1000[0x80];      // 0x1000
    volatile unsigned int m_start;      // 0x1080
    unsigned char m_pad1084[0x7c];      // 0x1084
    volatile unsigned int m_fetched;    // 0x1100
    unsigned char m_pad1104[0x7c];      // 0x1104
    volatile unsigned int m_end;        // 0x1180
};

bool BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(IOTaskQueue* self, IOTask* apElement)
{
    unsigned int end = self->m_end;
    unsigned int newEnd = end + 1;

    for (;;)
    {
        if (((self->m_start ^ newEnd) & 0x1ff) == 0)
            return false;

        if ((unsigned int)_InterlockedCompareExchange((LongAtomic*)&self->m_end, (long)newEnd, (long)end) == end)
            break;

        end = self->m_end;
        newEnd = end + 1;
    }

    self->m_data[end & 0x1ff] = apElement;
    _mm_mfence();

    unsigned int fetched = self->m_fetched;
    if (self->m_data[fetched & 0x1ff] != 0)
    {
        do
        {
            if (self->m_fetched == self->m_end)
                break;
            if ((unsigned int)_InterlockedCompareExchange((LongAtomic*)&self->m_fetched, (long)(fetched + 1), (long)fetched) != fetched)
                break;
            fetched = self->m_fetched;
        } while (self->m_data[fetched & 0x1ff] != 0);
    }

    return true;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd

// @f4 0x141ca7a90
namespace ns_IOManagerThread_WaitExit {
struct WorkerCompletionFlag {
  volatile bool ready;
};

// src: reasoned wait for a worker completion flag with bounded active yielding.
void WaitForWorkerCompletion(const void *worker) {
  const uint8_t *data = static_cast<const uint8_t *>(worker);
  uint32_t attempts = 0;
  while (!reinterpret_cast<const WorkerCompletionFlag *>(data + 0xC8)->ready) {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
}
}   // namespace ns_IOManagerThread_WaitExit
