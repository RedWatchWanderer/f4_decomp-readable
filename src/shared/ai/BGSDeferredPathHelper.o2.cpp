// Functions of shared/ai/BGSDeferredPathHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x14000e120
namespace ns_BSTIntrusiveRBTree_Insert_BGSDeferredPathHelper {
class NiNode;
template <class T> class NiPointer {};
namespace BSModelDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiNode>,
            BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSModelDB::DBTraits> >,
    4096> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_5;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_5);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x14000e120
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BGSDeferredPathHelper

// @f4 0x14000e4d0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDeferredPathHelper {
struct QueueE4 {
    void* slots[0x2000];
    volatile long head;
    uint8_t pad0[0x7c];
    volatile long c;
    uint8_t pad1[0x7c];
    volatile long tail;
};

void* BSTLocklessQueue_PtrMultiProdCons_Next_BGSDeferredPathHelper(QueueE4* self)
{
    long pos = self->head;
    while (pos != self->tail) {
        if (_InterlockedCompareExchange(&self->head, pos + 1, pos) == pos)
            goto got;
        pos = self->head;
    }
    return nullptr;

got:
    void* result = self->slots[(uint32_t)pos & 0x1fff];
    self->slots[(uint32_t)pos & 0x1fff] = nullptr;

    long cc = self->c;
    if (self->slots[(uint32_t)self->c & 0x1fff] == nullptr) {
        for (;;) {
            if (self->c == self->head)
                break;
            if (_InterlockedCompareExchange(&self->c, cc + 1, cc) != cc)
                break;
            cc = self->c;
            if (self->slots[(uint32_t)self->c & 0x1fff] == nullptr)
                continue;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDeferredPathHelper

// @f4 0x14000e590
namespace ns_BSResource_Streamer_PopMatchingEntry_BGSDeferredPathHelper {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t data[3];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_BGSDeferredPathHelper(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BGSDeferredPathHelper(void* streamer, const BSResource::Entry* entry);
void __fastcall BSResource_EntryDBTraits_CArgs_operator_assign_BGSDeferredPathHelper(BSResource::CArgs* dst, const BSResource::CArgs* src);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_BGSDeferredPathHelper(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_BGSDeferredPathHelper(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_BGSDeferredPathHelper(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x10000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x603c0];
    CArgs aArgs[4096];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x14000e590
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule_BGSDeferredPathHelper(this, &pDeadHead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BGSDeferredPathHelper(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            BSResource_EntryDBTraits_CArgs_operator_assign_BGSDeferredPathHelper(&arArgs, &aArgs[static_cast<uint32_t>(pReq - aRequests)]);
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_BGSDeferredPathHelper(pReq);
            }
            BSTIntrusiveRBTree_Remove_BGSDeferredPathHelper(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_BGSDeferredPathHelper(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_BGSDeferredPathHelper

// @f4 0x14000e6f0
namespace ns_BSResource_EntryQueue_Push_BGSDeferredPathHelper {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BGSDeferredPathHelper(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BGSDeferredPathHelper

// @f4 0x14000e820
namespace ns_BSPathManager_QInstance {
extern uint32_t BSPathManager_QInstance_local_static_guard;
extern char BSPathManager_QInstance_instance;
extern char atexit_BSPathManager_QInstance_instance;
void BSPathManager_ctor(void*);
void atexit_atonexit(void*);
char* BSPathManager_QInstance()
{
    char* p = &BSPathManager_QInstance_instance;
    uint32_t v = BSPathManager_QInstance_local_static_guard;
    if (!(v & 1)) {
        BSPathManager_QInstance_local_static_guard = v | 1;
        BSPathManager_ctor(p);
        atexit_atonexit(&atexit_BSPathManager_QInstance_instance);
    }
    return p;
}
}   // namespace ns_BSPathManager_QInstance

// @f4 0x14000ea20
namespace ns_BSTSmartPointerIntrusiveRefCount_BSPathingSolution_Release {
extern int MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
void BSPathingSolution_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSTSmartPointerIntrusiveRefCount_BSPathingSolution_Release(long* rc)
{
    if (!rc) return;
    if (_InterlockedDecrement(rc) == 0) {
        BSPathingSolution_dtor(rc);
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rc, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSPathingSolution_Release

// @f4 0x14000ea70
namespace ns_BSResource_EntryDBBase_Release_BGSDeferredPathHelper {
// BSResource::EntryDBBase<...>::Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDeferredPathHelper(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];         // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88600];
    EntryBucketQueue ReleaseQueue;      // +0x88600

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 511;

    Bucket *bucket = &queue.m_Buckets[a[0] & 511];
    BSResource_EntryQueue_Push_BGSDeferredPathHelper(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_Release_BGSDeferredPathHelper

// @f4 0x14000eac0
namespace ns_BSResource_RHandleType_Release_BGSDeferredPathHelper {
class NiNode;
template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
    };

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry : public EntryBase {
    public:
        Entry* pNext;
        T Data;
        uint32_t UserFlags;
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        static void Release(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_4;

// src: PC_PDB_2019 0x14000eac0
template <>
void BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> >::Release(ModelEntry* apEntry) {
    if (apEntry) {
        BSResource::EntryDB<BSModelDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_4;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_BGSDeferredPathHelper

// @f4 0x14000eb20
namespace ns_BSResource_Streamer_ReleaseRequest_BGSDeferredPathHelper {
// addr: 0x14000eb20
// src: PC_PDB_2019 0x14000eb20
// src: public symbol name, PC_PDB_2019 0x14000eb20

// BSFixedString
struct BSFixedString_14000eb20
{
    const char* pData;

    ~BSFixedString_14000eb20() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct EntryBase_14000eb20;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_14000eb20* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_14000eb20
{
    EntryBase_14000eb20* pHead;
    EntryBase_14000eb20* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_BGSDeferredPathHelper(EntryBase_14000eb20* apEntry) throw();
};

// BSResource::EntryDB for model entries
struct EntryDB_14000eb20
{
    uint8_t pad00000[0x88700];
    EntryQueue_14000eb20 queues[512];
    uint32_t uiQueueIndex;
};

extern EntryDB_14000eb20* BSTSingletonSDMBase_pinstanceS_4;

// BSResource::RHandleType
struct RHandle
{
    EntryBase_14000eb20* pEntry;

    RHandle(EntryBase_14000eb20* apEntry) : pEntry(apEntry) {}

    ~RHandle()
    {
        EntryBase_14000eb20* pOld = pEntry;
        if (pOld)
        {
            EntryDB_14000eb20* pDB = BSTSingletonSDMBase_pinstanceS_4;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_14000eb20*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_BGSDeferredPathHelper(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_14000eb20
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    BSFixedString_14000eb20 name;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_14000eb20
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint8_t pad10[0x28];
    EntryBase_14000eb20* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_14000eb20
{
    StreamRequest_14000eb20* cells[0x2000];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDeferredPathHelper(StreamRequest_14000eb20* apObject) throw();
};

// resource streamer with 4096 request slots
struct Streamer
{
    StreamRequest_14000eb20* pTable[0x2000];
    StreamRequest_14000eb20 objects[0x1000];
    PtrMultiProdCons_14000eb20 freeList;
    PtrMultiProdCons_14000eb20 queue;
    CArgs_14000eb20 cargs[0x1000];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest_BGSDeferredPathHelper(StreamRequest_14000eb20* apReq);
};

void Streamer::BSResource_Streamer_ReleaseRequest_BGSDeferredPathHelper(StreamRequest_14000eb20* apReq)
{
    RHandle kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_14000eb20();

    queue.BSTLocklessQueue_PtrMultiProdCons_Add_BGSDeferredPathHelper(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_BGSDeferredPathHelper

// @f4 0x14000ecd0
namespace ns_BSTIntrusiveRBTree_Remove_BGSDeferredPathHelper {
struct _14000ecd0_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDeferredPathHelper(_14000ecd0_Node** root, _14000ecd0_Node** fixNode, _14000ecd0_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDeferredPathHelper_2(_14000ecd0_Node** root, _14000ecd0_Node** fixNode, _14000ecd0_Node** fixParent);

struct _14000ecd0_Node {
    uint8_t pad_0[0x10];
    _14000ecd0_Node* left;
    _14000ecd0_Node* right;
    _14000ecd0_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode(_14000ecd0_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _14000ecd0_Node** rootPtr = z->root;
    _14000ecd0_Node* leftNode = z->left;
    _14000ecd0_Node* y = z;
    _14000ecd0_Node* fixNode;
    _14000ecd0_Node* fixParent;
    _14000ecd0_Node* fn;
    _14000ecd0_Node* fp;
    _14000ecd0_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_14000ecd0_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_14000ecd0_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _14000ecd0_Node* zParent = (_14000ecd0_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDeferredPathHelper(rootPtr, &fixNode, &fixParent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDeferredPathHelper_2(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_BGSDeferredPathHelper

// @f4 0x14000eea0
namespace ns_BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending(const Entry* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x18];
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BGSDeferredPathHelper(void* streamer, const BSResource::Entry* entry);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_BGSDeferredPathHelper(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_BGSDeferredPathHelper(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ScheduleRequest_BGSDeferredPathHelper(void* streamer, BSResource::StreamRequest* req);
BSResource::StreamRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_BGSDeferredPathHelper(void* queue);
void __fastcall BSResource_Streamer_TableInsert_BGSDeferredPathHelper(void* streamer, BSResource::StreamRequest* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_BGSDeferredPathHelper(void* streamer, BSResource::StreamRequest*& deadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad0[0x50000];
    uint8_t kQueue[0x38400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pCurrent;

    void RescheduleEntry(Entry* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x14000eea0
void Streamer::RescheduleEntry(Entry* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest* pDeadHead = 0;
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BGSDeferredPathHelper(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_BGSDeferredPathHelper(pReq);
                }
                BSTIntrusiveRBTree_Remove_BGSDeferredPathHelper(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_BGSDeferredPathHelper(this, pReq);
            }
        } else {
            for (StreamRequest* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDeferredPathHelper(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDeferredPathHelper(kQueue)) {
                _mm_mfence();
                if (IsPending(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_BGSDeferredPathHelper(this, pQReq);
                    BSResource_Streamer_TableInsert_BGSDeferredPathHelper(this, pQReq);
                    continue;
                }
                StreamRequest* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_BGSDeferredPathHelper(this, pDeadHead);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper
