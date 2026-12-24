// Functions of shared/tesforms/character/TESQuestTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1405fad80
namespace ns_TESQuestTarget_dtor {
// src: PDB 1.10.155  TESQuestTarget::~TESQuestTarget

class TESCondition {
public:
    ~TESCondition();
    uint64_t subject;
    uint64_t flags;
    uint64_t extra;
};

namespace BSContainer {

enum ForEachResult { ForEachResult_Continue, ForEachResult_Stop };

template <class T>
struct ArrayElementDeleter {};

}  // namespace BSContainer

void BSTArrayBase_dtor(void* obj);  // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* obj);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T, class Alloc>
class BSTArray {
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

    void clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    ~BSTArray() {
        clear();
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    Alloc allocator;
    BSTArrayBase base;
};

class TESQuestTarget {
public:
    struct REF_DATA {
        uint64_t a;
        uint64_t b;
    };

    ~TESQuestTarget();

    void* head;
    TESCondition condition;
    BSTArray<REF_DATA*, BSTArrayHeapAllocator> refs;
};

TESQuestTarget::~TESQuestTarget() {
    BSContainer::ArrayElementDeleter<TESQuestTarget::REF_DATA> deleter;
    this->refs.ForEach(deleter);
    this->refs.clear();
}
}   // namespace ns_TESQuestTarget_dtor

// @f4 0x1405fb980
namespace ns_CheckForDeferredBuildResults {
template<class T> struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    long uiRefCount;   // PDB: unsigned int; long for the _Interlocked intrinsics
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
};

class BSPathingSolution : public BSIntrusiveRefCounted {
};
extern void BSPathingSolution_dtor(BSPathingSolution *);   // BSPathingSolution destructor body (not in the PDB mapping)

class TeleportPath {
public:
    char pathData[0x50];
    TeleportPath &operator=(const TeleportPath &aPath);
};

// The request the quest target queued: the listing copies its TeleportPath from +0x140, past the 0x140-byte
// BSPathingRequest base.
class QuestPathingRequest : public BSPathingRequest {
public:
    char requestData[0x130];
    TeleportPath Path;   // 0x140
};

template<class T, template<class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template<> class BSTSmartPointer<BSPathingRequest> {
public:
    BSPathingRequest *pPtr;
    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer() {
        BSPathingRequest *request = pPtr;
        if (request && _InterlockedDecrement(&request->uiRefCount) == 0)
            delete request;
    }
    BSTSmartPointer &operator=(BSPathingRequest *apPtr) {
        if (pPtr != apPtr) {
            BSPathingRequest *old = pPtr;
            pPtr = apPtr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                delete old;
        }
        return *this;
    }
    BSPathingRequest *get() const { return pPtr; }
};

template<> class BSTSmartPointer<BSPathingSolution> {
public:
    BSPathingSolution *pPtr;
    ~BSTSmartPointer() {
        BSPathingSolution *solution = pPtr;
        if (solution && _InterlockedDecrement(&solution->uiRefCount) == 0) {
            BSPathingSolution_dtor(solution);
            MemoryManager::Instance().Deallocate(solution, false);
        }
    }
    BSTSmartPointer &operator=(BSPathingSolution *apPtr) {
        if (pPtr != apPtr) {
            BSPathingSolution *old = pPtr;
            pPtr = apPtr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                BSPathingSolution_dtor(old);
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
        return *this;
    }
};

class BSActorPathingMessage {
public:
    unsigned int eType;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    BSActorPathingMessage();
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
public:
    bool TryPop(BSActorPathingMessage &arMessage);
};
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *self, unsigned int arg0);  // BSActorPathingMessageQueue::`scalar deleting destructor'

template<> class BSTSmartPointer<BSActorPathingMessageQueue> {
public:
    BSActorPathingMessageQueue *pPtr;
    BSTSmartPointer &operator=(BSActorPathingMessageQueue *apPtr) {
        if (pPtr != apPtr) {
            BSActorPathingMessageQueue *old = pPtr;
            pPtr = apPtr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                BSActorPathingMessageQueue_scalar_deleting_dtor(old, 1);
        }
        return *this;
    }
    BSActorPathingMessageQueue *operator->() const { return pPtr; }
    operator BSActorPathingMessageQueue *() const { return pPtr; }
};

class TESQuestTarget {
public:
    struct REF_DATA {
        TeleportPath _TeleportPath;   // 0x0
        unsigned int hReference;   // 0x50
        BSTSmartPointer<BSActorPathingMessageQueue> spPathMessageQueue;   // 0x58
        bool bForceRebuildQueued;   // 0x60
    };
};

namespace {

// src: PC_PDB_2019 0x1405fb980
bool CheckForDeferredBuildResults(TESQuestTarget::REF_DATA *apRefData)
{
    bool bResult = false;
    if (apRefData && apRefData->spPathMessageQueue) {
        BSActorPathingMessage resultMsg;
        if (apRefData->spPathMessageQueue->TryPop(resultMsg)) {
            // The listing holds its own reference to the request (lock inc into rbx) while it copies the path.
            BSTSmartPointer<BSPathingRequest> spRequest(resultMsg.spRequest);
            if (resultMsg.eType == 0)
                apRefData->_TeleportPath = static_cast<QuestPathingRequest *>(spRequest.get())->Path;
            resultMsg.spRequest = 0;
            resultMsg.spSolution = 0;
            spRequest = 0;
            apRefData->spPathMessageQueue = 0;
            bResult = true;
        }
    }
    return bResult;
}

}  // namespace
}   // namespace ns_CheckForDeferredBuildResults

// @f4 0x1405fc320
namespace ns_BSTArray_ConditionalRemove_lambda_8420aa5d_bool {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (TESQuestTarget::REF_DATA)
class TESQuestTarget
{
public:
    struct REF_DATA;
};

// The lambda in TESQuestTarget.cpp that handles each target reference; its body is not inlined.
class lambda_8420aa5de5113fd768680bc6d98bfd44
{
public:
    BSContainer::ForEachResult operator()(TESQuestTarget::REF_DATA* apData, bool& rbRemove) const { return lambda_8420aa5d_operator_call(apData, rbRemove); }

    // The lambda's body (its call operator).
    BSContainer::ForEachResult lambda_8420aa5d_operator_call(TESQuestTarget::REF_DATA* apData, bool& rbRemove) const;

    char cCaptures[0x8];
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1405fc320
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        T kItem = *it;
        bool bRemove = false;
        eResult = aFunctor(kItem, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<TESQuestTarget::REF_DATA*>::ConditionalRemove<lambda_8420aa5de5113fd768680bc6d98bfd44>(
    const lambda_8420aa5de5113fd768680bc6d98bfd44& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_8420aa5d_bool

// @f4 0x1405fc520
namespace ns_BSTArray_ForEach_BSContainer_ArrayElementDeleter_TESQuestTarget_REF_DATA {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

class BSActorPathingMessageQueue;

// BSActorPathingMessageQueue's scalar deleting destructor (bound in the shared symbol map)
void* BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* apQueue, unsigned int auiFlags);

// src: PC_PDB_2019 (class name).  Reasoned layout: the reference count comes first.
class BSActorPathingMessageQueue {
public:
    volatile long iRefCount;
};

// src: PC_PDB_2019 (class name and destructor)
class TeleportPath {
public:
    ~TeleportPath();

    uint8_t unk00[0x58];
};

class TESQuestTarget {
public:
    // One reference a quest target points at, with its pathing.  src: PC_PDB_2019 (class name).  Reasoned field.
    struct REF_DATA : public TeleportPath {
        ~REF_DATA()
        {
            BSActorPathingMessageQueue* pQueue = pMessageQueue;
            if (pQueue) {
                if (_InterlockedDecrement(&pQueue->iRefCount) == 0) {
                    BSActorPathingMessageQueue_scalar_deleting_dtor(pQueue, 1);
                }
            }
        }

        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        BSActorPathingMessageQueue* pMessageQueue;
    };
};

// src: PC_PDB_2019 0x1405fc520
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto&& current = begin();
    auto&& last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>::ForEach(BSContainer::ArrayElementDeleter<TESQuestTarget::REF_DATA>&);
}   // namespace ns_BSTArray_ForEach_BSContainer_ArrayElementDeleter_TESQuestTarget_REF_DATA
