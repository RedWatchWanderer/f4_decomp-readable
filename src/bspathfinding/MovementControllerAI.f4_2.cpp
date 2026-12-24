// Functions of bspathfinding/MovementControllerAI in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include "IMovementState.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"

// @f4 0x1424ecb00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementControllerAI_LoadSet {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424ecb00 (function name, parameter and local names, layouts)

class IMovementControllerRegisterInterface;
class IMovementState;
class IMovementDebugRenderingInterface;
class BSPathingStreamRead;
class BSPathingStreamWrite;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->refCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->refCount);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject; // Q14: the pointer read once, so the release tests it once
        if (pOld)
        {
            if (_InterlockedDecrement(&pOld->refCount) == 0)
                delete pOld;
        }
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        pObject = apObject;
        if (pObject)
            _InterlockedIncrement(&pObject->refCount);
        if (pOld)
        {
            if (_InterlockedDecrement(&pOld->refCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class MovementAgent;

// src: PDB 1.10.155 (virtual slots)
class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetPipelineStage() const;
    virtual const BSFixedString& GetArbiterType() const;
    virtual unsigned char GetArbiterSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface& arController);
    virtual IMovementDebugRenderingInterface* GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead& arStream);
    virtual void UpdateSmallDelta(float afTime);
    virtual void UpdateLargeDelta(float afTime);
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame(BSPathingStreamWrite& arStream);
    virtual void LoadGame(BSPathingStreamRead& arStream);
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arAgent);
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arAgent);
    virtual void RemoveAllAgents();

    long refCount;
    const IMovementState* pMovementState;
};

// src: PDB 1.10.155 (virtual slots)
class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual const BSFixedString& GetAgentType() const;
    virtual unsigned char GetAgentSaveType() const;
    virtual void* GetPipelineStageInterface(const BSFixedString& arStage);
    virtual void RegisterWithController(IMovementControllerRegisterInterface& arController);
    virtual IMovementDebugRenderingInterface* GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead& arStream);
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();

    long refCount;
    const IMovementState* pMovementState;
};

// The small-array block: a 31-bit capacity and a 1-bit in-place flag in the first word, then the in-place
// buffer or the heap pointer.  src: PC_PDB_2019 (sizes, names); the bit split is read from this function's code
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    void Adopt(BSTSmallArrayHeapAllocatorCore& arOther, unsigned int auiCount, unsigned int auiItemSize, unsigned int auiLocalSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
};

template <int ByteCount>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        BSTSmallArrayHeapAllocatorCore* ap[1] = { this };
        ap[0]->uiAllocSize = 0;
        uiLocal = 1;
    }
    __forceinline void* QBuffer() { const void* _q0 = Buffer.local; (void)_q0; const void* _q1 = Buffer.local; (void)_q1; const void* _q2 = Buffer.local; (void)_q2; const void* _q3 = Buffer.local; (void)_q3; const void* _q4 = Buffer.local; (void)_q4; const void* _q5 = Buffer.local; (void)_q5; return uiLocal ? (void*)Buffer.local : Buffer.pHeap; }
    __forceinline const void* QBuffer() const { const void* _q0 = Buffer.local; (void)_q0; const void* _q1 = Buffer.local; (void)_q1; const void* _q2 = Buffer.local; (void)_q2; const void* _q3 = Buffer.local; (void)_q3; const void* _q4 = Buffer.local; (void)_q4; const void* _q5 = Buffer.local; (void)_q5; return uiLocal ? (const void*)Buffer.local : (const void*)Buffer.pHeap; }
    unsigned int QAllocSize() const { return uiAllocSize; }

    union
    {
        unsigned char local[ByteCount];
        void* pHeap;
    } Buffer;
};

template <class ElementType, class AllocatorType>
class BSTArray : public AllocatorType, public BSTArrayBase
{
public:
    BSTArray(unsigned int auiCount)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        BSTArrayBase::InitialReserve(functor, auiCount, sizeof(ElementType));
    }
    ~BSTArray()
    {
        if (AllocatorType::QBuffer())
        {
            unsigned int count = size;
            ElementType* pItems = static_cast<ElementType*>(AllocatorType::QBuffer());
            for (unsigned int item = 0; item < count; ++item)
                pItems[item].~ElementType();
            AllocatorType::Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const { return size; }
    ElementType& operator[](unsigned int auiIndex) { return static_cast<ElementType*>(AllocatorType::QBuffer())[auiIndex]; }
    const ElementType& operator[](unsigned int auiIndex) const { return static_cast<const ElementType*>(AllocatorType::QBuffer())[auiIndex]; }

    // Q14: our own helper: the first index the predicate accepts (the scan stops once one is found)
    template <class Predicate, class Argument>
    unsigned int FindAgent(Predicate apfnPredicate, const Argument& arArgument) const
    {
        unsigned int index = static_cast<unsigned int>(-1);
        unsigned int count = size;
        unsigned int i = 0;
        if (count)
        {
            size_t off = 0;
            do
            {
                if (index != -1)
                    break;
                const ElementType* pItem = reinterpret_cast<const ElementType*>(static_cast<const char*>(AllocatorType::QBuffer()) + off);
                if (apfnPredicate(*pItem, arArgument))
                    index = i;
                ++i;
                off += sizeof(ElementType);
            } while (i < count);
        }
        return index;
    }

    template <class Predicate, class Argument>
    unsigned int Find(Predicate apfnPredicate, const Argument& arArgument) const
    {
        unsigned int index = static_cast<unsigned int>(-1);
        unsigned int count = size;
        for (unsigned int i = 0; i < count && index == -1; ++i)
        {
            if (apfnPredicate((*this)[i], arArgument))
                index = i;
        }
        return index;
    }

    template <class ItemType>
    unsigned int Add(const ItemType& arItem)
    {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<AllocatorType> functor(this); // Q14: the functor's scope ends with the call
            index = BSTArrayBase::AddUninitialized(functor, AllocatorType::QAllocSize(), sizeof(ElementType));
        }
        if (index != -1)
        {
            ElementType* pItem = &(*this)[index];
            if (pItem)
                new (pItem) ElementType(arItem);
        }
        return index;
    }

    // the game's out-of-line append of a smart pointer with an active flag (declared only)
    template <class ItemType, class FlagType>
    unsigned int Add(ItemType aItem, FlagType aFlag);

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int moveCount = auiCount;
        if (size - auiIndex - auiCount < moveCount)
            moveCount = size - auiIndex - auiCount;
        ElementType* pItem = &(*this)[auiIndex];
        for (unsigned int count = auiCount; count; --count)
        {
            pItem->~ElementType();
            ++pItem;
        }
        unsigned int sourceIndex = QSize() - moveCount; // Q14: the source index computed before the buffer is read
        BSTArrayBase::MoveItems(AllocatorType::QBuffer(), auiIndex, sourceIndex, moveCount, sizeof(ElementType));
        size -= auiCount;
    }

    // Q14: our own helper: releases the items and empties the array, keeping the block
    void Clear()
    {
        if (AllocatorType::QBuffer())
        {
            unsigned int count = size;
            ElementType* pItems = static_cast<ElementType*>(AllocatorType::QBuffer());
            for (unsigned int item = 0; item < count; ++item)
                pItems[item].~ElementType();
            size = 0;
        }
    }
};

template <class ElementType, unsigned int LocalCount>
class BSTSmallArray : public BSTArray<ElementType, BSTSmallArrayHeapAllocator<LocalCount * sizeof(ElementType)> >
{
public:
    BSTSmallArray(unsigned int auiCount) : BSTArray<ElementType, BSTSmallArrayHeapAllocator<LocalCount * sizeof(ElementType)> >(auiCount) {}

    // Q14: our own helper: empties this array and takes over the other one's block and items
    void Adopt(BSTSmallArray& arOther)
    {
        this->Clear();
        BSTSmallArrayHeapAllocatorCore::Adopt(arOther, arOther.size, sizeof(ElementType), LocalCount * sizeof(ElementType));
        this->size = arOther.size;
        arOther.size = 0;
    }
};

template <class ElementType>
class BSScrapArray : public BSTArray<ElementType, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiCount) : BSTArray<ElementType, BSScrapArrayAllocator>(auiCount) {}
};

struct MovementControllerLoadedSetDescription
{
    BSTSmallArray<BSFixedString, 8> Arbiters;
    BSTSmallArray<BSFixedString, 32> Agents;
};

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator();
    virtual T* Create();
};

// The creator table of the agent factory manager (a scatter table with 64 entries in place).  src: reasoned
struct AgentFactoryEntry
{
    BSFixedString key;
    IBSTCreator<MovementAgent>* pCreator;
    AgentFactoryEntry* pNext;
};

struct AgentFactoryManager
{
    IBSTCreator<MovementAgent>* GetFactory(const BSFixedString& arName);
    static MovementAgent* Create(const BSFixedString& arName);

    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiCapacity;
    unsigned __int64 unknown010;
    AgentFactoryEntry* pSentinel;
    AgentFactoryEntry localEntries[64];
    AgentFactoryEntry* pEntries;
};

struct ArbiterFactoryManager;
IBSTCreator<MovementArbiter>* BSTFactoryManager_GetFactory_MovementControllerNPC_2(ArbiterFactoryManager* apManager, const BSFixedString& arName); // its GetFactory

// The arbiter factory manager, a stand-in with only its create.  src: reasoned
struct ArbiterFactoryManager
{
    static MovementArbiter* Create(const BSFixedString& arName);
};

ArbiterFactoryManager* BSTSingletonImplicit_QInstance_MovementControllerNPC_2(); // the arbiter factory manager's QInstance

// Q14: the factory manager's create, a stand-in: the arbiter manager's lookup is the out-of-line one
inline MovementArbiter* ArbiterFactoryManager::Create(const BSFixedString& arName)
{
    MovementArbiter* pArbiter = 0;
    IBSTCreator<MovementArbiter>* pCreator = BSTFactoryManager_GetFactory_MovementControllerNPC_2(BSTSingletonImplicit_QInstance_MovementControllerNPC_2(), arName);
    if (pCreator)
        pArbiter = pCreator->Create();
    return pArbiter;
}

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed); // BSCRC32::GenerateCRC
AgentFactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(); // the agent factory manager's QInstance

// Q14: the scatter-table lookup the game inlines, a stand-in reading what the real one reads
inline IBSTCreator<MovementAgent>* AgentFactoryManager::GetFactory(const BSFixedString& arName)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, reinterpret_cast<unsigned __int64>(arName.pData), 0);
    AgentFactoryEntry* pFound = 0;
    if (pEntries)
    {
        AgentFactoryEntry* pEntry = &pEntries[crc & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            bool bDone = false;
            do
            {
                if (pEntry->key.pData == arName.pData)
                {
                    pFound = pEntry;
                    bDone = true;
                }
                else
                {
                    pEntry = pEntry->pNext;
                    if (!pEntry || pEntry == pSentinel)
                        bDone = true;
                }
            } while (!bDone);
        }
    }
    return pFound ? pFound->pCreator : 0;
}

// Q14: the factory manager's create, a stand-in over the inlined lookup above
inline MovementAgent* AgentFactoryManager::Create(const BSFixedString& arName)
{
    MovementAgent* pAgent = 0;
    IBSTCreator<MovementAgent>* pCreator = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->GetFactory(arName);
    if (pCreator)
        pAgent = pCreator->Create();
    return pAgent;
}

bool FindArbiterByNameFunctor(const MovementArbiter* apArbiter, const BSFixedString& arStage); // `anonymous namespace'::FindArbiterByStageFunctor
bool FindAgentByNameFunctor_MovementAgent_BSFixedString(const MovementAgent* apAgent, const BSFixedString& arName); // `anonymous namespace'::FindAgentByNameFunctor

class MovementControllerAI
{
public:
    // A pointer whose low bit marks the arbiter active.  src: PC_PDB_2019 (class name); the bit is read from the code
    class ActiveArbiterSmartPtr
    {
    public:
        ActiveArbiterSmartPtr(const ActiveArbiterSmartPtr& arOther)
        {
            MovementArbiter* pObject = arOther.QPtr();
            uiStorage = reinterpret_cast<unsigned __int64>(pObject);
            if (pObject)
                _InterlockedIncrement(&pObject->refCount);
            uiStorage = arOther.uiStorage;
        }
        ~ActiveArbiterSmartPtr()
        {
            uiStorage &= ~static_cast<unsigned __int64>(1);
            MovementArbiter* pObject = reinterpret_cast<MovementArbiter*>(uiStorage);
            if (pObject)
            {
                if (_InterlockedDecrement(&pObject->refCount) == 0)
                    delete pObject;
            }
        }
        bool QActive() const { return (uiStorage & 1) != 0; }
        MovementArbiter* QPtr() const { return reinterpret_cast<MovementArbiter*>(uiStorage & ~static_cast<unsigned __int64>(1)); }
        MovementArbiter* operator->() const { return QPtr(); }
        operator MovementArbiter*() const { return QPtr(); }

        unsigned __int64 uiStorage;
    };

    // A pointer whose low bit marks the agent active.  src: PC_PDB_2019 (class name); the bit is read from the code
    class ActiveAgentSmartPtr
    {
    public:
        ActiveAgentSmartPtr(const ActiveAgentSmartPtr& arOther)
        {
            MovementAgent* pObject = arOther.QPtr();
            uiStorage = reinterpret_cast<unsigned __int64>(pObject);
            if (pObject)
                _InterlockedIncrement(&pObject->refCount);
            uiStorage = arOther.uiStorage;
        }
        ~ActiveAgentSmartPtr()
        {
            uiStorage &= ~static_cast<unsigned __int64>(1);
            MovementAgent* pObject = reinterpret_cast<MovementAgent*>(uiStorage);
            if (pObject)
            {
                if (_InterlockedDecrement(&pObject->refCount) == 0)
                    delete pObject;
            }
        }
        bool QActive() const { return (uiStorage & 1) != 0; }
        MovementAgent* QPtr() const { return reinterpret_cast<MovementAgent*>(uiStorage & ~static_cast<unsigned __int64>(1)); }
        MovementAgent* operator->() const { return QPtr(); }
        operator MovementAgent*() const { return QPtr(); }

        unsigned __int64 uiStorage;
    };

    virtual ~MovementControllerAI();

    bool LoadSet(const MovementControllerLoadedSetDescription& arSetDescription);

    unsigned int uiRefCount;
    unsigned int unknown00c;
    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
};


// src: PC_PDB_2019 0x1424ecb00
bool MovementControllerAI::LoadSet(const MovementControllerLoadedSetDescription& arSetDescription)
{
    bool result = true;
    BSScrapArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> > oldArbitersStillValid(spArbitersA.QSize());
    BSTSmallArray<ActiveArbiterSmartPtr, 2> newArbiterArray(arSetDescription.Arbiters.QSize());

    for (unsigned int i = 0; i < arSetDescription.Arbiters.QSize() && result; ++i)
    {
        unsigned int index = spArbitersA.Find(FindArbiterByNameFunctor, arSetDescription.Arbiters[i]);
        if (index != -1)
        {
            if (spArbitersA[index].QActive())
                oldArbitersStillValid.Add(spArbitersA[index].QPtr());
            newArbiterArray.Add(spArbitersA[index]);
            spArbitersA.RemoveFast(index, 1);
        }
        else
        {
            BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> spArbiter(ArbiterFactoryManager::Create(arSetDescription.Arbiters[i]));
            result = spArbiter != 0;
            if (result)
                newArbiterArray.Add(spArbiter, false);
        }
    }

    if (result)
    {
        for (unsigned int i = 0; i < spArbitersA.QSize(); ++i)
        {
            spArbitersA[i]->RemoveAllAgents();
            spArbitersA[i]->Kill();
            spArbitersA[i]->Deactivate();
            spArbitersA[i]->UnregisterWithController();
        }
        spArbitersA.Adopt(newArbiterArray);

        BSTSmallArray<ActiveAgentSmartPtr, 1> newAgentArray(arSetDescription.Agents.QSize());
        for (unsigned int i = 0; i < arSetDescription.Agents.QSize() && result; ++i)
        {
            unsigned int index = spAgentsA.FindAgent(FindAgentByNameFunctor_MovementAgent_BSFixedString, arSetDescription.Agents[i]);
            if (index != -1)
            {
                newAgentArray.Add(spAgentsA[index]);
                spAgentsA.RemoveFast(index, 1);
            }
            else
            {
                BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> spAgent(AgentFactoryManager::Create(arSetDescription.Agents[i]));
                result = spAgent != 0;
                if (result)
                    newAgentArray.Add(spAgent, false);
            }
        }

        if (result)
        {
            for (unsigned int i = 0; i < spAgentsA.QSize(); ++i)
            {
                ActiveAgentSmartPtr* pBuf = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer());
                if (pBuf[i].QActive())
                {
                    for (unsigned int j = 0; j < oldArbitersStillValid.QSize(); ++j)
                    {
                        MovementArbiter* pArbiter = oldArbitersStillValid[j];
                        { ActiveAgentSmartPtr* pB = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer()); pArbiter->RemoveAgent(pB[i].QPtr()); }
                    }
                }
                { ActiveAgentSmartPtr* pB = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer()); pB[i]->Kill(); }
                spAgentsA[i]->Deactivate();
                { ActiveAgentSmartPtr* pB = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer()); pB[i]->UnregisterWithController(); }
            }
            spAgentsA.Adopt(newAgentArray);
        }
    }
    return result;
}
}   // namespace ns_MovementControllerAI_LoadSet
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ed550
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementControllerAI_ActivateSet {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1424ed550 (function name, parameter name)
// src: PDB 1.10.155 (class, member and local names, layouts, prototypes)


namespace BSContainer {
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

template <class TFirstElement, class TSecondElement>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const BSTTuple& other) : First(other.First), Second(other.Second) {}
    BSTTuple& operator=(const BSTTuple& other)
    {
        First = other.First;
        Second = other.Second;
        return *this;
    }

    TFirstElement First;
    TSecondElement Second;
};

// src: PDB 1.10.155 (class template: the pointer, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    const T* pCurrent;
};

// A private stand-in for the scrap array until include/ has the full template; the base and allocator are the shared ones.
template <class ElementType, class AllocatorType>
class BSTArray : public AllocatorType, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int count)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        BSTArrayBase::InitialReserve(functor, count, sizeof(ElementType));
    }
    ~BSTArray()
    {
        if (AllocatorType::QBuffer())
        {
            AllocatorType::Deallocate();
            BSTArrayBase::size = 0;
        }
    }

    unsigned int QSize() const { return BSTArrayBase::size; }
    unsigned int QAllocSize() const { return AllocatorType::QAllocSize(); }
    bool InitialReserve(unsigned int count)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<AllocatorType>(this), count, sizeof(ElementType));
    }
    bool SetAllocSize(unsigned int newCapacity)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<AllocatorType>(this), QAllocSize(), newCapacity, sizeof(ElementType));
    }
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        return BSTArrayBase::AddUninitialized(functor, QAllocSize(), sizeof(ElementType));
    }
    unsigned int Add(const ElementType& item)
    {
        unsigned int index = AddUninitialized();
        if (index != -1)
        {
            ElementType* destinationItem = &(*this)[index];
            if (destinationItem)
                *destinationItem = item;
        }
        return index;
    }
     template <class OtherElementType, class OtherAllocatorType>
    bool AppendTo(BSTArray<OtherElementType, OtherAllocatorType>& destination) const;
    BSTArrayConstIterator<ElementType> begin() const { return BSTArrayConstIterator<ElementType>(QSize() == 0 ? 0 : (const ElementType*)AllocatorType::data); }
    BSTArrayConstIterator<ElementType> end() const { return BSTArrayConstIterator<ElementType>(QSize() == 0 ? 0 : (const ElementType*)AllocatorType::data + QSize()); }
    ElementType& operator[](unsigned int index) { return ((ElementType*)AllocatorType::QBuffer())[index]; }
    const ElementType& operator[](unsigned int index) const { return ((const ElementType*)AllocatorType::data)[index]; }
};

template <class ElementType>
class BSScrapArray : public BSTArray<ElementType, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int count) : BSTArray<ElementType, BSScrapArrayAllocator>(count) {}
};

// A private stand-in for the small-array heap block until include/ has its accessors; layouts from the PDB member offsets.
// src: PDB 1.10.155 (member offsets)
template <int ByteCount>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return isLocal ? (void*)inlineBuffer : heapBuffer; }
    const void* QBuffer() const { return isLocal ? (const void*)inlineBuffer : (const void*)heapBuffer; }

    unsigned int allocSize : 31; // the capacity and the in-place flag share the first word (the flag is its top bit)
    unsigned int isLocal : 1;
    unsigned int unknown004;
    union
    {
        unsigned char inlineBuffer[ByteCount];
        void* heapBuffer;
    };
};

template <class ElementType, unsigned int ElementCount>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<ElementCount * sizeof(ElementType)>, public BSTArrayBase
{
public:
    BSTSmallArray() {}
    unsigned int QSize() const { return BSTArrayBase::size; }
    ElementType& operator[](unsigned int index) { return ((ElementType*)BSTSmallArrayHeapAllocator<ElementCount * sizeof(ElementType)>::QBuffer())[index]; }
    const ElementType& operator[](unsigned int index) const { return ((const ElementType*)BSTSmallArrayHeapAllocator<ElementCount * sizeof(ElementType)>::QBuffer())[index]; }
};

class IMovementControllerRegisterInterface;
class MovementControllerAI;

// A private stand-in until include/ has it; the buffer, cursor and size are read from the description elements in the game copy.
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead() {}
};

class BSPathingStreamSimpleBufferRead : public BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamSimpleBufferRead() {}
    BSPathingStreamSimpleBufferRead(const void* buffer, unsigned int size) : pBuffer(buffer), pCurrent(buffer), uiSize(size) {}

    const void* pBuffer;
    const void* pCurrent;
    unsigned int uiSize;
    unsigned int unknown01c;
};

// The description of one arbiter or agent in the set to activate; layout from the offsets this function touches, otherwise unproven.
struct MovementControllerActiveSetDescription
{
    struct Description
    {
        BSFixedString name;
        BSFixedString interfaceName;
        const void* buffer;
        unsigned int size;
        unsigned int unknown01c;
    };

    BSTSmallArray<Description, 8> Arbiters;
    BSTSmallArray<Description, 32> Agents;
};

class MovementArbiter;
class MovementAgent;

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
};

class IMovementControllerDataTracker;

// src: PC_PDB_2019 (bases and member offsets)
class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted
{
public:
    class ActiveArbiterSmartPtr
    {
    public:
        ActiveArbiterSmartPtr(const ActiveArbiterSmartPtr& other);
        ~ActiveArbiterSmartPtr();
        MovementArbiter* operator->();

        MovementArbiter* pPtr;
    };

    class ActiveAgentSmartPtr
    {
    public:
        ActiveAgentSmartPtr(const ActiveAgentSmartPtr& other);
        ~ActiveAgentSmartPtr();
        MovementAgent* operator->();

        MovementAgent* pPtr;
    };

    struct KillAgentFunctor
    {
        KillAgentFunctor(MovementControllerAI& movementController, const BSScrapArray<BSTTuple<unsigned int, unsigned int>>& arbitersActiveInDescription)
            : rMovementController(movementController), rArbitersActiveInDescription(arbitersActiveInDescription)
        {
        }
        BSContainer::ForEachResult operator()(ActiveAgentSmartPtr& agent);

        MovementControllerAI& rMovementController;
        const BSScrapArray<BSTTuple<unsigned int, unsigned int>>& rArbitersActiveInDescription;
    };

    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString& name, IMovementInterface& movementInterface);
    virtual IMovementInterface* GetInterface(const BSFixedString& name);
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const;

private:
    bool BuildDescriptionDeltas(const MovementControllerActiveSetDescription& setDescription, BSScrapArray<unsigned int>& arbitersActiveNotInDescription, BSScrapArray<unsigned int>& agentsActiveNotInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& arbitersActiveInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& agentsActiveInDescription, BSScrapArray<unsigned int>& arbitersNotActiveNotInDescription, BSScrapArray<unsigned int>& agentsNotActiveNotInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& arbitersNotActiveInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& agentsNotActiveInDescription);
    static BSContainer::ForEachResult KillArbiter(ActiveArbiterSmartPtr& arbiter);

public:
    bool ActivateSet(const MovementControllerActiveSetDescription& arSetDescription);

    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;                          // 0x10
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;                              // 0x30
    BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface*>, 11> Interfaces;   // 0x48
    BSReadWriteLock InterfacesLock;                                               // 0x108
    unsigned int MyID;                                                            // 0x110
    IMovementControllerDataTracker* pDataTracker;                                 // 0x118
};

// A private stand-in until include/ has it; only the slots this function calls and the fields it touches are declared.
class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    virtual void unknown008();
    virtual const BSFixedString& GetArbiterType() const;
    virtual void unknown018();
    virtual void RegisterWithController(IMovementControllerRegisterInterface& movementController);
    virtual void unknown028();
    virtual void unknown030();
    virtual void Init(BSPathingStreamRead& initStream);
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void AddAgent(MovementControllerAI::ActiveAgentSmartPtr& agent);

    long refCount;
    unsigned int unknown00c;
    const IMovementState* pMovementState;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual const BSFixedString& GetAgentType() const;
    virtual void unknown010();
    virtual void unknown018();
    virtual void RegisterWithController(IMovementControllerRegisterInterface& movementController);
    virtual void unknown028();
    virtual void unknown030();
    virtual void Init(BSPathingStreamRead& initStream);

    long refCount;
    unsigned int unknown00c;
    const IMovementState* pMovementState;
};

MovementControllerAI::ActiveArbiterSmartPtr::ActiveArbiterSmartPtr(const ActiveArbiterSmartPtr& other)
{
    pPtr = (MovementArbiter*)((unsigned __int64)other.pPtr & ~(unsigned __int64)1);
    if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
}

MovementControllerAI::ActiveArbiterSmartPtr::~ActiveArbiterSmartPtr()
{
    MovementArbiter* pObject = pPtr; // Q14: the pointer read once, so the release tests it once
    if (pObject)
    {
        if (_InterlockedDecrement(&pObject->refCount) == 0)
            delete pObject;
    }
}

MovementArbiter* MovementControllerAI::ActiveArbiterSmartPtr::operator->()
{
    return (MovementArbiter*)((unsigned __int64)pPtr & ~(unsigned __int64)1);
}

MovementControllerAI::ActiveAgentSmartPtr::ActiveAgentSmartPtr(const ActiveAgentSmartPtr& other)
{
    pPtr = (MovementAgent*)((unsigned __int64)other.pPtr & ~(unsigned __int64)1);
    if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
}

MovementControllerAI::ActiveAgentSmartPtr::~ActiveAgentSmartPtr()
{
    MovementAgent* pObject = pPtr; // Q14: the pointer read once, so the release tests it once
    if (pObject)
    {
        if (_InterlockedDecrement(&pObject->refCount) == 0)
            delete pObject;
    }
}

MovementAgent* MovementControllerAI::ActiveAgentSmartPtr::operator->()
{
    return (MovementAgent*)((unsigned __int64)pPtr & ~(unsigned __int64)1);
}

unsigned int ArrayIndexMapping_u_int(unsigned int index); // `anonymous namespace'::ArrayIndexMapping (src: PDB 1.10.155)
unsigned int TupleFirstIndexMapping_BSTTuple_u_int_u_int(const BSTTuple<unsigned int, unsigned int>& tuple); // `anonymous namespace'::TupleFirstIndexMapping (src: PDB 1.10.155)
BSContainer::ForEachResult MovementControllerAI_Activate_MovementControllerAI_ActiveArbiterSmartPtr(MovementControllerAI::ActiveArbiterSmartPtr& arbiter); // MovementControllerAI::Activate<MovementControllerAI::ActiveArbiterSmartPtr> (src: PDB 1.10.155)
BSContainer::ForEachResult MovementControllerAI_Activate_MovementControllerAI_ActiveAgentSmartPtr(MovementControllerAI::ActiveAgentSmartPtr& agent); // MovementControllerAI::Activate<MovementControllerAI::ActiveAgentSmartPtr> (src: PDB 1.10.155)
BSContainer::ForEachResult MovementControllerAI_SetActive(MovementControllerAI::ActiveArbiterSmartPtr& arbiter); // MovementControllerAI::SetActive<MovementControllerAI::ActiveArbiterSmartPtr> (src: PDB 1.10.155)
BSContainer::ForEachResult MovementControllerAI_SetActive_MovementControllerAI_ActiveAgentSmartPtr(MovementControllerAI::ActiveAgentSmartPtr& agent); // MovementControllerAI::SetActive<MovementControllerAI::ActiveAgentSmartPtr> (src: PDB 1.10.155)

extern char string_362[];
extern char string_35[];

// src: PC_PDB_2019 0x1424ed550
bool MovementControllerAI::ActivateSet(const MovementControllerActiveSetDescription& arSetDescription)
{
    unsigned int i; // the loop index shared by the function's loops (measured against per-loop indices: same length, fewer differing instructions)
    BSScrapArray<unsigned int> arbitersActiveNotInDescription(spArbitersA.QSize());
    BSScrapArray<unsigned int> agentsActiveNotInDescription(spAgentsA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> arbitersActiveInDescription(spArbitersA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> agentsActiveInDescription(spAgentsA.QSize());
    BSScrapArray<unsigned int> arbitersNotActiveNotInDescription(spArbitersA.QSize());
    BSScrapArray<unsigned int> agentsNotActiveNotInDescription(spAgentsA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> arbitersNotActiveInDescription(spArbitersA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> agentsNotActiveInDescription(spAgentsA.QSize());

    bool result = BuildDescriptionDeltas(arSetDescription, arbitersActiveNotInDescription, agentsActiveNotInDescription, arbitersActiveInDescription, agentsActiveInDescription, arbitersNotActiveNotInDescription, agentsNotActiveNotInDescription, arbitersNotActiveInDescription, agentsNotActiveInDescription); // Q14: the delta-build result, kept for the bytes (the PDB lists no such local)
    if (result)
    {
        {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < arbitersActiveNotInDescription.QSize() && r == BSContainer::Continue)
            {
                r = KillArbiter(spArbitersA[ArrayIndexMapping_u_int(arbitersActiveNotInDescription[i])]);
                ++i;
            }
        }

        KillAgentFunctor killAgents(*this, arbitersActiveInDescription);
 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < agentsActiveNotInDescription.QSize() && r == BSContainer::Continue)
            {
                r = killAgents(spAgentsA[ArrayIndexMapping_u_int(agentsActiveNotInDescription[i])]);
                ++i;
            }
        }

        for (i = 0; i < arbitersNotActiveInDescription.QSize(); ++i)
            spArbitersA[TupleFirstIndexMapping_BSTTuple_u_int_u_int(arbitersNotActiveInDescription[i])]->RegisterWithController(*this);
        {
            const BSScrapArray<BSTTuple<unsigned int, unsigned int>>& rNA = agentsNotActiveInDescription;
            for (i = 0; i < rNA.QSize(); ++i)
                spAgentsA[TupleFirstIndexMapping_BSTTuple_u_int_u_int(rNA[i])]->RegisterWithController(*this);
        }

        BSScrapArray<BSTTuple<unsigned int, unsigned int>> allArbitersInDescription(arSetDescription.Arbiters.QSize());
        arbitersNotActiveInDescription.AppendTo(allArbitersInDescription);
        arbitersActiveInDescription.AppendTo(allArbitersInDescription);
        for (i = 0; i < allArbitersInDescription.QSize(); ++i)
        {
            // Q14: the element read through the buffer member (the offset is the first address operand)
            if (IMovementInterface* interface = GetInterface(arSetDescription.Arbiters[static_cast<BSTTuple<unsigned int, unsigned int>*>(allArbitersInDescription.data)[i].Second].interfaceName))
                spArbitersA[static_cast<BSTTuple<unsigned int, unsigned int>*>(allArbitersInDescription.data)[i].First]->pMovementState = static_cast<const IMovementState*>(interface);
        }

        BSScrapArray<BSTTuple<unsigned int, unsigned int>> allAgentsInDescription(arSetDescription.Agents.QSize());
        // Q14: the agents' two appends are the array's append written out in place (the game inlines them here and
        // calls the out-of-line AppendTo for the arbiters above).
         {
            unsigned int needed = allAgentsInDescription.QSize() + agentsNotActiveInDescription.QSize();
            if (!(allAgentsInDescription.QAllocSize() < needed && !allAgentsInDescription.SetAllocSize(needed)))
            {
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> item = agentsNotActiveInDescription.begin();
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> last = agentsNotActiveInDescription.end();
                for (; item != last; ++item)
                    allAgentsInDescription.Add(*item);
            }
        }
        {
            unsigned int needed = agentsActiveInDescription.QSize() + allAgentsInDescription.QSize();
            if (!(allAgentsInDescription.QAllocSize() < needed && !allAgentsInDescription.SetAllocSize(needed)))
            {
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> item = agentsActiveInDescription.begin();
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> last = agentsActiveInDescription.end();
                for (; item != last; ++item)
                    allAgentsInDescription.Add(*item);
            }
        }
        for (i = 0; i < allAgentsInDescription.QSize(); ++i)
        {
            if (IMovementInterface* interface = GetInterface(arSetDescription.Agents[allAgentsInDescription[i].Second].interfaceName))
                spAgentsA[allAgentsInDescription[i].First]->pMovementState = static_cast<const IMovementState*>(interface);
        }

 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < arbitersNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = MovementControllerAI_Activate_MovementControllerAI_ActiveArbiterSmartPtr(spArbitersA[TupleFirstIndexMapping_BSTTuple_u_int_u_int(arbitersNotActiveInDescription[i])]);
                ++i;
            }
        }
 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < agentsNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = MovementControllerAI_Activate_MovementControllerAI_ActiveAgentSmartPtr(spAgentsA[TupleFirstIndexMapping_BSTTuple_u_int_u_int(agentsNotActiveInDescription[i])]);
                ++i;
            }
        }

        for (i = 0; i < agentsActiveInDescription.QSize(); ++i)
        {
            unsigned int idx = TupleFirstIndexMapping_BSTTuple_u_int_u_int(agentsActiveInDescription[i]);
            BSTSmallArray<ActiveAgentSmartPtr, 1>* pA; if (idx & 1) pA = &spAgentsA; else pA = &spAgentsA;
            ActiveAgentSmartPtr agent((*pA)[idx]);
            for (unsigned int j = 0; j < arbitersNotActiveInDescription.QSize(); ++j)
                spArbitersA[TupleFirstIndexMapping_BSTTuple_u_int_u_int(arbitersNotActiveInDescription[j])]->AddAgent(agent);
        }

        for (i = 0; i < agentsNotActiveInDescription.QSize(); ++i)
        {
            unsigned int idx = TupleFirstIndexMapping_BSTTuple_u_int_u_int(agentsNotActiveInDescription[i]);
            BSTSmallArray<ActiveAgentSmartPtr, 1>* pA; if (idx & 1) pA = &spAgentsA; else pA = &spAgentsA;
            ActiveAgentSmartPtr agent((*pA)[idx]);
            for (unsigned int j = 0; j < allArbitersInDescription.QSize(); ++j)
                spArbitersA[TupleFirstIndexMapping_BSTTuple_u_int_u_int(allArbitersInDescription[j])]->AddAgent(agent);
        }

        for (i = 0; i < allArbitersInDescription.QSize(); ++i)
        {
            BSPathingStreamSimpleBufferRead initStream(arSetDescription.Arbiters[allArbitersInDescription[i].Second].buffer, arSetDescription.Arbiters[allArbitersInDescription[i].Second].size);
            spArbitersA[allArbitersInDescription[i].First]->Init(initStream);
        }
        for (i = 0; i < allAgentsInDescription.QSize(); ++i)
        {
            BSPathingStreamSimpleBufferRead initStream(arSetDescription.Agents[allAgentsInDescription[i].Second].buffer, arSetDescription.Agents[allAgentsInDescription[i].Second].size);
            spAgentsA[allAgentsInDescription[i].First]->Init(initStream);
        }

 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < arbitersNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = MovementControllerAI_SetActive(spArbitersA[TupleFirstIndexMapping_BSTTuple_u_int_u_int(arbitersNotActiveInDescription[i])]);
                ++i;
            }
        }
 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < agentsNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = MovementControllerAI_SetActive_MovementControllerAI_ActiveAgentSmartPtr(spAgentsA[TupleFirstIndexMapping_BSTTuple_u_int_u_int(agentsNotActiveInDescription[i])]);
                ++i;
            }
        }
    }
    else
    {
        char loadedList[260];
        loadedList[0] = '\0';
        for (i = 0; i < spArbitersA.QSize(); ++i)
        {
            strcat_s(loadedList, sizeof(loadedList), string_362);
            strcat_s(loadedList, sizeof(loadedList), spArbitersA[i]->GetArbiterType().QString());
            strcat_s(loadedList, sizeof(loadedList), string_35);
        }
        for (i = 0; i < spAgentsA.QSize(); ++i)
        {
            strcat_s(loadedList, sizeof(loadedList), string_362);
            strcat_s(loadedList, sizeof(loadedList), spAgentsA[i]->GetAgentType().QString());
            strcat_s(loadedList, sizeof(loadedList), string_35);
        }

        char setDescriptionList[260];
        setDescriptionList[0] = '\0';
        for (i = 0; i < arSetDescription.Arbiters.QSize(); ++i)
        {
            strcat_s(setDescriptionList, sizeof(setDescriptionList), string_362);
            strcat_s(setDescriptionList, sizeof(setDescriptionList), arSetDescription.Arbiters[i].name.QString());
            strcat_s(setDescriptionList, sizeof(setDescriptionList), string_35);
        }
        for (i = 0; i < arSetDescription.Agents.QSize(); ++i)
        {
            strcat_s(setDescriptionList, sizeof(setDescriptionList), string_362);
            strcat_s(setDescriptionList, sizeof(setDescriptionList), arSetDescription.Agents[i].name.QString());
            strcat_s(setDescriptionList, sizeof(setDescriptionList), string_35);
        }
    }
    return result;
}
}   // namespace ns_MovementControllerAI_ActivateSet
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ee990
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementControllerAI_BuildDescriptionDeltas {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern unsigned S4_MovementControllerAI;

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(A a, B b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &p) : first(p.first), second(p.second) {}
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  T *QBuffer() { return static_cast<T *>(BSScrapArrayAllocator::QBuffer()); }
  const T *QBuffer() const { return static_cast<const T *>(this->data); }
  T *begin() { return QBuffer(); }
  const T *begin() const { return QBuffer(); }
  T &GetAt(size_t index) { return begin()[index]; }
  const T &GetAt(size_t index) const { return begin()[index]; }
  T &operator[](size_t index) { return GetAt(index); }
  const T &operator[](size_t index) const { return GetAt(index); }
  void SetSize(unsigned count) { this->size = count; }
  unsigned QSize() const { return this->size; }
  bool reserve(unsigned count) {
    return this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count,
                                sizeof(T));
  }
  explicit __forceinline BSScrapArray(unsigned count) { reserve(count); }
  ~BSScrapArray() {
    if (QBuffer()) {
      this->Deallocate();
      SetSize(0);
    }
  }
  // The allocator functor lives only through AddUninitialized.
  __forceinline T *AppendSlot() {
    unsigned uiCapacity = this->QAllocSize();
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
      index = this->AddUninitialized(f, uiCapacity, sizeof(T));
    }
    return index == ~0u ? 0 : &(*this)[index];
  }
  __forceinline void Add(const T &value) {
    T *slot = AppendSlot();
    if (slot)
      new (slot) T(value);
  }
  template <class A, class B> __forceinline void Emplace(A a, B b) {
    T *slot = AppendSlot();
    if (slot)
      new (slot) T(a, b);
  }
  // Bound the search before scanning the name and index pairs.
  __forceinline unsigned FindName(const char *name) const {
    unsigned found = ~0u;
    unsigned count = QSize();
    for (unsigned k = 0; k < count && found == ~0u; ++k)
      if (name == (*this)[k].first)
        found = k;
    return found;
  }
  __forceinline void RemoveSwap(unsigned i) {
    unsigned remaining = QSize() - i - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    this->MoveItems(QBuffer(), i, QSize() - count, count, sizeof(T));
    SetSize(QSize() - 1);
  }
};

template <class T, int N> class BSTSmallArray {
public:
  unsigned flags;
  union {
    T *heap;
    char local[N * sizeof(T)];
  } storage;
  unsigned size;
  const T &operator[](unsigned i) const { return GetData()[i]; }
  const T *GetData() const {
    return (flags & 0x80000000 ? reinterpret_cast<const T *>(storage.local) : storage.heap);
  }
};

struct MovementControllerActiveSetDescription {
  struct Description {
    BSFixedString name, alternateName;
    char parameters[16];
  };

  BSTSmallArray<Description, 8> arbiters;
  BSTSmallArray<Description, 32> agents;
};

struct MovementArbiter {
  virtual void Destroy() = 0;
  virtual void Update() = 0;
  virtual const BSFixedString &GetName() = 0;
};

struct MovementAgent {
  virtual void Destroy() = 0;
  virtual const BSFixedString &GetName() = 0;
};

template <class T> struct MovementActivePtr {
  size_t packed;
  T *get() const { return reinterpret_cast<T *>(packed & ~size_t(1)); }
  bool active() const { return (packed & 1) != 0; }
};

typedef BSTTuple<unsigned, unsigned> IndexPair;
typedef BSTTuple<const char *, unsigned> NamedIndex;

class MovementControllerAI {
  char registerInterface[16];
  typedef MovementActivePtr<MovementArbiter> ActiveArbiterSmartPtr;
  typedef MovementActivePtr<MovementAgent> ActiveAgentSmartPtr;
  BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
  BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
  bool BuildDescriptionDeltas(const MovementControllerActiveSetDescription &arSetDescription,
                              BSScrapArray<unsigned> &arOutArbitersActiveNotInDescription,
                              BSScrapArray<unsigned> &arOutAgentsActiveNotInDescription,
                              BSScrapArray<IndexPair> &arOutArbitersActiveInDescription,
                              BSScrapArray<IndexPair> &arOutAgentsActiveInDescription,
                              BSScrapArray<unsigned> &arOutArbitersNotActiveNotInDescription,
                              BSScrapArray<unsigned> &arOutAgentsNotActiveNotInDescription,
                              BSScrapArray<IndexPair> &arOutArbitersNotActiveInDescription,
                              BSScrapArray<IndexPair> &arOutAgentsNotActiveInDescription);
};

// src: PC_PDB_2019 0x1424ee990
bool MovementControllerAI::BuildDescriptionDeltas(
    const MovementControllerActiveSetDescription &arSetDescription,
    BSScrapArray<unsigned> &arOutArbitersActiveNotInDescription,
    BSScrapArray<unsigned> &arOutAgentsActiveNotInDescription,
    BSScrapArray<IndexPair> &arOutArbitersActiveInDescription,
    BSScrapArray<IndexPair> &arOutAgentsActiveInDescription,
    BSScrapArray<unsigned> &arOutArbitersNotActiveNotInDescription,
    BSScrapArray<unsigned> &arOutAgentsNotActiveNotInDescription,
    BSScrapArray<IndexPair> &arOutArbitersNotActiveInDescription,
    BSScrapArray<IndexPair> &arOutAgentsNotActiveInDescription) {
  bool success = true;
  if (!(S4_MovementControllerAI & 1))
    S4_MovementControllerAI |= 1;

  BSScrapArray<NamedIndex> arbitersCopy(spArbitersA.size);
  for (unsigned i = 0; i < spArbitersA.size; ++i) {
    // Keep the fixed string reference until the tuple takes its pooled name.
    const BSFixedString &name = spArbitersA[i].get()->GetName();
    arbitersCopy.Add(NamedIndex(name.QString(), i));
  }

  for (unsigned i = 0; success && i < arSetDescription.arbiters.size; ++i) {
    const char *name = arSetDescription.arbiters[i].name.QString();
    unsigned found = arbitersCopy.FindName(name);
    success = found != ~0u;
    if (success) {
      const ActiveArbiterSmartPtr *items = spArbitersA.GetData();
      unsigned index = arbitersCopy[found].second;
      if (items[index].active())
        arOutArbitersActiveInDescription.Emplace(index, i);
      else
        arOutArbitersNotActiveInDescription.Emplace(index, i);
      arbitersCopy.RemoveSwap(found);
    }
  }

  if (success) {
    for (unsigned i = 0; i < arbitersCopy.QSize(); ++i) {
      if (spArbitersA[arbitersCopy[i].second].active())
        arOutArbitersActiveNotInDescription.Add(arbitersCopy[i].second);
      else
        arOutArbitersNotActiveNotInDescription.Add(arbitersCopy[i].second);
    }
  }

  BSScrapArray<NamedIndex> agentsCopy(spAgentsA.size);
  for (unsigned i = 0; i < spAgentsA.size; ++i) {
    const BSFixedString &name = spAgentsA[i].get()->GetName();
    agentsCopy.Add(NamedIndex(name.QString(), i));
  }

  for (unsigned i = 0; success && i < arSetDescription.agents.size; ++i) {
    const char *name = arSetDescription.agents[i].name.QString();
    unsigned found = agentsCopy.FindName(name);
    success = found != ~0u;
    if (success) {
      const ActiveAgentSmartPtr *items = spAgentsA.GetData();
      unsigned index = agentsCopy[found].second;
      if (items[index].active())
        arOutAgentsActiveInDescription.Emplace(index, i);
      else
        arOutAgentsNotActiveInDescription.Emplace(index, i);
      agentsCopy.RemoveSwap(found);
    }
  }

  if (success) {
    for (unsigned i = 0; i < agentsCopy.QSize(); ++i) {
      if (spAgentsA[agentsCopy[i].second].active())
        arOutAgentsActiveNotInDescription.Add(agentsCopy[i].second);
      else
        arOutAgentsNotActiveNotInDescription.Add(agentsCopy[i].second);
    }
  }

  if (success)
    success =
        arOutAgentsActiveInDescription.QSize() + arOutAgentsNotActiveInDescription.QSize() ==
            arSetDescription.agents.size &&
        arOutArbitersActiveInDescription.QSize() + arOutArbitersNotActiveInDescription.QSize() ==
            arSetDescription.arbiters.size;
  return success;
}
}   // namespace ns_MovementControllerAI_BuildDescriptionDeltas
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
