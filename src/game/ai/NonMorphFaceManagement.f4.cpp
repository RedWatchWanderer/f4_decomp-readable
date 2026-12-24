// Functions of game/ai/NonMorphFaceManagement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1409c4890
namespace ns_RetrieveInternalHandle_u_int {
extern char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

namespace BSStringPool { struct Entry; }

class BSFixedString
{
public:
    BSFixedString();

private:
    BSStringPool::Entry* pData;
};

namespace
{
    struct NMFM_InternalInstanceData
    {
        NMFM_InternalInstanceData* next;
        uint64_t uiUnknown08; // meaning unknown
        uint32_t* channelValues;
        BSFixedString* channelNames;
        uint64_t uiUnknown20; // meaning unknown
        int32_t uiUnknown28; // meaning unknown
        uint16_t uiUnknown2C; // meaning unknown
        unsigned int numChannels;

        NMFM_InternalInstanceData()
            : next(0), uiUnknown08(0), uiUnknown20(0), uiUnknown28(-1), uiUnknown2C(0)
        {}

    };
}

extern BSSpinLock ProtectInternalDataLock_3;                   // ProtectInternalDataLock
extern NMFM_InternalInstanceData* pFreeList_2;   // pFreeList
extern NMFM_InternalInstanceData* pUpdateList_2;   // pUpdateList

namespace
{
// src: PC_PDB_2019 0x1409c4890
NMFM_InternalInstanceData* RetrieveInternalHandle(unsigned int auiNumChannels)
{
    BSAutoLock<BSSpinLock> guard(ProtectInternalDataLock_3);
    NMFM_InternalInstanceData* entry;
    if (auiNumChannels <= 6 && pFreeList_2)
    {
        entry = pFreeList_2;
        pFreeList_2 = entry->next;
        entry->numChannels = auiNumChannels;
        memset(entry->channelValues, 0, auiNumChannels * sizeof(*entry->channelValues));
    }
    else
    {
        MemoryManager& manager = MemoryManager::GetSingleton();
        size_t size = sizeof(*entry) + auiNumChannels * (sizeof(uint32_t) + sizeof(BSFixedString));
        entry = new (manager.Allocate(size, 0, false)) NMFM_InternalInstanceData;
        if (entry)
        {
            entry->numChannels = auiNumChannels;
            entry->channelValues = reinterpret_cast<uint32_t*>(entry + 1);
            memset(entry->channelValues, 0, auiNumChannels * sizeof(*entry->channelValues));
            entry->channelNames = reinterpret_cast<BSFixedString*>(entry->channelValues + entry->numChannels);
            for (unsigned int i = 0; i < entry->numChannels; ++i)
                new (entry->channelNames + i) BSFixedString;
        }
    }
    entry->next = pUpdateList_2;
    pUpdateList_2 = entry;
    return entry;
}
}
}   // namespace ns_RetrieveInternalHandle_u_int

// @f4 0x1409c5010
namespace ns_BSAnimationGraphManager_ForEachSubGraphManager_EachGraphMgrFunctor {
// BSAnimationGraphManager::ForEachSubGraphManager<EachGraphMgrFunctor> (0x1409c5010): sets a float graph variable on every
// sub graph manager, under the dependent manager lock.

template <class T0, class T1> class BSTArray;

extern __declspec(thread) uint32_t etMemContextS_2;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace AnimationSystemUtils
{
template <class T>
struct SetGraphVariableFunctor
{
    const void* pName;
    T tValue;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

class BSAnimationGraphManager;

// A reference to an object that counts its own references.
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->iRefCount))
            apPtr->DeleteThis(1);
    }

    T* pPtr;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

class BSAnimationGraphManager
{
public:
    // A sub manager reference whose low bit is a flag.
    class DependentManagerSmartPtr : public BSTSmartPointer<BSAnimationGraphManager>
    {
    public:
        DependentManagerSmartPtr(const DependentManagerSmartPtr& arOther)
            : BSTSmartPointer<BSAnimationGraphManager>(arOther.QManager())
        {
            uiBits() = arOther.uiBits();
        }
        ~DependentManagerSmartPtr() { pPtr = QManager(); }

        BSAnimationGraphManager* QManager() const
        {
            return reinterpret_cast<BSAnimationGraphManager*>(reinterpret_cast<const uintptr_t&>(pPtr) & ~(uintptr_t)1);
        }
        uintptr_t& uiBits() { return reinterpret_cast<uintptr_t&>(pPtr); }
        const uintptr_t& uiBits() const { return reinterpret_cast<const uintptr_t&>(pPtr); }
    };

    class SubManagerArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        typedef BSTArrayIterator<DependentManagerSmartPtr> iterator;
        iterator begin() { return iterator(size == 0 ? 0 : (DependentManagerSmartPtr*)data); }
        iterator end() { return iterator(size == 0 ? 0 : (DependentManagerSmartPtr*)data + size); }
    };

    virtual void DeleteThis(unsigned int auiFlags);   // slot 0
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    template <class T>
    void ForEachAnimationGraph(T& arFunctor);

    template <class F>
    void ForEachSubGraphManager(F& arFunctor);

    volatile long iRefCount;                    // 0x08
    char cPad0C[0x58 - 0x0C];
    SubManagerArray spSubManagersA;             // 0x58
    char cPad70[0xC8 - 0x70];
    BSSpinLock slUpdateLock;                    // 0xC8
    BSSpinLock slDependentManagerLock;          // 0xD0
    unsigned int uiActiveGraph;                 // 0xD8
    unsigned int uiGenerateDepth;               // 0xDC
};

namespace
{
    // Hands each sub graph manager the float variable to set.
    struct EachGraphMgrFunctor
    {
        void operator()(BSAnimationGraphManager& arManager)
        {
            arManager.ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<float> >(*pFunctor);
        }

        AnimationSystemUtils::SetGraphVariableFunctor<float>* pFunctor;
    };
}

struct Holder : BSTIteratorBase
{
    explicit Holder(BSAnimationGraphManager::DependentManagerSmartPtr* a) : p(a) {}
    BSAnimationGraphManager::DependentManagerSmartPtr* p;
};

// src: PC_PDB_2019 0x1409c5010
template <>
void BSAnimationGraphManager::ForEachSubGraphManager<EachGraphMgrFunctor>(EachGraphMgrFunctor& arFunctor)
{
    MemoryContextScope kContext(0x73);
    BSAutoLock<BSSpinLock> kLock(slDependentManagerLock);
    for (SubManagerArray::iterator it = spSubManagersA.begin(), itEnd = spSubManagersA.end(); it != itEnd; ++it)
    {
        DependentManagerSmartPtr curr(*it);
        Holder h(&curr);
        if (curr.QManager())
            arFunctor(*curr.QManager());
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachSubGraphManager_EachGraphMgrFunctor
