// Functions of game/misc/DeferredDeleter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <emmintrin.h>
#include <new>
#include <cstdint>
#include "shared/BSTArrayIterator.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefCounted.h"
#include "types/BINKTEXTURESET.h"
#include "enums/ProcessResult.h"
#include "NiRefObject.h"
#include "shared/QueuedFile.h"
#include "types/BSAnimationGraphManager.h"
#include "NiAVObject.h"
#include "types/BSCloneReserver.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/BSTSmartPointer_BSAnimationGraphManager.h"
#include "layout/NiPointer_BSCloneReserver.h"
#include "layout/NiPointer_NiAVObject.h"

template <class T0, class T1> class BSPointerHandle;
template <int V0, int V1> class BSUntypedPointerHandle;
class BSTempEffect;

// @f4 0x140d307b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_DeferredDeleter {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkDeferredDeleter_QueueStatusEvent*));
}
}   // namespace ns_BSTArray_MoveItems_DeferredDeleter

// @f4 0x140d307e0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_ptr_128_0 {
    void* QueueA[128];
    volatile long uiQueueStart;
    char pad1[124];
    volatile long uiQueueFetched;
    char pad2[124];
    volatile long uiQueueEnd;
};

void* RingQueuePop(BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_ptr_128_0* q)
{
    unsigned int i = q->uiQueueStart;
    long tail = q->uiQueueEnd;
    for (;;) {
        if (i == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->uiQueueStart, i + 1, i) == i)
            break;
        i = q->uiQueueStart;
        tail = q->uiQueueEnd;
    }

    void** slot = q->QueueA + ((unsigned long)i & 0x7f);
    void* pelement = *slot;
    *slot = nullptr;

    unsigned int j = q->uiQueueFetched;
    for (;;) {
        if (q->QueueA[q->uiQueueFetched & 0x7f] != nullptr)
            break;
        if (q->uiQueueFetched == q->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&q->uiQueueFetched, j + 1, j) != j)
            break;
        j = q->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next

// @f4 0x140d30890  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_ptr_64_0 {
    void* QueueA[64];
    volatile long uiQueueStart;
    char pad1[124];
    volatile long uiQueueFetched;
    char pad2[124];
    volatile long uiQueueEnd;
};

void* RingQueuePop(BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_ptr_64_0* q)
{
    unsigned int i = q->uiQueueStart;
    long tail = q->uiQueueEnd;
    for (;;) {
        if (i == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->uiQueueStart, i + 1, i) == i)
            break;
        i = q->uiQueueStart;
        tail = q->uiQueueEnd;
    }

    void** slot = q->QueueA + ((unsigned long)i & 0x3f);
    void* pelement = *slot;
    *slot = nullptr;

    unsigned int j = q->uiQueueFetched;
    for (;;) {
        if (q->QueueA[q->uiQueueFetched & 0x3f] != nullptr)
            break;
        if (q->uiQueueFetched == q->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&q->uiQueueFetched, j + 1, j) != j)
            break;
        j = q->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Next

// @f4 0x140d30940  bscore/bstlocklessqueue.h:289
// A lock-free ring of 8 pointers; each cursor sits on its own cache line.
struct PointerRing8 {
    void* QueueA[8];
    uint64_t pad40;
    uint64_t pad48;
    uint64_t pad50;
    uint64_t pad58;
    uint64_t pad60;
    uint64_t pad68;
    uint64_t pad70;
    uint64_t pad78;
    volatile long uiQueueStart;
    uint32_t pad84;
    uint64_t pad88;
    uint64_t pad90;
    uint64_t pad98;
    uint64_t padA0;
    uint64_t padA8;
    uint64_t padB0;
    uint64_t padB8;
    uint64_t padC0;
    uint64_t padC8;
    uint64_t padD0;
    uint64_t padD8;
    uint64_t padE0;
    uint64_t padE8;
    uint64_t padF0;
    uint64_t padF8;
    volatile long uiQueueFetched;
    uint32_t pad104;
    uint64_t pad108;
    uint64_t pad110;
    uint64_t pad118;
    uint64_t pad120;
    uint64_t pad128;
    uint64_t pad130;
    uint64_t pad138;
    uint64_t pad140;
    uint64_t pad148;
    uint64_t pad150;
    uint64_t pad158;
    uint64_t pad160;
    uint64_t pad168;
    uint64_t pad170;
    uint64_t pad178;
    volatile long uiQueueEnd;
};

// Takes the next pointer, or null when the ring is empty; then moves the release cursor past emptied slots.
void* BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Next(PointerRing8* ring) {
    unsigned int i = ring->uiQueueStart;
    while (i != ring->uiQueueEnd) {
        if (_InterlockedCompareExchange(&ring->uiQueueStart, i + 1, i) == i) {
            void* pelement = ring->QueueA[i & 7];
            ring->QueueA[i & 7] = 0;
            unsigned int j = ring->uiQueueFetched;
            while (ring->QueueA[ring->uiQueueFetched & 7] == 0) {
                if (ring->uiQueueFetched == ring->uiQueueStart) {
                    break;
                }
                if (_InterlockedCompareExchange(&ring->uiQueueFetched, j + 1, j) != j) {
                    break;
                }
                j = ring->uiQueueFetched;
            }
            return pelement;
        }
        i = ring->uiQueueStart;
    }
    return 0;
}

// @f4 0x140d309f0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096 {
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[0x1000];
    volatile long uiQueueStart;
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
    volatile long uiQueueFetched;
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
    volatile long uiQueueEnd;

    void* BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096() {
    for (;;) {
        unsigned int i = uiQueueStart;
        if (i == uiQueueEnd) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&uiQueueStart, i + 1, i) == i) {
            void* pelement = QueueA[i & 0xfff];
            QueueA[i & 0xfff] = nullptr;
            unsigned int j = uiQueueFetched;
            if (!QueueA[uiQueueFetched & 0xfff]) {
                do {
                    if (uiQueueFetched == uiQueueStart) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&uiQueueFetched, j + 1, j) != j) {
                        break;
                    }
                    j = uiQueueFetched;
                } while (!QueueA[uiQueueFetched & 0xfff]);
            }
            return pelement;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096

// @f4 0x140d30ab0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[128];
    volatile long uiQueueStart;
    char pad1[124];
    volatile long uiQueueFetched;
    char pad2[124];
    volatile long uiQueueEnd;
};

void* RingQueuePop(BSTLocklessQueue_PtrMultiProdCons* q)
{
    unsigned int i = q->uiQueueStart;
    long tail = q->uiQueueEnd;
    for (;;) {
        if (i == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->uiQueueStart, i + 1, i) == i)
            break;
        i = q->uiQueueStart;
        tail = q->uiQueueEnd;
    }

    void** slot = q->QueueA + ((unsigned long)i & 0x7f);
    void* pelement = *slot;
    *slot = nullptr;

    unsigned int j = q->uiQueueFetched;
    for (;;) {
        if (q->QueueA[q->uiQueueFetched & 0x7f] != nullptr)
            break;
        if (q->uiQueueFetched == q->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&q->uiQueueFetched, j + 1, j) != j)
            break;
        j = q->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128

// @f4 0x140d30b60  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSAnimationGraphManager {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[128];
    volatile long uiQueueStart;
    char pad1[124];
    volatile long uiQueueFetched;
    char pad2[124];
    volatile long uiQueueEnd;
};

void* RingQueuePop(BSTLocklessQueue_PtrMultiProdCons* q)
{
    unsigned int i = q->uiQueueStart;
    long tail = q->uiQueueEnd;
    for (;;) {
        if (i == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->uiQueueStart, i + 1, i) == i)
            break;
        i = q->uiQueueStart;
        tail = q->uiQueueEnd;
    }

    void** slot = q->QueueA + ((unsigned long)i & 0x7f);
    void* pelement = *slot;
    *slot = nullptr;

    unsigned int j = q->uiQueueFetched;
    for (;;) {
        if (q->QueueA[q->uiQueueFetched & 0x7f] != nullptr)
            break;
        if (q->uiQueueFetched == q->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&q->uiQueueFetched, j + 1, j) != j)
            break;
        j = q->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSAnimationGraphManager

// @f4 0x140d30c10  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BipedAnim {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[128];
    volatile long uiQueueStart;
    char pad1[124];
    volatile long uiQueueFetched;
    char pad2[124];
    volatile long uiQueueEnd;
};

void* RingQueuePop(BSTLocklessQueue_PtrMultiProdCons* q)
{
    unsigned int i = q->uiQueueStart;
    long tail = q->uiQueueEnd;
    for (;;) {
        if (i == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->uiQueueStart, i + 1, i) == i)
            break;
        i = q->uiQueueStart;
        tail = q->uiQueueEnd;
    }

    void** slot = q->QueueA + ((unsigned long)i & 0x7f);
    void* pelement = *slot;
    *slot = nullptr;

    unsigned int j = q->uiQueueFetched;
    for (;;) {
        if (q->QueueA[q->uiQueueFetched & 0x7f] != nullptr)
            break;
        if (q->uiQueueFetched == q->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&q->uiQueueFetched, j + 1, j) != j)
            break;
        j = q->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BipedAnim

// @f4 0x140d30cc0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[128];
    volatile long uiQueueStart;
    char pad1[124];
    volatile long uiQueueFetched;
    char pad2[124];
    volatile long uiQueueEnd;
};

void* RingQueuePop(BSTLocklessQueue_PtrMultiProdCons* q)
{
    unsigned int i = q->uiQueueStart;
    long tail = q->uiQueueEnd;
    for (;;) {
        if (i == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->uiQueueStart, i + 1, i) == i)
            break;
        i = q->uiQueueStart;
        tail = q->uiQueueEnd;
    }

    void** slot = q->QueueA + ((unsigned long)i & 0x7f);
    void* pelement = *slot;
    *slot = nullptr;

    unsigned int j = q->uiQueueFetched;
    for (;;) {
        if (q->QueueA[q->uiQueueFetched & 0x7f] != nullptr)
            break;
        if (q->uiQueueFetched == q->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&q->uiQueueFetched, j + 1, j) != j)
            break;
        j = q->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Next

// @f4 0x140d30d70  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next {
struct BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0 {
    void* QueueA[0x1000];
    volatile long uiQueueStart;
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
    volatile long uiQueueFetched;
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
    volatile long uiQueueEnd;

    void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next() {
    for (;;) {
        unsigned int i = uiQueueStart;
        if (i == uiQueueEnd) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&uiQueueStart, i + 1, i) == i) {
            void* pelement = QueueA[i & 0xfff];
            QueueA[i & 0xfff] = nullptr;
            unsigned int j = uiQueueFetched;
            if (!QueueA[uiQueueFetched & 0xfff]) {
                do {
                    if (uiQueueFetched == uiQueueStart) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&uiQueueFetched, j + 1, j) != j) {
                        break;
                    }
                    j = uiQueueFetched;
                } while (!QueueA[uiQueueFetched & 0xfff]);
            }
            return pelement;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next

// @f4 0x140d30e30  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0 {
    void* QueueA[32];
    volatile long uiQueueStart;
    char pad1[124];
    volatile long uiQueueFetched;
    char pad2[124];
    volatile long uiQueueEnd;
};

void* RingQueuePop(BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0* q)
{
    unsigned int i = q->uiQueueStart;
    long tail = q->uiQueueEnd;
    for (;;) {
        if (i == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->uiQueueStart, i + 1, i) == i)
            break;
        i = q->uiQueueStart;
        tail = q->uiQueueEnd;
    }

    void** slot = q->QueueA + ((unsigned long)i & 0x1f);
    void* pelement = *slot;
    *slot = nullptr;

    unsigned int j = q->uiQueueFetched;
    for (;;) {
        if (q->QueueA[q->uiQueueFetched & 0x1f] != nullptr)
            break;
        if (q->uiQueueFetched == q->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&q->uiQueueFetched, j + 1, j) != j)
            break;
        j = q->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Next

// @f4 0x140d30ee0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0 {
    void* QueueA[128];
    volatile long uiQueueStart;
    char pad1[124];
    volatile long uiQueueFetched;
    char pad2[124];
    volatile long uiQueueEnd;
};

void* RingQueuePop(BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0* q)
{
    unsigned int i = q->uiQueueStart;
    long tail = q->uiQueueEnd;
    for (;;) {
        if (i == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->uiQueueStart, i + 1, i) == i)
            break;
        i = q->uiQueueStart;
        tail = q->uiQueueEnd;
    }

    void** slot = q->QueueA + ((unsigned long)i & 0x7f);
    void* pelement = *slot;
    *slot = nullptr;

    unsigned int j = q->uiQueueFetched;
    for (;;) {
        if (q->QueueA[q->uiQueueFetched & 0x7f] != nullptr)
            break;
        if (q->uiQueueFetched == q->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&q->uiQueueFetched, j + 1, j) != j)
            break;
        j = q->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Next

// @f4 0x140d30f90  bscore/bstlocklessqueue.h:289
struct LFQueue {
    void* QueueA[128];       // 0x000
    volatile uint32_t uiQueueStart;          // 0x400
    char pad404[0x7c];
    volatile uint32_t uiQueueFetched;       // 0x480
    char pad484[0x7c];
    volatile uint32_t uiQueueEnd;         // 0x500

    void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Next();
};

void* LFQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Next() {
    uint32_t i = uiQueueStart;
    while (i != uiQueueEnd) {
        if ((uint32_t)_InterlockedCompareExchange((long*)&uiQueueStart, i + 1, i) == i) {
            void* pelement = QueueA[i & 0x7f];
            QueueA[i & 0x7f] = 0;
            uint32_t j = uiQueueFetched;
            while (QueueA[uiQueueFetched & 0x7f] == 0) {
                if (uiQueueFetched == uiQueueStart)
                    break;
                if ((uint32_t)_InterlockedCompareExchange((long*)&uiQueueFetched, j + 1, j) != j)
                    break;
                j = uiQueueFetched;
            }
            return pelement;
        }
        i = uiQueueStart;
    }
    return 0;
}

// @f4 0x140d31040  bscore/bstevent.h:207
namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class BSTEventSource_DeferredDeleter_QueueStatusEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, BSTEventSource_DeferredDeleter_QueueStatusEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_DeferredDeleter_QueueStatusEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_DeferredDeleter_QueueStatusEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_DeferredDeleter_QueueStatusEvent::BSTEventSource_DeferredDeleter_QueueStatusEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_Notify

// @f4 0x140d325a0  game/misc/DeferredDeleter.cpp:69
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_PopProcessedItem {
struct KeyHandler
{
    virtual bool ProcessItemImpl(uint32_t& key, void* argument);

    uint8_t unknown008[0x78];
    uint8_t table;
};

bool QueueWithOverflow_Pop_BSPointerHandle_2048(void* table, uint32_t& key);

// 2 when the table yields no key, otherwise 0 when the handler accepts it and 1 when it does not.
int ProcessQueuePolicyBase_ReferenceQueuePolicy_PopProcessedItem(KeyHandler* handler, void* aItem)
{
    uint32_t topItem = 0;
    int eretVal = EmptyQueue;
    if (QueueWithOverflow_Pop_BSPointerHandle_2048(&handler->table, topItem))
        eretVal = handler->ProcessItemImpl(topItem, aItem) ? Success : Discard;
    return eretVal;
}
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_PopProcessedItem

// @f4 0x140d32690  bssystem/IDeferredDeleter.h:610
namespace ns_CleanupQueue_PostCleanup_Actor3DQueuePolicy {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_Actor3DQueuePolicy()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_CleanupQueue_PostCleanup_Actor3DQueuePolicy

// @f4 0x140d326b0  bssystem/IDeferredDeleter.h:610
namespace ns_CleanupQueue_PostCleanup_AnimationQueuePolicy {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_AnimationQueuePolicy()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_CleanupQueue_PostCleanup_AnimationQueuePolicy

// @f4 0x140d326d0  bssystem/IDeferredDeleter.h:610
namespace ns_CleanupQueue_PostCleanup_BaseObjectQueuePolicy {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_BaseObjectQueuePolicy()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_CleanupQueue_PostCleanup_BaseObjectQueuePolicy

// @f4 0x140d326f0  bssystem/IDeferredDeleter.h:610
namespace ns_CleanupQueue_PostCleanup_BipedAnimQueuePolicy {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_BipedAnimQueuePolicy()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_CleanupQueue_PostCleanup_BipedAnimQueuePolicy

// @f4 0x140d32710  bssystem/IDeferredDeleter.h:610
namespace ns_CleanupQueue_PostCleanup_CloneReserverQueuePolicy {
// Per-thread 32-bit slot of the animation cleanup queue. It is volatile, so
// the read and the write-back below both stay in the generated code.
extern __declspec(thread) volatile int32_t etMemContextS;

void CleanupQueue_PostCleanup_CloneReserverQueuePolicy()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_CleanupQueue_PostCleanup_CloneReserverQueuePolicy

// @f4 0x140d32940  bssystem/IDeferredDeleter.h:610
namespace ns_CleanupQueue_PostCleanup_MuzzleFlashQueuePolicy {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_MuzzleFlashQueuePolicy()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_CleanupQueue_PostCleanup_MuzzleFlashQueuePolicy

// @f4 0x140d32960  bssystem/IDeferredDeleter.h:610
namespace ns_CleanupQueue_PostCleanup_QueuedFileQueuePolicy {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_QueuedFileQueuePolicy()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_CleanupQueue_PostCleanup_QueuedFileQueuePolicy

// @f4 0x140d32b70  bssystem/IDeferredDeleter.h:610
namespace ns_CleanupQueue_PostCleanup_TempEffectQueuePolicy {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_TempEffectQueuePolicy()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_CleanupQueue_PostCleanup_TempEffectQueuePolicy

// @f4 0x140d32d60  game/misc/DeferredDeleter.cpp:450
extern "C" void BSTempEffect_HandleDeferredDelete(void* self);


extern "C" bool TempEffectProcessPolicy_TempEffectQueuePolicy_ProcessItemImpl(void* self, RefCounted** aItem, RefCounted** arProcessedItem)
{
    BSTempEffect_HandleDeferredDelete(*aItem);
    RefCounted* oldPtr = *arProcessedItem;
    RefCounted* newPtr = *aItem;
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        *arProcessedItem = newPtr;
        if (oldPtr != nullptr) {
            reinterpret_cast<NiRefObject*>(oldPtr)->DecRefCount();
        }
    }
    return true;
}

// @f4 0x140d32e40  bssystem/IDeferredDeleter.h:622
namespace ns_CleanupQueue_ProcessNextItem_ReferenceQueuePolicy {
struct BSPointerHandle
{
    uint32_t iBits;
    BSPointerHandle() : iBits(0) {}
};

struct OverflowQueue64
{
    uint8_t pad[0xE00];
};

struct OverflowQueue2048
{
    uint8_t pad[0x100];
};

extern "C" bool QueueWithOverflow_Pop_BSPointerHandle_2048(OverflowQueue2048* apQueue, BSPointerHandle& arOut);
extern "C" void QueueWithOverflow_Push_BSPointerHandle_TESObjectREFR(OverflowQueue64* apQueue, const BSPointerHandle& arIn);

class ReferenceHandleProcessPolicy
{
public:
    virtual bool ProcessItemImpl(const BSPointerHandle& arIn, BSPointerHandle& arOut);
    uint8_t pad08[0x78];
};

class CleanupQueue
{
public:
    enum ProcessResult
    {
        kSuccess = 0,
        kFailure = 1,
        kEmpty = 2
    };

    uint8_t pad00[0x80];
    OverflowQueue64 kPostQueue;
    ReferenceHandleProcessPolicy kProcessPolicy;
    OverflowQueue2048 kInputQueue;

    bool ProcessNextItem();
};

// src: PC_PDB_2019 0x140d32e40
bool CleanupQueue::ProcessNextItem()
{
    BSPointerHandle topItem;
    BSPointerHandle kInHandle;
    ProcessResult eResult = kEmpty;
    ReferenceHandleProcessPolicy& rProcess = kProcessPolicy;
    OverflowQueue64& rPost = kPostQueue;

    if (QueueWithOverflow_Pop_BSPointerHandle_2048(&kInputQueue, kInHandle))
    {
        eResult = rProcess.ProcessItemImpl(kInHandle, topItem) ? kSuccess : kFailure;
        if (eResult == kSuccess)
        {
            QueueWithOverflow_Push_BSPointerHandle_TESObjectREFR(&rPost, topItem);
        }
    }

    return eResult != kEmpty;
}
}   // namespace ns_CleanupQueue_ProcessNextItem_ReferenceQueuePolicy

// @f4 0x140d32ec0  bssystem/IDeferredDeleter.h:622
namespace ns_CleanupQueue_ProcessNextItem_TempEffectQueuePolicy {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

static inline void IncRef(NiRefObject* object)
{
    if (object)
        _InterlockedIncrement(&object->m_uiRefCount);
}

static inline void DecRef(NiRefObject* object)
{
    if (object)
    {
        long remaining = _InterlockedDecrement(&object->m_uiRefCount);
        if (remaining == 0)
            object->DeleteThis();
    }
}

struct OverflowQueue
{
    uint8_t unk00[0x80];
};

struct Filter
{
    virtual bool ProcessItemImpl(NiRefObject** popped, NiRefObject** output);

    uint8_t unk08[0x78];
    OverflowQueue overflow;
};

struct PrimaryQueue
{
    uint8_t unk00[0x100];
};

struct NextQueue
{
    uint8_t unk00[0x300];
};

struct Arena
{
    uint8_t unk00[0x80];
};

bool QueueWithOverflow_NiPointer_BSTempEffect_2048_Pop(OverflowQueue* queue, NiRefObject** result);
NiRefObject** BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Next(NextQueue* queue);
void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(PrimaryQueue* queue, NiRefObject** slot);
NiRefObject** BSTObjectArena_Reserve_BSTempEffect(Arena* arena);

struct Processor
{
    uint8_t unk000[0x100];
    PrimaryQueue primaryQueue;
    uint8_t unk200[0x200];
    NextQueue ItemQueue_ItemQueue_Free;
    BSSpinLock ItemQueue_OverflowLock;
    Arena arena;
    uint8_t unk788[0x78];
    Filter filter;
};

// src: PC_PDB_2019 0x140d32ec0
bool CleanupQueue_ProcessNextItem_TempEffectQueuePolicy(Processor* processor)
{
    Filter* filter = &processor->filter;
    NiRefObject* topItem = 0;
    NiRefObject* popped = 0;
    int status = 2;

    if (QueueWithOverflow_NiPointer_BSTempEffect_2048_Pop(&filter->overflow, &popped))
        status = !filter->ProcessItemImpl(&popped, &topItem);
    DecRef(popped);

    if (status == 0)
    {
        NiRefObject** slot = BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Next(&processor->ItemQueue_ItemQueue_Free);
        if (slot)
        {
            NiRefObject* previous = (&slot[0])[0];
            NiRefObject* outgoing = (&topItem)[0];
            if (previous != outgoing)
            {
                IncRef(outgoing);
                (&slot[0])[0] = outgoing;
                DecRef(previous);
            }
            BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(&processor->primaryQueue, slot);
        }
        else
        {
            BSSpinLock* lock = &processor->ItemQueue_OverflowLock;
            lock->Lock();
            NiRefObject** freeSlot = BSTObjectArena_Reserve_BSTempEffect(&processor->arena);
            if (freeSlot)
            {
                (&freeSlot[0])[0] = topItem;
                NiRefObject* held = topItem;
                IncRef(held);
                (&freeSlot[0])[0] = held;
            }
            if (lock)
                lock->Unlock();
        }
    }

    bool result = status != 2;
    DecRef(topItem);
    return result;
}
}   // namespace ns_CleanupQueue_ProcessNextItem_TempEffectQueuePolicy

// @f4 0x140d33020  bssystem/IDeferredDeleter.h:398
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_Actor3DQueuePolicy_ProcessNow(char* self, layout::NiPointer_NiAVObject* aItem, layout::NiPointer_NiAVObject* arProcessedItem)
{
    NiAVObject* value1 = arProcessedItem->m_pObject;
    NiAVObject* value2 = aItem->m_pObject;
    if (value1 != value2) {
        if (value2 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(&value2->m_uiRefCount));
        }
        arProcessedItem->m_pObject = value2;
        if (value1 != 0) {
            reinterpret_cast<NiRefObject*>(value1)->DecRefCount();
        }
    }
    return Success;
}

// @f4 0x140d33060  bssystem/IDeferredDeleter.h:398
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_AnimationQueuePolicy_ProcessNow(char* self, char* aItem, char* arProcessedItem)
{
    char* value1 = *reinterpret_cast<char**>(aItem);
    char* value2 = *reinterpret_cast<char**>(arProcessedItem);
    if (value1 != value2) {
        if (value1 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
        }
        *reinterpret_cast<char**>(arProcessedItem) = value1;
        if (value2 != 0) {
            long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
            if (interlockedDecrement == 0) {
                delete reinterpret_cast<BSAnimationGraphManager*>(value2);
            }
        }
    }
    return Success;
}

// @f4 0x140d330b0  bssystem/IDeferredDeleter.h:398
namespace ns_DoNothingProcessPolicy_BipedAnimQueuePolicy_ProcessNow {
void BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList(void*, void*, void*);

int DoNothingProcessPolicy_BipedAnimQueuePolicy_ProcessNow(void* apArg1, void* aItem, void* arProcessedItem)
{
    BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList(arProcessedItem, aItem, arProcessedItem);
    return Success;
}
}   // namespace ns_DoNothingProcessPolicy_BipedAnimQueuePolicy_ProcessNow

// @f4 0x140d330d0  bssystem/IDeferredDeleter.h:398
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_CloneReserverQueuePolicy_ProcessNow(char* self, layout::NiPointer_BSCloneReserver* aItem, layout::NiPointer_BSCloneReserver* arProcessedItem)
{
    BSCloneReserver* value1 = arProcessedItem->m_pObject;
    BSCloneReserver* value2 = aItem->m_pObject;
    if (value1 != value2) {
        if (value2 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(&value2->m_uiRefCount));
        }
        arProcessedItem->m_pObject = value2;
        if (value1 != 0) {
            reinterpret_cast<NiRefObject*>(value1)->DecRefCount();
        }
    }
    return Success;
}

// @f4 0x140d33140  bssystem/IDeferredDeleter.h:398
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DoNothingProcessPolicy_QueuedFileQueuePolicy_ProcessNow(char* self, char* aItem, char* arProcessedItem)
{
    char* value1 = *reinterpret_cast<char**>(arProcessedItem);
    char* value2 = *reinterpret_cast<char**>(aItem);
    if (value1 != value2) {
        if (value2 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x30)));
        }
        *reinterpret_cast<char**>(arProcessedItem) = value2;
        if (value1 != 0) {
            long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x30)));
            if (interlockedDecrement == 0) {
                delete reinterpret_cast<QueuedFile*>(value1);
            }
        }
    }
    return Success;
}

// @f4 0x140d33180  game/misc/DeferredDeleter.cpp:61
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ProcessQueuePolicyBase_ReferenceQueuePolicy_ProcessNow(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(self))[0](self);
    bool value3 = result2 == 0;
    return value3;
}

// @f4 0x140d331a0  game/misc/DeferredDeleter.cpp:61
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ProcessQueuePolicyBase_TempEffectQueuePolicy_ProcessNow(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(self))[0](self);
    bool value3 = result2 == 0;
    return value3;
}

// @f4 0x140d33390  bssystem/IDeferredDeleter.h:567
namespace ns_CleanupQueue_PumpQueue_BaseObjectQueuePolicy {
extern __declspec(thread) int etMemContextS;

struct TESBoundObject : TESForm
{
};

struct QueueWithOverflowTESBoundObject64
{
    bool Pop(TESBoundObject** item);
};

struct IGCQueue
{
    unsigned char pad[0x80];
    QueueWithOverflowTESBoundObject64 ItemQueue;
};

bool QueueWithOverflow_TESBoundObject_64_Pop(void* queue, TESBoundObject** item);
void TESDataHandler_ReleaseForm(void* manager, TESForm* form);
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct SavedMarker
{
    int value;
};

struct PoppedItem
{
    TESBoundObject* value;
};

// Real name: CleanupQueue<BaseObjectQueuePolicy,FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue  // src: PC_PDB_2019 0x140d33390
bool CleanupQueue_PumpQueue_BaseObjectQueuePolicy(IGCQueue* self)
{
    SavedMarker marker;
    marker.value = etMemContextS;
    etMemContextS = 0x56;

    PoppedItem popped;
    if (QueueWithOverflow_TESBoundObject_64_Pop(&self->ItemQueue, &popped.value))
    {
        TESBoundObject* savedItem = popped.value;
        TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, savedItem);
        delete savedItem;
        etMemContextS = marker.value;
        return true;
    }
    etMemContextS = marker.value;
    return false;
}
}   // namespace ns_CleanupQueue_PumpQueue_BaseObjectQueuePolicy

// @f4 0x140d33420  bssystem/IDeferredDeleter.h:567
// Per-thread mode word at .tls offset 0x9c0.  src: reasoned name
extern "C" { extern __declspec(thread) int32_t etMemContextS; }

// Runs the operation in the alternate mode.  src: reasoned name
bool CleanupQueue_CleanNextItem_BipedAnimQueuePolicy(void* self);

// Runs the operation with the mode word switched to 0x56.  src: reasoned name
bool CleanupQueue_PumpQueue_BipedAnimQueuePolicy(void* self)
{
    int32_t saved = etMemContextS;
    etMemContextS = 0x56;
    bool result = CleanupQueue_CleanNextItem_BipedAnimQueuePolicy(self);
    etMemContextS = saved;
    return result != 0;
}

// @f4 0x140d334f0  bssystem/IDeferredDeleter.h:567
namespace ns_CleanupQueue_PumpQueue_MovieResourceQueuePolicy {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~AllocationContextScope() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct CleanupQueue;
uint8_t CleanupQueue_CleanNextItem_MovieResourceQueuePolicy(CleanupQueue* queue) throw();

// A queue of resources waiting to be cleaned up.
struct CleanupQueue {
    bool PumpQueue() throw();
};

// Processes the queue with the thread's allocation context set to 0x46; true when anything was done.
bool CleanupQueue::PumpQueue() throw()
{
    AllocationContextScope scope(0x46);
    return CleanupQueue_CleanNextItem_MovieResourceQueuePolicy(this) != 0;
}
}   // namespace ns_CleanupQueue_PumpQueue_MovieResourceQueuePolicy

// @f4 0x140d33620  bssystem/IDeferredDeleter.h:567
namespace ns_CleanupQueue_PumpQueue_ReferenceQueuePolicy {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct Queue;
uint8_t CleanupQueue_ProcessNextItem_ReferenceQueuePolicy(Queue* queue) throw();
uint8_t CleanupQueue_CleanNextItem_ReferenceQueuePolicy(Queue* queue) throw();

struct Scope
{
    uint32_t saved;
    Scope(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~Scope() throw() { etMemContextS = saved; }
};

uint8_t CleanupQueue_PumpQueue_ReferenceQueuePolicy(Queue* queue)
{
    Scope scope(0x56);
    uint8_t first = CleanupQueue_ProcessNextItem_ReferenceQueuePolicy(queue);
    uint8_t second = CleanupQueue_CleanNextItem_ReferenceQueuePolicy(queue);
    return second || first;
}
}   // namespace ns_CleanupQueue_PumpQueue_ReferenceQueuePolicy

// @f4 0x140d33840  game/misc/DeferredDeleter.cpp:51
// ProcessQueuePolicyBase_ReferenceQueuePolicy_Push: 20 bytes.
// Forwarder: steps the incoming pointer 0x80 bytes forward to the subobject
// the callee works on. Always returns true.

struct Subobject;

void QueueWithOverflow_Push_BSPointerHandle_2048(Subobject* object, const BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >&);

bool ProcessQueuePolicyBase_ReferenceQueuePolicy_Push(Subobject* object, const BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& aItem)
{
    QueueWithOverflow_Push_BSPointerHandle_2048(reinterpret_cast<Subobject*>(reinterpret_cast<char*>(object) + 0x80), aItem);
    return true;
}

// @f4 0x140d33860  game/misc/DeferredDeleter.cpp:51
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_Push {
void QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(char*, const NiPointer<BSTempEffect>&);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t ProcessQueuePolicyBase_TempEffectQueuePolicy_Push(char* self, const NiPointer<BSTempEffect>& aItem)
{
    QueueWithOverflow_NiPointer_BSTempEffect_2048_Push((self + 0x80), aItem);
    return 1;
}
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_Push

// @f4 0x140d33880  game/misc/DeferredDeleter.cpp:471
// src: reasoned name

void QueueWithOverflow_MovieResource_4_Push();

bool QueuePostCleanupPolicy_MovieResourceQueuePolicy_Push()
{
    QueueWithOverflow_MovieResource_4_Push();
    return 1;
}

// @f4 0x140d33890  game/misc/DeferredDeleter.cpp:471
namespace ns_QueuePostCleanupPolicy_ReferenceQueuePolicy_Push {
// src: reasoned name

void QueueWithOverflow_Push_BSPointerHandle_TESObjectREFR();

bool QueuePostCleanupPolicy_ReferenceQueuePolicy_Push()
{
    QueueWithOverflow_Push_BSPointerHandle_TESObjectREFR();
    return 1;
}
}   // namespace ns_QueuePostCleanupPolicy_ReferenceQueuePolicy_Push

// @f4 0x140d338a0  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_TESBoundObject_64_Push {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Node
{
    void* value;
};

struct Pool
{
    char data[8];
};

Node* BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next(void* pool) throw();
Node* BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve(void* pool) throw();
void BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add(void* list, Node* node) throw();

struct QueueWithOverflow_TESBoundObject_ptr_64
{
    void QueueWithOverflow_TESBoundObject_64_Push(void** value) throw();

    char pad000[0x200];
    char ItemQueue_Queued[0x600];           // 0x200
    char ItemQueue_Free[0x600];           // 0x800
    BSSpinLock OverflowLock;            // 0xe00
    char OverflowA_pHead[8];           // 0xe08
};

void QueueWithOverflow_TESBoundObject_ptr_64::QueueWithOverflow_TESBoundObject_64_Push(void** aItem) throw()
{
    Node* node = BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next(ItemQueue_Free);
    if (node)
    {
        node->value = *aItem;
        BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add(ItemQueue_Queued, node);
        return;
    }
    BSAutoLock guard(&OverflowLock);
    node = BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve(OverflowA_pHead);
    if (node)
        node->value = *aItem;
}
}   // namespace ns_QueueWithOverflow_TESBoundObject_64_Push

// @f4 0x140d33ac0  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_Push_BSPointerHandle_TESObjectREFR {
// One pool slot.  src: reasoned name
struct Slot
{
    uint32_t iBits;  // 0x00
};

// A pool of slots.  src: reasoned name
struct SlotPool
{
    uint8_t m_auUnk000[0x10];
};

// The queue the slots are pushed onto.  src: reasoned name
struct SlotQueue
{
    uint8_t m_auUnk000[0x10];
};

// The owner of the pools, the queue and the lock.  src: reasoned name
struct QueueWithOverflow
{
    uint8_t ItemQueue_ObjectA[0x100];
    SlotQueue m_kQueue;      // 0x100
    uint8_t m_auUnk110[0x5f0];
    SlotPool m_kPoolA;       // 0x700
    uint8_t m_auUnk710[0x5f0];
    BSSpinLock OverflowLock;      // 0xd00
    SlotPool m_kPoolB;       // 0xd08
};

extern "C" Slot* BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(SlotPool* pPool);
extern "C" Slot* BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc(SlotPool* pPool);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(SlotQueue* pQueue, Slot* pSlot);
extern "C" void BSSpinLock_Lock(BSSpinLock* pLock, uint32_t uiFlags);

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* pLock)
{
    uint32_t uiOldCount = pLock->lockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        pLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&pLock->lockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&pLock->lockCount);
    }
}

// Pushes a value onto the queue, or stores it into a fresh pool slot.  src: reasoned name
void QueueWithOverflow_Push_BSPointerHandle_TESObjectREFR(QueueWithOverflow* pOwner, const layout::BSPointerHandle_TESObjectREFR* aItem)
{
    Slot* pSlot = BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(&pOwner->m_kPoolA);
    if (pSlot != NULL)
    {
        pSlot->iBits = aItem->iBits;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(&pOwner->m_kQueue, pSlot);
        return;
    }

    BSSpinLock* pLock = &pOwner->OverflowLock;
    BSSpinLock_Lock(pLock, 0);
    Slot* pOther = BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc(&pOwner->m_kPoolB);
    if (pOther != NULL)
        pOther->iBits = aItem->iBits;
    if (pLock != NULL)
        Unlock(pLock);
}
}   // namespace ns_QueueWithOverflow_Push_BSPointerHandle_TESObjectREFR

// @f4 0x140d33c20  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_Push_BSAnimationGraphManager {
extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSAnimationGraphManager(void* self, void* a);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t a);
extern "C" void* BSTObjectArena_Reserve_BSAnimationGraphManager(void* self);

struct QueueWithOverflow {
    uint8_t unk00[0xe00];
    BSSpinLock OverflowLock;
    uint8_t unk_e08[8];
};

extern "C" void QueueWithOverflow_Push_BSAnimationGraphManager(QueueWithOverflow* self, layout::BSTSmartPointer_BSAnimationGraphManager* aItem)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSAnimationGraphManager(self, aItem)) {
        return;
    }
    BSSpinLock* lock = &self->OverflowLock;
    BSSpinLock_Lock(lock, 0);
    void* slot = BSTObjectArena_Reserve_BSAnimationGraphManager(&self->unk_e08);
    if (slot != nullptr) {
        *static_cast<void**>(slot) = aItem->pPtr;
        void* obj = aItem->pPtr;
        if (obj != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(obj)->refCount);
        }
    }
    if (lock != nullptr) {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, static_cast<long>(next), static_cast<long>(count));
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_QueueWithOverflow_Push_BSAnimationGraphManager

// @f4 0x140d33cb0  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_Push_BipedAnim {
// QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>::Push  // src: PDB 1.10.155

struct BSTSmartPointer_BipedAnim  // src: PDB 1.10.155
{
    long* pPtr;
};

struct LocklessItemQueue  // src: PDB 1.10.155
{
    char pad00[0x200];
    char Queued[0x600];  // +0x200 (absolute 0x200)
    char Free[0x600];    // +0x800 (absolute 0x800)
};

struct QueueWithOverflow  // src: PDB 1.10.155
{
    LocklessItemQueue ItemQueue;  // 0x000
    BSSpinLock OverflowLock;      // 0xe00
    char OverflowA[8];            // 0xe08
    void Push(const BSTSmartPointer_BipedAnim* apItem);
};

extern "C" BSTSmartPointer_BipedAnim* BSTLocklessQueue_PtrMultiProdCons_Next_BipedAnim(void* apFree);
extern "C" void BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList(BSTSmartPointer_BipedAnim* apDest, const BSTSmartPointer_BipedAnim* apItem);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BipedAnim(void* apQueued, BSTSmartPointer_BipedAnim* apItem);
extern "C" void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);  // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" BSTSmartPointer_BipedAnim* BSTObjectArena_Reserve_BipedAnim(void* apArena);

void QueueWithOverflow::Push(const BSTSmartPointer_BipedAnim* aItem)
{
    BSTSmartPointer_BipedAnim* slot = BSTLocklessQueue_PtrMultiProdCons_Next_BipedAnim(&ItemQueue.Free);
    if (slot != nullptr)
    {
        BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList(slot, aItem);
        BSTLocklessQueue_PtrMultiProdCons_Add_BipedAnim(&ItemQueue.Queued, slot);
        return;
    }

    BSSpinLock* lock = &OverflowLock;
    BSSpinLock_Lock(lock, nullptr);

    BSTSmartPointer_BipedAnim* overflow = BSTObjectArena_Reserve_BipedAnim(&OverflowA);
    if (overflow != nullptr)
    {
        overflow->pPtr = aItem->pPtr;
        if (aItem->pPtr != nullptr)
            _InterlockedIncrement(aItem->pPtr);
    }

    if (lock != nullptr)
    {
        long lockCount = lock->lockCount;
        long decremented = lockCount - 1;
        if (decremented == 0)
        {
            lock->owningThread = decremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, decremented, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_QueueWithOverflow_Push_BipedAnim

// @f4 0x140d33d80  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_Push {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct BSCloneReserver {
    char unknown000[8];
    volatile long m_uiRefCount;
};

// A counted pointer.  src: reasoned name
struct NiPointer_BSCloneReserver {
    BSCloneReserver* m_pObject;
    static BSCloneReserver* Acquire(BSCloneReserver* o)
    {
        if (o)
            _InterlockedIncrement(&o->m_uiRefCount);
        return o;
    }
    NiPointer_BSCloneReserver(const NiPointer_BSCloneReserver& other) : m_pObject(other.m_pObject)
    {
        m_pObject = Acquire(other.m_pObject);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct QueueWithOverflow_NiPointer_BSCloneReserver_64 {
    char unknown000[0xe00];
    BSSpinLock OverflowLock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSCloneReserver(QueueWithOverflow_NiPointer_BSCloneReserver_64* queue) throw();
NiPointer_BSCloneReserver* BSTObjectArena_Reserve_BSCloneReserver(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_NiPointer_BSCloneReserver_64_Push(QueueWithOverflow_NiPointer_BSCloneReserver_64* queue, const NiPointer_BSCloneReserver* aItem)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSCloneReserver(queue))
        return;
    AutoLock guard(&queue->OverflowLock);
    NiPointer_BSCloneReserver* slot = BSTObjectArena_Reserve_BSCloneReserver(&queue->pool);
    if (slot)
        new (slot) NiPointer_BSCloneReserver(*aItem);
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_Push

// @f4 0x140d33e20  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_Push {
struct BSTempEffect
{
    const void* dispatch;
    volatile long m_uiRefCount;
};

struct ObserverPointer
{
    BSTempEffect* m_pObject;

    ObserverPointer(const ObserverPointer& source) : m_pObject(source.m_pObject)
    {
        BSTempEffect* retained = source.m_pObject;
        if (retained)
            _InterlockedIncrement(&retained->m_uiRefCount);
        m_pObject = retained;
    }
};

struct ObserverArray;
struct ObserverRegistry
{
    unsigned char ItemQueue[0x680];
    BSSpinLock OverflowLock;
    void* observerArrayStorage;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_16(ObserverRegistry* registry, const ObserverPointer& observer);
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
ObserverPointer* BSTObjectArena_Reserve_BSTempEffect(ObserverArray* array);

void QueueWithOverflow_NiPointer_BSTempEffect_16_Push(ObserverRegistry* registry, const ObserverPointer& aItem)
{
    if (!BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_16(registry, aItem))
    {
        BSSpinLock* lock = &registry->OverflowLock;
        BSSpinLock_Lock(lock, 0);
        ObserverArray* array = reinterpret_cast<ObserverArray*>(&registry->observerArrayStorage);
        ObserverPointer* added = BSTObjectArena_Reserve_BSTempEffect(array);
        if (added)
        {
            added->ObserverPointer::ObserverPointer(aItem);
        }

        if (lock)
        {
            long* lockCount = (long*)&lock->lockCount;
            const long count = lock->lockCount;
            const long remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement(lockCount);
            }
        }
    }
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_Push

// @f4 0x140d33ec0  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_Push {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct BSTempEffect {
    char unknown000[0x8];
    volatile long m_uiRefCount;
};

// A counted pointer.  src: reasoned name
struct NiPointer_BSTempEffect {
    BSTempEffect* m_pObject;
    static BSTempEffect* Acquire(BSTempEffect* o)
    {
        if (o)
            _InterlockedIncrement(&o->m_uiRefCount);
        return o;
    }
    NiPointer_BSTempEffect(const NiPointer_BSTempEffect& other) : m_pObject(other.m_pObject)
    {
        m_pObject = Acquire(other.m_pObject);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct QueueWithOverflow_NiPointer_BSTempEffect_2048 {
    char unknown000[0x14400];
    BSSpinLock OverflowLock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_4096(QueueWithOverflow_NiPointer_BSTempEffect_2048* queue) throw();
NiPointer_BSTempEffect* BSTObjectArena_Reserve_BSTempEffect(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(QueueWithOverflow_NiPointer_BSTempEffect_2048* queue, const NiPointer_BSTempEffect* aItem)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_4096(queue))
        return;
    AutoLock guard(&queue->OverflowLock);
    NiPointer_BSTempEffect* slot = BSTObjectArena_Reserve_BSTempEffect(&queue->pool);
    if (slot)
        new (slot) NiPointer_BSTempEffect(*aItem);
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_Push

// @f4 0x140d33f60  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_Push {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct NiAVObject {
    char unknown000[0x8];
    volatile long m_uiRefCount;
};

// A counted pointer.  src: reasoned name
struct NiPointer_NiAVObject {
    NiAVObject* m_pObject;
    static NiAVObject* Acquire(NiAVObject* o)
    {
        if (o)
            _InterlockedIncrement(&o->m_uiRefCount);
        return o;
    }
    NiPointer_NiAVObject(const NiPointer_NiAVObject& other) : m_pObject(other.m_pObject)
    {
        m_pObject = Acquire(other.m_pObject);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct QueueWithOverflow_NiPointer_NiAVObject_64 {
    char unknown000[0xe00];
    BSSpinLock OverflowLock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiAVObject(QueueWithOverflow_NiPointer_NiAVObject_64* queue) throw();
NiPointer_NiAVObject* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_NiPointer_NiAVObject_64_Push(QueueWithOverflow_NiPointer_NiAVObject_64* queue, const NiPointer_NiAVObject* aItem)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiAVObject(queue))
        return;
    AutoLock guard(&queue->OverflowLock);
    NiPointer_NiAVObject* slot = BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve(&queue->pool);
    if (slot)
        new (slot) NiPointer_NiAVObject(*aItem);
}
}   // namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_Push

// @f4 0x140d34000  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_Push {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct QueuedFile {
    char unknown000[0x30];
    volatile long iRefCount;
};

// A counted pointer.  src: reasoned name
struct NiPointer_QueuedFile {
    QueuedFile* m_pObject;
    static QueuedFile* Acquire(QueuedFile* o)
    {
        if (o)
            _InterlockedIncrement(&o->iRefCount);
        return o;
    }
    NiPointer_QueuedFile(const NiPointer_QueuedFile& other) : m_pObject(other.m_pObject)
    {
        m_pObject = Acquire(other.m_pObject);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct QueueWithOverflow_NiPointer_QueuedFile_64 {
    char unknown000[0xe00];
    BSSpinLock OverflowLock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_QueuedFile(QueueWithOverflow_NiPointer_QueuedFile_64* queue) throw();
NiPointer_QueuedFile* BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_NiPointer_QueuedFile_64_Push(QueueWithOverflow_NiPointer_QueuedFile_64* queue, const NiPointer_QueuedFile* aItem)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_QueuedFile(queue))
        return;
    AutoLock guard(&queue->OverflowLock);
    NiPointer_QueuedFile* slot = BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve(&queue->pool);
    if (slot)
        new (slot) NiPointer_QueuedFile(*aItem);
}
}   // namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_Push

// @f4 0x140d34630  bssystem/IDeferredDeleter.h:603
// Reports the fixed block size of 64 bytes.
int CleanupQueue_QueueSize_Actor3DQueuePolicy()
{
    return 0x40;
}

// @f4 0x140d34640  bssystem/IDeferredDeleter.h:603
// Reports the fixed block size of 64 bytes.
int CleanupQueue_QueueSize_AnimationQueuePolicy()
{
    return 0x40;
}

// @f4 0x140d34650  bssystem/IDeferredDeleter.h:603
// Reports the fixed block size of 64 bytes.
int CleanupQueue_QueueSize_BaseObjectQueuePolicy()
{
    return 0x40;
}

// @f4 0x140d34660  bssystem/IDeferredDeleter.h:603
// src: reasoned — constant 0x40
int CleanupQueue_QueueSize_BipedAnimQueuePolicy()
{
    return 0x40;
}

// @f4 0x140d34670  bssystem/IDeferredDeleter.h:603
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_CloneReserverQueuePolicy()
{
    return 0x40;
}

// @f4 0x140d34680  bssystem/IDeferredDeleter.h:603
// Reports the fixed element size of 4 bytes.
int CleanupQueue_QueueSize_MovieResourceQueuePolicy()
{
    return 4;
}

// @f4 0x140d34690  bssystem/IDeferredDeleter.h:603
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_MuzzleFlashQueuePolicy()
{
    return 0x20;
}

// @f4 0x140d346a0  bssystem/IDeferredDeleter.h:603
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_QueuedFileQueuePolicy()
{
    return 0x40;
}

// @f4 0x140d346b0  bssystem/IDeferredDeleter.h:603
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int CleanupQueue_QueueSize_ReferenceQueuePolicy()
{
    return 0x840;
}

// @f4 0x140d346c0  bssystem/IDeferredDeleter.h:603
// Returns the fixed value 0x810; what the value means is not known yet.
int CleanupQueue_QueueSize_TempEffectQueuePolicy()
{
    return 0x810;
}

// @f4 0x140d346d0  bssystem/IDeferredDeleter.h:418
// Returns zero.
int DoNothingProcessPolicy_Actor3DQueuePolicy_QueueSize() { return 0; }

// @f4 0x140d346e0  bssystem/IDeferredDeleter.h:418
// Returns zero.
int DoNothingProcessPolicy_AnimationQueuePolicy_QueueSize() { return 0; }

// @f4 0x140d346f0  bssystem/IDeferredDeleter.h:418
// Returns zero.
int DoNothingProcessPolicy_BaseObjectQueuePolicy_QueueSize() { return 0; }

// @f4 0x140d34700  bssystem/IDeferredDeleter.h:418
// Returns zero.
int DoNothingProcessPolicy_BipedAnimQueuePolicy_QueueSize() { return 0; }

// @f4 0x140d34710  bssystem/IDeferredDeleter.h:418
// Returns zero.
int DoNothingProcessPolicy_CloneReserverQueuePolicy_QueueSize() { return 0; }

// @f4 0x140d34720  bssystem/IDeferredDeleter.h:418
// Returns zero.
int DoNothingProcessPolicy_MovieResourceQueuePolicy_QueueSize() { return 0; }

// @f4 0x140d34730  bssystem/IDeferredDeleter.h:418
// Returns zero.
int DoNothingProcessPolicy_MuzzleFlashQueuePolicy_QueueSize() { return 0; }

// @f4 0x140d34740  bssystem/IDeferredDeleter.h:418
// Returns zero.
int DoNothingProcessPolicy_QueuedFileQueuePolicy_QueueSize() { return 0; }

// @f4 0x140d34750  game/misc/DeferredDeleter.cpp:94
// Returns the fixed size 0x800.
int ProcessQueuePolicyBase_ReferenceQueuePolicy_QueueSize()
{
    return 0x800;
}

// @f4 0x140d34760  game/misc/DeferredDeleter.cpp:94
// Returns the fixed size 0x800.
int ProcessQueuePolicyBase_TempEffectQueuePolicy_QueueSize()
{
    return 0x800;
}

// @f4 0x140d34770  bscore/bstevent.h:131
namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_DeferredDeleter_QueueStatusEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_DeferredDeleter_QueueStatusEvent_RegisterSink(BSTEventSource_DeferredDeleter_QueueStatusEvent* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_RegisterSink

// @f4 0x140d34940  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_DeferredDeleter {
void BSTArray_RemoveFast_DeferredDeleter(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_DeferredDeleter

// @f4 0x140d349a0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_RemoveHeadPage {
struct Node
{
    uint8_t unknown000[0x800];
    Node* unknown800;
};

struct Object
{
    Node* unknown000;
    Object* unknown008;
    Node* unknown010;
    Node* unknown018;
    Node* unknown020;
    Node* unknown028;
};

void BSTObjectArenaHeapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_RemoveHeadPage(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown000;
    Node* pnext = node->unknown800;
    if (node == object->unknown010)
    {
        object->unknown008 = object;
        object->unknown020 = NULL;
        object->unknown028 = NULL;
        object->unknown010 = NULL;
    }
    else
    {
        object->unknown028 = pnext;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaHeapAlloc_Deallocate(object, node);
        object->unknown000 = pnext;
    }
    else
    {
        Node* previous = object->unknown018;
        node->unknown800 = previous;
        Node* current = object->unknown000;
        object->unknown000 = pnext;
        object->unknown018 = current;
    }
}
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_RemoveHeadPage

// @f4 0x140d34a20  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_RemoveHeadPage {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256 {
    QueuePage2048* pHead;
    QueuePage2048** ppTail;
    QueuePage2048* pCurr;
    QueuePage2048* pAvail;
    void** pCurrAddPos;
    QueuePage2048* pCurrHeadPos;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256* queue, bool abFreeMemory)
{
    QueuePage2048* page = queue->pHead;
    QueuePage2048* pnext = page->next;
    if (page == queue->pCurr) {
        queue->ppTail = &queue->pHead;
        queue->pCurrAddPos = nullptr;
        queue->pCurrHeadPos = nullptr;
        queue->pCurr = nullptr;
    } else {
        queue->pCurrHeadPos = pnext;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->pHead = pnext;
    } else {
        page->next = queue->pAvail;
        QueuePage2048* recycledPage = queue->pHead;
        queue->pHead = pnext;
        queue->pAvail = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_RemoveHeadPage

// @f4 0x140d34aa0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_RemoveHeadPage {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Page {
    char cBuffer[0x1000];
    BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Page* pNext;
};
struct BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256 {
    BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Page* pHead;
    BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Page** ppTail;
    BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Page* pCurr;
    BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
};
void BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_RemoveHeadPage(BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256* q, bool abFreeMemory) {
    BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Page* h = q->pHead;
    BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Page* pnext = h->pNext;
    if (h == q->pCurr) {
        q->ppTail = &q->pHead;
        q->pCurrAddPos = 0;
        q->pCurrHeadPos = 0;
        q->pCurr = 0;
    } else {
        q->pCurrHeadPos = (char*)pnext;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->pHead = pnext;
    } else {
        h->pNext = q->pAvail;
        q->pAvail = q->pHead;
        q->pHead = pnext;
    }
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_RemoveHeadPage

// @f4 0x140d34b20  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct BSTObjectArena_Page {
    char cBuffer[0x400];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
};
void BSTObjectArena_RemoveHeadPage_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc(BSTObjectArena* q, bool abFreeMemory) {
    BSTObjectArena_Page* h = q->pHead;
    BSTObjectArena_Page* pnext = h->pNext;
    if (h == q->pCurr) {
        q->ppTail = &q->pHead;
        q->pCurrAddPos = 0;
        q->pCurrHeadPos = 0;
        q->pCurr = 0;
    } else {
        q->pCurrHeadPos = (char*)pnext;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->pHead = pnext;
    } else {
        h->pNext = q->pAvail;
        q->pAvail = q->pHead;
        q->pHead = pnext;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc

// @f4 0x140d34ba0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSAnimationGraphManager {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct BSTObjectArena {
    QueuePage2048* pHead;
    QueuePage2048** ppTail;
    QueuePage2048* pCurr;
    QueuePage2048* pAvail;
    void** pCurrAddPos;
    QueuePage2048* pCurrHeadPos;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(BSTObjectArena* queue, bool abFreeMemory)
{
    QueuePage2048* page = queue->pHead;
    QueuePage2048* pnext = page->next;
    if (page == queue->pCurr) {
        queue->ppTail = &queue->pHead;
        queue->pCurrAddPos = nullptr;
        queue->pCurrHeadPos = nullptr;
        queue->pCurr = nullptr;
    } else {
        queue->pCurrHeadPos = pnext;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->pHead = pnext;
    } else {
        page->next = queue->pAvail;
        QueuePage2048* recycledPage = queue->pHead;
        queue->pHead = pnext;
        queue->pAvail = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSAnimationGraphManager

// @f4 0x140d34c20  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BipedAnim {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct BSTObjectArena {
    QueuePage2048* pHead;
    QueuePage2048** ppTail;
    QueuePage2048* pCurr;
    QueuePage2048* pAvail;
    void** pCurrAddPos;
    QueuePage2048* pCurrHeadPos;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(BSTObjectArena* queue, bool abFreeMemory)
{
    QueuePage2048* page = queue->pHead;
    QueuePage2048* pnext = page->next;
    if (page == queue->pCurr) {
        queue->ppTail = &queue->pHead;
        queue->pCurrAddPos = nullptr;
        queue->pCurrHeadPos = nullptr;
        queue->pCurr = nullptr;
    } else {
        queue->pCurrHeadPos = pnext;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->pHead = pnext;
    } else {
        page->next = queue->pAvail;
        QueuePage2048* recycledPage = queue->pHead;
        queue->pHead = pnext;
        queue->pAvail = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BipedAnim

// @f4 0x140d34ca0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSCloneReserver {
// BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage  // src: PDB 1.10.155

void BSTObjectArenaHeapAlloc_Deallocate(__int64, __int64);  // BSTObjectArenaHeapAlloc::Deallocate

struct BSTObjectArenaHeapAlloc
{
    void BSTObjectArenaHeapAlloc_Deallocate(void* page);
};

// Arena of 256 NiPointer<BSCloneReserver> objects per page; the page links its next page after the buffer.
struct BSTObjectArena : public BSTObjectArenaHeapAlloc
{
    struct Page
    {
        char cBuffer[0x800];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void RemoveHeadPage(bool abFreeMemory);
};

void BSTObjectArena::RemoveHeadPage(bool abFreeMemory)
{
    Page* pHead = this->pHead;
    Page* pnext = pHead->pNext;
    if (pHead == this->pCurr)
    {
        this->ppTail = (Page**)this;
        this->pCurrAddPos = nullptr;
        this->pCurrHeadPos = nullptr;
        this->pCurr = nullptr;
    }
    else
    {
        this->pCurrHeadPos = (char*)pnext;
    }
    if (abFreeMemory)
    {
        this->BSTObjectArenaHeapAlloc_Deallocate(pHead);
        this->pHead = pnext;
    }
    else
    {
        pHead->pNext = this->pAvail;
        Page* oldHead = this->pHead;
        this->pHead = pnext;
        this->pAvail = oldHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSCloneReserver

// @f4 0x140d34d20  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTempEffect {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct BSTObjectArena {
    QueuePage2048* pHead;
    QueuePage2048** ppTail;
    QueuePage2048* pCurr;
    QueuePage2048* pAvail;
    void** pCurrAddPos;
    QueuePage2048* pCurrHeadPos;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(BSTObjectArena* queue, bool abFreeMemory)
{
    QueuePage2048* page = queue->pHead;
    QueuePage2048* pnext = page->next;
    if (page == queue->pCurr) {
        queue->ppTail = &queue->pHead;
        queue->pCurrAddPos = nullptr;
        queue->pCurrHeadPos = nullptr;
        queue->pCurr = nullptr;
    } else {
        queue->pCurrHeadPos = pnext;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->pHead = pnext;
    } else {
        page->next = queue->pAvail;
        QueuePage2048* recycledPage = queue->pHead;
        queue->pHead = pnext;
        queue->pAvail = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTempEffect

// @f4 0x140d34da0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiAVObject_256 {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256 {
    QueuePage2048* pHead;
    QueuePage2048** ppTail;
    QueuePage2048* pCurr;
    QueuePage2048* pAvail;
    void** pCurrAddPos;
    QueuePage2048* pCurrHeadPos;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256* queue, bool abFreeMemory)
{
    QueuePage2048* page = queue->pHead;
    QueuePage2048* pnext = page->next;
    if (page == queue->pCurr) {
        queue->ppTail = &queue->pHead;
        queue->pCurrAddPos = nullptr;
        queue->pCurrHeadPos = nullptr;
        queue->pCurr = nullptr;
    } else {
        queue->pCurrHeadPos = pnext;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->pHead = pnext;
    } else {
        page->next = queue->pAvail;
        QueuePage2048* recycledPage = queue->pHead;
        queue->pHead = pnext;
        queue->pAvail = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiAVObject_256

// @f4 0x140d34e20  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_QueuedFile {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256 {
    QueuePage2048* pHead;
    QueuePage2048** ppTail;
    QueuePage2048* pCurr;
    QueuePage2048* pAvail;
    void** pCurrAddPos;
    QueuePage2048* pCurrHeadPos;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256* queue, bool abFreeMemory)
{
    QueuePage2048* page = queue->pHead;
    QueuePage2048* pnext = page->next;
    if (page == queue->pCurr) {
        queue->ppTail = &queue->pHead;
        queue->pCurrAddPos = nullptr;
        queue->pCurrHeadPos = nullptr;
        queue->pCurr = nullptr;
    } else {
        queue->pCurrHeadPos = pnext;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->pHead = pnext;
    } else {
        page->next = queue->pAvail;
        QueuePage2048* recycledPage = queue->pHead;
        queue->pHead = pnext;
        queue->pAvail = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_QueuedFile

// @f4 0x140d34ea0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x800];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena_TESBoundObject_ptr_BSTObjectArenaHeapAlloc_256 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve(BSTObjectArena_TESBoundObject_ptr_BSTObjectArenaHeapAlloc_256* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x800) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x140d34f30  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256_Page {
    char cBuffer[0x800];
    BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256_Page* pNext;
};
struct BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256 {
    BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256_Page* pHead;
    BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256_Page** ppTail;
    BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256_Page* pCurr;
    BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Reserve(BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256* q) {
    BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x800) {
        BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_MuzzleFlash_ptr_BSTObjectArenaHeapAlloc_256_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x140d34fc0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Reserve {
struct Page;
struct BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256   // the members used here
{
    char pad00[0x8];
    Page** ppTail;   // 0x08
    Page* pCurr;   // 0x10
    Page* pAvail;   // 0x18
    char* pCurrAddPos;   // 0x20
    char* pCurrHeadPos;   // 0x28
    unsigned int Size;   // 0x30
};

extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Reserve(BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256* pool)
{
    Page* cur_blk = pool->pCurr;
    if (!cur_blk || reinterpret_cast<uint8_t*>(pool->pCurrAddPos) == reinterpret_cast<uint8_t*>(cur_blk) + 4096) {
        uint8_t* blk = reinterpret_cast<uint8_t*>(pool->pAvail);
        if (blk) {
            pool->pAvail = reinterpret_cast<Page*>(*reinterpret_cast<uint8_t**>(blk + 4096));
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 4104);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 4096) = nullptr;
            *reinterpret_cast<uint8_t**>(pool->ppTail) = blk;
            pool->ppTail = reinterpret_cast<Page**>(blk + 4096);
        }
        pool->pCurr = reinterpret_cast<Page*>(blk);
        pool->pCurrAddPos = reinterpret_cast<char*>(blk);
        if (!pool->pCurrHeadPos) {
            pool->pCurrHeadPos = reinterpret_cast<char*>(blk);
        }
    }
    void* presult = pool->pCurrAddPos;
    ++(pool->Size);
    pool->pCurrAddPos = reinterpret_cast<char*>(static_cast<uint8_t*>(presult) + 16);
    return presult;
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x140d35050  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x400];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x400) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x408);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x4;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc

// @f4 0x140d350e0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSAnimationGraphManager {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x800];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_BSAnimationGraphManager(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x800) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BSAnimationGraphManager

// @f4 0x140d35170  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BipedAnim {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x800];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_BipedAnim(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x800) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BipedAnim

// @f4 0x140d35200  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSCloneReserver {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x800];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_BSCloneReserver(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x800) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BSCloneReserver

// @f4 0x140d35290  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSTempEffect {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x800];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_BSTempEffect(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x800) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BSTempEffect

// @f4 0x140d35320  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x800];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x800) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x140d353b0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x800];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve(BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x800) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x140d35460  bssystem/IDeferredDeleter.h:248
// A loaded Scaleform movie and its id.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct MovieResource {
    MovieResource() : pTextureSet(0), uiQueueFrame(0) {}

    BINKTEXTURESET* pTextureSet;
    uint32_t uiQueueFrame;
};

namespace QueueInternals {
// Empties a queue slot.  src: modding community (Buffout 4 PDB)
template <class T, int N>
struct ClearItem {
    static void Run(T& item);
};

template <>
void ClearItem<MovieResource, 1>::Run(MovieResource& arItem)
{
    arItem = MovieResource();
}
}

// @f4 0x140d354c0  bssystem/IDeferredDeleter.h:248
namespace ns_QueueInternals_ClearItem_Run_BSTSmartPointer {
extern "C" void BipedAnim_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long uiRefCount;
};

extern "C" void QueueInternals_ClearItem_Run_BSTSmartPointer(RefCounted** arItem)
{
    RefCounted* obj = *arItem;
    if (obj == nullptr) {
        return;
    }
    *arItem = nullptr;
    if (_InterlockedDecrement(&obj->uiRefCount) != 0) {
        return;
    }
    BipedAnim_dtor(obj);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
}
}   // namespace ns_QueueInternals_ClearItem_Run_BSTSmartPointer

// @f4 0x140d356a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_DeferredDeleter(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_DeferredDeleter(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_UnregisterSink

// @f4 0x142a9efe0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter

// @f4 0x142a9f010  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DeferredDeleter()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9f020  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DeferredDeleter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DeferredDeleter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DeferredDeleter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DeferredDeleter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DeferredDeleter

// @f4 0x142a9f030  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DeferredDeleter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DeferredDeleter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DeferredDeleter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DeferredDeleter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DeferredDeleter

// @f4 0x142a9f040  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DeferredDeleter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DeferredDeleter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DeferredDeleter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DeferredDeleter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DeferredDeleter

// @f4 0x142a9f050  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DeferredDeleter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DeferredDeleter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DeferredDeleter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DeferredDeleter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DeferredDeleter

// @f4 0x142a9f060  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DeferredDeleter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DeferredDeleter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DeferredDeleter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DeferredDeleter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DeferredDeleter

// @f4 0x142a9f070  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DeferredDeleter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DeferredDeleter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DeferredDeleter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DeferredDeleter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DeferredDeleter

// @f4 0x142a9f080  bscore/bscoremath.h:47
namespace ns_init_DEG_15_DeferredDeleter {
extern float DEG_1_DeferredDeleter;
extern float DEG_15_DeferredDeleter;

void init_DEG_15_DeferredDeleter()
{
	DEG_15_DeferredDeleter = 15.0f * DEG_1_DeferredDeleter;
}
}   // namespace ns_init_DEG_15_DeferredDeleter

// @f4 0x142a9f0a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_DeferredDeleter {
extern float DEG_TO_RAD_DeferredDeleter;
extern float DEG_1_DeferredDeleter;

void init_DEG_1_DeferredDeleter()
{
    DEG_1_DeferredDeleter = DEG_TO_RAD_DeferredDeleter;
}
}   // namespace ns_init_DEG_1_DeferredDeleter

// @f4 0x142a9f0c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DeferredDeleter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DeferredDeleter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DeferredDeleter, 0);
}

// @f4 0x142a9f0d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DeferredDeleter {
extern float fHk2BSScaleSC_DeferredDeleter;
extern float fBS2HkScaleSC_DeferredDeleter;

void init_bhkConvert_fBS2HkScaleSC_DeferredDeleter()
{
    fBS2HkScaleSC_DeferredDeleter = 1.0f / fHk2BSScaleSC_DeferredDeleter;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DeferredDeleter

// @f4 0x142a9f160  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DeferredDeleter {
extern float DEG_15_DeferredDeleter;
extern float fMaxAngleToConsiderForwardC_DeferredDeleter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DeferredDeleter()
{
    fMaxAngleToConsiderForwardC_DeferredDeleter = DEG_15_DeferredDeleter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DeferredDeleter

// @f4 0x142a9f180  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DeferredDeleter {
extern float DEG_1_DeferredDeleter;
extern float fSmallAngleS_DeferredDeleter;

void init_Movement_Constants_fSmallAngleS_DeferredDeleter()
{
    fSmallAngleS_DeferredDeleter = DEG_1_DeferredDeleter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DeferredDeleter

// @f4 0x142a9f1a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DeferredDeleter {
extern float DEG_1_DeferredDeleter;
extern float fSmallAngleSpeedS_DeferredDeleter;

void init_Movement_Constants_fSmallAngleSpeedS_DeferredDeleter()
{
    fSmallAngleSpeedS_DeferredDeleter = DEG_1_DeferredDeleter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DeferredDeleter

// @f4 0x142a9f1c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DeferredDeleter {
extern float fBS2HkScaleSC_DeferredDeleter;
extern float vBS2HkScaleSC_DeferredDeleter;
extern float vBS2HkScaleSC_m128_f32_1_DeferredDeleter;
extern float vBS2HkScaleSC_m128_f32_2_DeferredDeleter;

void init_bhkConvert_vBS2HkScaleSC_DeferredDeleter()
{
	vBS2HkScaleSC_DeferredDeleter = fBS2HkScaleSC_DeferredDeleter;
	vBS2HkScaleSC_m128_f32_1_DeferredDeleter = fBS2HkScaleSC_DeferredDeleter;
	vBS2HkScaleSC_m128_f32_2_DeferredDeleter = fBS2HkScaleSC_DeferredDeleter;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DeferredDeleter

// @f4 0x142a9f1f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DeferredDeleter {
extern float fHk2BSScaleSC_DeferredDeleter;
extern float vHk2BSScaleSC_DeferredDeleter;
extern float vHk2BSScaleSC_m128_f32_1_DeferredDeleter;
extern float vHk2BSScaleSC_m128_f32_2_DeferredDeleter;

void init_bhkConvert_vHk2BSScaleSC_DeferredDeleter()
{
	vHk2BSScaleSC_DeferredDeleter = fHk2BSScaleSC_DeferredDeleter;
	vHk2BSScaleSC_m128_f32_1_DeferredDeleter = fHk2BSScaleSC_DeferredDeleter;
	vHk2BSScaleSC_m128_f32_2_DeferredDeleter = fHk2BSScaleSC_DeferredDeleter;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DeferredDeleter

// @f4 0x142bd95b0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd9610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DeferredDeleter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DeferredDeleter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DeferredDeleter

// @f4 0x142bd9620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DeferredDeleter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DeferredDeleter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DeferredDeleter

// @f4 0x142bd9630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DeferredDeleter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DeferredDeleter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DeferredDeleter

// @f4 0x142bd9640
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DeferredDeleter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DeferredDeleter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DeferredDeleter

// @f4 0x142bd9650
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DeferredDeleter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DeferredDeleter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DeferredDeleter

// @f4 0x142bd9660
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DeferredDeleter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DeferredDeleter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DeferredDeleter
