// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "NiPoint3.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/Hazard.h"
#include "shared/RefObject.h"
#include "BSPointerHandle.h"
#include "shared/RefCounted.h"
#include "BSExtraData.h"
#include "shared/HandleManager.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/BSTMessageQueue.h"
#include "types/Projectile.h"
#include "types/BGSAttackData.h"
#include "types/TBO_InstanceData.h"
#include "types/TaskQueueInterface.h"
#include "NiObjectNET.h"
#include "types/BSPackedTaskQueue.h"
#include "types/TESEffectShader.h"
#include "types/BSEffectShaderData.h"
#include "types/BGSHeadPart.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSPerk.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSInventoryItem.h"
#include "types/Crime.h"
#include "enums/EXTRA_DATA_TYPE.h"
#include "enums/MODEL_STATE.h"
#include "types/ActiveEffect.h"
#include "shared/NiColorA.h"
#include "NiPointer.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "types/BSGeometry.h"
#include "types/BSTempEffect.h"
#include "types/TESTopicInfo.h"
#include "types/bhkWorld.h"

// @f4 0x140d586f0  game/misc/TaskQueueInterface.cpp:360
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_TaskQueueInterface_QueueCellTransformChildTask {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140d586f0
// src: PDB 1.10.155 (class layouts, members and template arguments; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration MEM_CONTEXT)
enum MEM_CONTEXT
{
    MC_GAME_SYSTEM = 0x56
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)etMemContextS;
        etMemContextS = (uint32_t)memContext;
    }

    void Leave() { etMemContextS = (uint32_t)iOldMemContext; }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};



class NiNode;

// src: PDB 1.10.155 (class NiAVObject: the parent and the size)
class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;   // 0x28
    uint8_t unknown030[0xf0];
};

// src: PDB 1.10.155 (class NiNode: the size)
class NiNode : public NiAVObject
{
public:
    uint8_t unknown120[0x20];
};

namespace
{
    // src: PDB 1.10.155 (class template NiNodeSetHashPolicy: Hash)
    template <class T>
    struct NiNodeSetHashPolicy
    {
        static unsigned int Hash(const T& arKey)
        {
            return (unsigned int)((uintptr_t)arKey.getPtr() >> 4);
        }
    };
}

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, QKey, QValue, SetValue and Set)
template <class StoredKey, class StoredValue>
struct BSTSetKeyValuePolicy
{
    BSTSetKeyValuePolicy(const StoredKey& arKey, const StoredValue& arValue) : Item(arKey) {}

    const StoredKey& QKey() const { return Item; }
    const StoredValue& QValue() const { return Item; }
    void SetValue(const StoredValue& arValue) { Item = arValue; }
    void Set(const StoredKey& arKey, const StoredValue& arValue) { Item = arKey; }

    StoredKey Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the constructor and pNext)
template <class StoredKey, class StoredValue, template <class, class> class Storage>
struct BSTScatterTableEntry : protected Storage<StoredKey, StoredValue>
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const StoredKey& aKey, const StoredValue& aValue)
        : Storage<StoredKey, StoredValue>(aKey, aValue), pNext(apNext)
    {
    }

    using Storage<StoredKey, StoredValue>::QKey;
    using Storage<StoredKey, StoredValue>::QValue;

    void Set(const StoredKey& aKey, const StoredValue& aValue, BSTScatterTableEntry* apNext);

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits)
template <class StoredKey, class StoredValue, template <class, class> class Storage, class HashPolicy, class StoredAlloc, int BucketCount>
struct BSTScatterTableTraits
{
    typedef StoredKey KeyT;
    typedef StoredValue ValueT;
    typedef BSTScatterTableEntry<StoredKey, StoredValue, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef StoredAlloc AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the fields, HashToIndex, HashToEntry, GetAt, SetAt, GetNewEntry and ConstructEntry)
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyT KeyType;
    typedef typename Traits::ValueT ValueType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType& arPreviousValue, const ValueType& arValue) const {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const KeyType& aKey, const ValueType& aValue)
    {
        new (apEntry) Entry(apNext, aKey, aValue);
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    Entry* HashToEntry(Entry* apTable, unsigned int auiHashValue)
    {
        return &apTable[auiHashValue & (uiSize - 1)];
    }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[auiHashValue & (uiSize - 1)];
    }

    const Entry* GetAt(const Entry* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const Entry* result = 0;
        if (apTable)
        {
            const Entry* entry = HashToEntry(apTable, auiHashValue);
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->QKey() == aKey)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    template <class T>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const KeyType& aKey, T& aValue) const
    {
        const Entry* entry = GetAt(apTable, auiHashValue, aKey);
        bool result = entry != 0;
        if (result)
            aValue = entry->QValue();
        return result;
    }

    Entry* GetNewEntry(Entry* apTable)
    {
        Entry* result = 0;
        if (uiFree)
        {
            unsigned int uiMask = uiSize - 1; // Q14: the bucket mask, kept for the bytes (the PDB lists no such local); 77 B either way, but without it this member's own copy differs by register allocation
            do
            {
                uiLastFree = (uiLastFree - 1) & uiMask;
                Entry* candidate = &apTable[uiLastFree];
                if (!candidate->pNext)
                    result = candidate;
            } while (!result);
            --uiFree;
        }
        return result;
    }

    template <class PreviousValueFunctor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               PreviousValueFunctor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* entry = HashToEntry(apTable, auiHashValue);
            if (!entry->pNext)
            {
                ConstructEntry(entry, pTerminator, aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* iter = entry;
                do
                {
                    if (iter->QKey() == aKey)
                    {
                        arPreviousValueHandler(iter->QValue(), aValue);
                        bResult = true;
                        break;
                    }
                    iter = iter->pNext;
                } while (iter != pTerminator);
                if (!bResult)
                {
                    Entry* newEntry = GetNewEntry(apTable);
                    if (newEntry)
                    {
                        Entry* home = HashToEntry(apTable, Traits::HashPolicyType::Hash(entry->QKey()));
                        if (entry == home)
                        {
                            Entry* next = entry->pNext;
                            ConstructEntry(newEntry, next, aKey, aValue);
                            entry->pNext = newEntry;
                        }
                        else
                        {
                            Entry* prev = home;
                            while (prev->pNext != entry)
                                prev = prev->pNext;
                            memcpy_s(newEntry, sizeof(Entry), entry, sizeof(Entry));
                            prev->pNext = newEntry;
                            ConstructEntry(entry, pTerminator, aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the fields, Rehash, GetAtImpl and SetAtIfNotPresentImpl)
template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyT KeyType;
    typedef typename Traits::ValueT ValueType;

private:
    void Rehash();

public:
    bool SetAtImpl(const KeyType& arKey, const ValueType& arValue);

protected:
    bool GetAtImpl(const KeyType& arKey, ValueType& arValue) const
    {
        return Kernel::GetAt(pTable, Traits::HashPolicyType::Hash(arKey), arKey, arValue);
    }

public:
    // __forceinline: measured need; without it the insert stays a call and the function is 389 B instead of 747 B
    __forceinline bool SetAtIfNotPresentImpl(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = Traits::HashPolicyType::Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(pTable, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    Entry* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable)
template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
public:
    bool GetAt(const typename Traits::KeyT& arKey, typename Traits::ValueT& arValue) const
    {
        return BSTScatterTableBase<Traits>::GetAtImpl(arKey, arValue);
    }
};

// src: PDB 1.10.155 (struct template BSTSetTraits)
template <class T, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef T ElementType;
    typedef BSTScatterTableTraits<T, T, BSTSetKeyValuePolicy, HashPolicy<T>,
                                  Allocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> >, 8>
        TableTraits;
    typedef BSTScatterTable<TableTraits> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: GetIsElement and AddElementUnique)
template <class Traits>
class BSTSetBase : public Traits, protected Traits::TableType
{
public:
    typedef typename Traits::ElementType ElementType;

    bool AddElement(const ElementType& arElem);

    bool GetIsElement(const ElementType& arElem) const
    {
        ElementType element;
        return this->GetAt(arElem, element);
    }

    bool AddElementUnique(const ElementType& arElem)
    {
        return this->SetAtIfNotPresentImpl(arElem, arElem);
    }
};

// src: PDB 1.10.155 (class template BSTSet)
template <class T, template <class> class HashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<T, HashPolicy, BSTScatterTableHeapAllocator> >
{
};

typedef BSTSet<NiPointer<NiNode>, NiNodeSetHashPolicy> DeferredNodeSet;

// The deferred cell nodes awaiting a forced transform (the game's own name for this set is in the comment).
extern DeferredNodeSet ForcedDeferredCellNodes;   // ForcedDeferredCellNodes

// The lock serialising the deferred cell nodes (the game's own name for this lock is in the comment).
extern BSSpinLock DeferredCellNodeLock;   // DeferredCellNodeLock

// src: PDB 1.10.155 (class TaskQueueInterface: the queues and the size)
class TaskQueueInterface
{
public:
    void QueueCellTransformChildTask(NiNode* apNode);

    BSPackedTaskQueue* pQueue;            // 0x0
    BSPackedTaskQueue* pSecondaryQueue;   // 0x8
    BSPackedTaskQueue* pActiveQueue;      // 0x10
};

// The function-local static name checked below and its init guard (DynamicNodeName).
extern BSFixedString DynamicNodeName;
extern unsigned int S20_TaskQueueInterface;
extern char atexit_TaskQueueInterface_QueueCellTransformChildTask_DynamicNodeName;

// atexit, called by its address (the shared map names it atexit).
void atexit_atonexit(void* apFunc);

// src: PC_PDB_2019 0x140d586f0
void TaskQueueInterface::QueueCellTransformChildTask(NiNode* apNode)
{
    AutoMemContext memContext(MC_GAME_SYSTEM, true, 0, 0);
    BSAutoLock<BSSpinLock> lock(DeferredCellNodeLock);

    if ((S20_TaskQueueInterface & 1) == 0)
    {
        S20_TaskQueueInterface |= 1;
        new (&DynamicNodeName) BSFixedString("DynamicNode");
        atexit_atonexit(&atexit_TaskQueueInterface_QueueCellTransformChildTask_DynamicNodeName);
    }

    NiPointer<NiNode> spNode(apNode);
    NiNode* pkParent = spNode ? spNode->GetParent() : nullptr; // Q14: the node's parent, kept for the bytes (the PDB lists no such local); 747 B with it (exact), 747 B without but 283 bytes differ
    if (pkParent && pkParent->m_kName.pData == DynamicNodeName.pData)
        return;

    if (!ForcedDeferredCellNodes.GetIsElement(spNode))
        ForcedDeferredCellNodes.AddElementUnique(spNode);
}
}   // namespace ns_TaskQueueInterface_QueueCellTransformChildTask
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140d597d0  game/misc/TaskQueueInterface.cpp:634
namespace ns_TaskQueueInterface_QueueActorKnockParalyze {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueActorKnockParalyze

// Packs task 0xb with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueActorKnockParalyze(Actor* apActor, bool abAllowDeadActor)
{
    using namespace ns_TaskQueueInterface_QueueActorKnockParalyze;
    using ns_TaskQueueInterface_QueueActorKnockParalyze::GetCurrentThreadId;
    if (!apActor) {
        return;
    }
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0xb;
    task.pTaskDataA[1].pData = apActor;
    task.pTaskDataA[2].bData = abAllowDeadActor;
    _InterlockedIncrement(&apActor->m_uiRefCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d599c0  game/misc/TaskQueueInterface.cpp:654
namespace ns_TaskQueueInterface_QueueActorClearKnock {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	Actor* pActor;
	bool bQueryMobilityForKnockState;
	unsigned char Data[0x80 - 0x11];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Push(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool TaskQueueInterface_bActive_global;
extern unsigned int TaskQueueInterface_ThreadID_global;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = TaskQueueInterface_ThreadID_global;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock ActiveQueueLock_global;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_ACTOR_CLEAR_KNOCK = 0x0c
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueActorClearKnock(Actor* apActor, bool aQueryMobilityForKnockState);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d599c0
void TaskQueueInterface::QueueActorClearKnock(Actor* apActor, bool aQueryMobilityForKnockState)
{
	if (apActor)
	{
		BSPackedTask task;
		task.eType = TASK_ACTOR_CLEAR_KNOCK;
		task.pActor = apActor;
		task.bQueryMobilityForKnockState = aQueryMobilityForKnockState;
		apActor->IncRefCount();
		if (TaskQueueInterface_bActive_global && !IsMainThread())
		{
			bool queued;
			{
				BSAutoLock<BSSpinLock> lock(ActiveQueueLock_global);
				queued = pActiveQueue->Push(task);
			}
			if (queued)
			{
				return;
			}
		}
		TaskUnpackFunc(task);
	}
}
}   // namespace ns_TaskQueueInterface_QueueActorClearKnock

// @f4 0x140d59aa0  game/misc/TaskQueueInterface.cpp:1030
namespace ns_TaskQueueInterface_QueueActorUpdateModel {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern bool TaskQueueInterface_bActive;              // tasks may be queued
extern uint32_t TaskQueueInterface_ThreadID;          // main thread id
extern BSSpinLock ActiveQueueLock;        // task queue lock

}   // namespace ns_TaskQueueInterface_QueueActorUpdateModel

// src: PC_PDB_2019 0x140d59aa0
void TaskQueueInterface::QueueActorUpdateModel(Actor& arActor, unsigned short ausUpdateFlags)
{
    using namespace ns_TaskQueueInterface_QueueActorUpdateModel;
    using ns_TaskQueueInterface_QueueActorUpdateModel::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x4d;
    task.pTaskDataA[1].pData = &arActor;
    task.pTaskDataA[2].uiData = ausUpdateFlags;
    arActor.IncRefCount();
    if (TaskQueueInterface_bActive) {
        const uint32_t uiMainThread = TaskQueueInterface_ThreadID;
        if (uiMainThread != GetCurrentThreadId()) {
        bool bQueued;
        {
            BSAutoLock<BSSpinLock> kLock(ActiveQueueLock);
            bQueued = pActiveQueue->Queue.Push(task);
        }
        if (bQueued)
            return;
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d59b70  game/misc/TaskQueueInterface.cpp:1044
namespace ns_TaskQueueInterface_QueueActorGreetPlayer {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t iBits; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueActorGreetPlayer

// Packs task 0x60 with the form's id (0 without one) and the reference's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueActorGreetPlayer(Actor& arActor, TESTopicInfo* apInfo)
{
    using namespace ns_TaskQueueInterface_QueueActorGreetPlayer;
    using ns_TaskQueueInterface_QueueActorGreetPlayer::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x60;
    const uint32_t formID = apInfo ? apInfo->iFormID : 0;
    task.pTaskDataA[1].uiData = formID;
    task.pTaskDataA[2].uiData = arActor.GetHandle().iBits;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d59d60  game/misc/TaskQueueInterface.cpp:1071
namespace ns_TaskQueueInterface_QueueActorStopCombat {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	HANDLE iBits;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	BSPointerHandle<TESObjectREFR> hRef;
	unsigned char Data[0x80 - 0x0c];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Push(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool TaskQueueInterface_bActive_global;
extern unsigned int TaskQueueInterface_ThreadID_global;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = TaskQueueInterface_ThreadID_global;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock ActiveQueueLock_global;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_ACTOR_STOP_COMBAT = 0x62
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueActorStopCombat(Actor& arActor);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d59d60
void TaskQueueInterface::QueueActorStopCombat(Actor& arActor)
{
	BSPackedTask task;
	task.eType = TASK_ACTOR_STOP_COMBAT;
	task.hRef = arActor.GetHandle();
	if (TaskQueueInterface_bActive_global && !IsMainThread())
	{
		bool queued;
		{
			BSAutoLock<BSSpinLock> lock(ActiveQueueLock_global);
			queued = pActiveQueue->Push(task);
		}
		if (queued)
		{
			return;
		}
	}
	TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorStopCombat

// @f4 0x140d59e30  game/misc/TaskQueueInterface.cpp:1083
namespace ns_TaskQueueInterface_QueueCombatEvent {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueCombatEvent(const uint32_t& a_arg1, uint64_t a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x63 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueCombatEvent(const uint32_t& ahActor, uint64_t apQueuedEvent)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x63;
    task.arg1 = ahActor;
    task.arg2 = apQueuedEvent;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueCombatEvent

// @f4 0x140d5a090  game/misc/TaskQueueInterface.cpp:691
namespace ns_TaskQueueInterface_QueueHavokAdd {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() {
        lock->Unlock();
    }

    BSSpinLock* lock;
};


struct GameEvent {
    uint32_t type;
    uint32_t unk04;
    RefCounted* source;
    RefCounted* target;
    uint32_t value;
    uint32_t unk1c;
    uint32_t extra;
    uint8_t unk24[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk00();
    virtual bool Push(GameEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void TaskQueueInterface_TaskUnpackFunc(GameEvent* event);

struct TaskQueueInterface {
    void TaskQueueInterface_QueueHavokAdd(RefCounted* source, RefCounted* target, uint32_t value, uint32_t extra);

    uint8_t unk00[0x10];
    BSPackedTaskQueue* pActiveQueue;
};

// Sends event 0x10 for source and target, queueing it unless the sink handles it immediately.
void TaskQueueInterface::TaskQueueInterface_QueueHavokAdd(RefCounted* ap3D, RefCounted* apWorld, uint32_t auiGroup, uint32_t aIgnorePart) {
    if (!ap3D) {
        return;
    }
    _InterlockedIncrement(&ap3D->refCount);
    if (apWorld) {
        _InterlockedIncrement(&apWorld->refCount);
    }
    GameEvent task;
    memset(&task, 0, sizeof(task));
    task.type = 0x10;
    task.source = ap3D;
    task.target = apWorld;
    task.value = auiGroup;
    task.extra = aIgnorePart;
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool handled;
            {
                BSAutoLock guard(&ActiveQueueLock);
                handled = pActiveQueue->Push(&task);
            }
            if (handled) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueHavokAdd

// @f4 0x140d5a260  game/misc/TaskQueueInterface.cpp:769
namespace ns_TaskQueueInterface_QueueHavokMotionChange {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    NiAVObject* object;   // +0x08
    uint32_t value;       // +0x10
    uint32_t pad14;
    bool flag;            // +0x18
    uint8_t rest[0x67];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueHavokMotionChange(NiAVObject* a_object, uint32_t a_value, bool a_flag);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x1f with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueHavokMotionChange(NiAVObject* ap3D, uint32_t aeType, bool abForce)
{
    if (!ap3D) {
        return;
    }
    _InterlockedIncrement(&ap3D->m_uiRefCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1f;
    task.object = ap3D;
    task.value = aeType;
    task.flag = abForce;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueHavokMotionChange

// @f4 0x140d5a8c0  game/misc/TaskQueueInterface.cpp:1677
namespace ns_TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest

// Packs task 0x46 with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueHavokCollisionGroupChangeForFlyActionRequest(Actor* apActor, bool abSetting)
{
    using namespace ns_TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest;
    using ns_TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest::GetCurrentThreadId;
    if (!apActor) {
        return;
    }
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x46;
    task.pTaskDataA[1].pData = apActor;
    task.pTaskDataA[2].bData = abSetting;
    _InterlockedIncrement(&apActor->m_uiRefCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5ab40  game/misc/TaskQueueInterface.cpp:1652
namespace ns_TaskQueueInterface_QueueCharConBumperState {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueCharConBumperState

// Packs task 0x44 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueCharConBumperState(Actor& arActor, bool abEnable)
{
    using namespace ns_TaskQueueInterface_QueueCharConBumperState;
    using ns_TaskQueueInterface_QueueCharConBumperState::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x44;
    task.pTaskDataA[1].pData = &arActor;
    task.pTaskDataA[2].bData = abEnable;
    _InterlockedIncrement(&arActor.m_uiRefCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5acd0  game/misc/TaskQueueInterface.cpp:1919
namespace ns_TaskQueueInterface_QueueClothScaleSkinBones {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t iBits; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};


struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject* arg1;   // +0x08
    uint32_t handle;   // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueClothScaleSkinBones(RefObject* a_object, TESObjectREFR* a_ref);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x59 with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueClothScaleSkinBones(RefObject* ar3D, TESObjectREFR* arActor)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x59;
    task.arg1 = ar3D;
    task.handle = arActor->GetHandle().handle.iBits;
    _InterlockedIncrement(&ar3D->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueClothScaleSkinBones

// @f4 0x140d5ae70  game/misc/TaskQueueInterface.cpp:935
namespace ns_TaskQueueInterface_QueueAttachAnimationObject {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct QueuedAnimationObject {
    uint8_t pQueue[0x30];
    volatile long iRefCount;   // +0x30
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    QueuedAnimationObject* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAttachAnimationObject(QueuedAnimationObject* a_arg1);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x72 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueAttachAnimationObject(QueuedAnimationObject* apQueuedAnimObj)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x72;
    task.arg1 = apQueuedAnimObj;
    if (apQueuedAnimObj) {
        _InterlockedIncrement(&apQueuedAnimObj->iRefCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAttachAnimationObject

// @f4 0x140d5b420  game/misc/TaskQueueInterface.cpp:1109
namespace ns_TaskQueueInterface_QueueSet3DNull {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};


struct TargetEvent {
    uint32_t type;
    uint32_t unk04;
    TESObjectREFR* target;
    uint8_t unk10[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk00();
    virtual bool Push(TargetEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void TaskQueueInterface_TaskUnpackFunc(TargetEvent* event);

struct TaskQueueInterface {
    void TaskQueueInterface_QueueSet3DNull(TESObjectREFR* target);

    uint8_t unk00[0x10];
    BSPackedTaskQueue* pActiveQueue;
};

// Sends a type-0x15 event for the target (handled directly when another thread owns the queue).
void TaskQueueInterface::TaskQueueInterface_QueueSet3DNull(TESObjectREFR* apRef) {
    if (!apRef) {
        return;
    }
    TargetEvent task;
    memset(&task, 0, sizeof(task));
    task.type = 0x15;
    task.target = apRef;
    _InterlockedIncrement(&apRef->m_uiRefCount);
    if (apRef->eModelState == MODEL_STATE_LOADED) {
        apRef->eModelState = MODEL_STATE_QUEUED_UNLOAD;
    }
    uint32_t ownerThread;
    if (TaskQueueInterface_bActive && (ownerThread = TaskQueueInterface_ThreadID, ownerThread != GetCurrentThreadId())) {
        bool handled;
        {
            BSAutoLock guard(&ActiveQueueLock);
            handled = pActiveQueue->Push(&task);
        }
        if (handled) {
            return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueSet3DNull

// @f4 0x140d5b5f0  game/misc/TaskQueueInterface.cpp:1152
namespace ns_TaskQueueInterface_QueueSetSwitchnodeIndex {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueSetSwitchnodeIndex

// Packs task 0x86 for an actor reference; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSetSwitchnodeIndex(TESObjectREFR* apRef, unsigned int aIndex)
{
    using namespace ns_TaskQueueInterface_QueueSetSwitchnodeIndex;
    using ns_TaskQueueInterface_QueueSetSwitchnodeIndex::GetCurrentThreadId;
    if (!apRef || !apRef->Get3D()) {
        return;
    }
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x86;
    task.pTaskDataA[1].pData = apRef;
    task.pTaskDataA[2].uiData = aIndex;
    _InterlockedIncrement(&apRef->m_uiRefCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5b6e0  game/misc/TaskQueueInterface.cpp:1168
namespace ns_TaskQueueInterface_QueueObstacleDoorOpenClose {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueObstacleDoorOpenClose

// Packs task 0x17 (or 0x18) with the object; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueObstacleDoorOpenClose(TESObjectREFR* apDoorRef, bool abOpen)
{
    using namespace ns_TaskQueueInterface_QueueObstacleDoorOpenClose;
    using ns_TaskQueueInterface_QueueObstacleDoorOpenClose::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = abOpen ? 0x17 : 0x18;
    task.pTaskDataA[1].pData = apDoorRef;
    if (apDoorRef) {
        _InterlockedIncrement(&apDoorRef->m_uiRefCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5b8a0  game/misc/TaskQueueInterface.cpp:1232
namespace ns_TaskQueueInterface_QueueSetOpenState {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueSetOpenState

// Packs task 0x1a with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap)
{
    using namespace ns_TaskQueueInterface_QueueSetOpenState;
    using ns_TaskQueueInterface_QueueSetOpenState::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x1a;
    task.pTaskDataA[1].pData = apRef;
    task.pTaskDataA[2].bData = abOpen;
    task.pTaskDataA[3].bData = abSnap;
    if (apRef) {
        _InterlockedIncrement(&apRef->m_uiRefCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5bbb0  game/misc/TaskQueueInterface.cpp:1293
namespace ns_TaskQueueInterface_QueueWaterSplashEffects {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueWaterSplashEffects

// Packs task 0x24 with the value and the point; queues it when queuing is on and this is not the owning thread,
// else runs it now.
void TaskQueueInterface::QueueWaterSplashEffects(float afSplashingBodySize, const NiPoint3& aSplashLocation)
{
    using namespace ns_TaskQueueInterface_QueueWaterSplashEffects;
    using ns_TaskQueueInterface_QueueWaterSplashEffects::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x24;
    task.pTaskDataA[1].fData = afSplashingBodySize;
    task.pTaskDataA[2].fData = aSplashLocation.x;
    task.pTaskDataA[3].fData = aSplashLocation.y;
    task.pTaskDataA[4].fData = aSplashLocation.z;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5bca0  game/misc/TaskQueueInterface.cpp:1305
namespace ns_TaskQueueInterface_QueueAddRipple {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueAddRipple

// Packs task 0x25 with the value and the point; queues it when queuing is on and this is not the owning thread,
// else runs it now.
void TaskQueueInterface::QueueAddRipple(float afSize, const NiPoint3& aLocation)
{
    using namespace ns_TaskQueueInterface_QueueAddRipple;
    using ns_TaskQueueInterface_QueueAddRipple::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x25;
    task.pTaskDataA[1].fData = afSize;
    task.pTaskDataA[2].fData = aLocation.x;
    task.pTaskDataA[3].fData = aLocation.y;
    task.pTaskDataA[4].fData = aLocation.z;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5bf40  game/misc/TaskQueueInterface.cpp:731
namespace ns_TaskQueueInterface_QueueActorMoveCharController {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueActorMoveCharController

// Packs task 0x2a with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueActorMoveCharController(Actor* apActor, bool aClearNoSim)
{
    using namespace ns_TaskQueueInterface_QueueActorMoveCharController;
    using ns_TaskQueueInterface_QueueActorMoveCharController::GetCurrentThreadId;
    if (!apActor) {
        return;
    }
    _InterlockedIncrement(&apActor->m_uiRefCount);
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x2a;
    task.pTaskDataA[1].pData = apActor;
    task.pTaskDataA[2].bData = aClearNoSim;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5c020  game/misc/TaskQueueInterface.cpp:751
namespace ns_TaskQueueInterface_QueueActorSetWorldCharController {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueActorSetWorldCharController

// Packs task 0x2b with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueActorSetWorldCharController(Actor* apActor, bhkWorld* apWorld)
{
    using namespace ns_TaskQueueInterface_QueueActorSetWorldCharController;
    using ns_TaskQueueInterface_QueueActorSetWorldCharController::GetCurrentThreadId;
    if (!apActor) {
        return;
    }
    _InterlockedIncrement(&apActor->m_uiRefCount);
    if (apWorld) {
        _InterlockedIncrement(&apWorld->m_uiRefCount);
    }
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x2b;
    task.pTaskDataA[1].pData = apActor;
    task.pTaskDataA[2].pData = apWorld;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5c100  game/misc/TaskQueueInterface.cpp:1343
namespace ns_TaskQueueInterface_QueueDeleteActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueDeleteActiveEffect

// Holds a new reference to the effect, clears its target and packs task 0x2d with it; queues it unless on the owning
// thread, else runs it now.
void TaskQueueInterface::QueueDeleteActiveEffect(ActiveEffect* apEffect)
{
    using namespace ns_TaskQueueInterface_QueueDeleteActiveEffect;
    using ns_TaskQueueInterface_QueueDeleteActiveEffect::GetCurrentThreadId;
    if (!apEffect) {
        return;
    }
    _InterlockedIncrement(&apEffect->uiRefCount);
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x2d;
    task.pTaskDataA[1].pData = apEffect;
    apEffect->ClearTarget();
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5c1d0  game/misc/TaskQueueInterface.cpp:1360
namespace ns_TaskQueueInterface_QueueRemoveSpell {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueRemoveSpell(const uint32_t& a_arg1, uint64_t a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x55 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueRemoveSpell(const uint32_t& ahTargetActor, uint64_t apSpell)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x55;
    task.arg1 = ahTargetActor;
    task.arg2 = apSpell;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveSpell

// @f4 0x140d5c370  game/misc/TaskQueueInterface.cpp:1385
namespace ns_TaskQueueInterface_QueueSetDisplacementSpell {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class SpellItem;
struct AlchemyItem {
    uint8_t unk000[0x1b0];
    SpellItem* data_pAddictionItem;   // +0x1b0
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;           // +0x08
    uint32_t pad0c;
    AlchemyItem* target;  // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetDisplacementSpell(const uint32_t& a_id, AlchemyItem* a_target);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x71 for a loaded target; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSetDisplacementSpell(const uint32_t& ahTargetActor, AlchemyItem* apPotion)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    if (!apPotion || !apPotion->data_pAddictionItem) {
        return;
    }
    task.type = 0x71;
    task.id = ahTargetActor;
    task.target = apPotion;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetDisplacementSpell

// @f4 0x140d5c450  game/misc/TaskQueueInterface.cpp:1402
namespace ns_TaskQueueInterface_QueueNonActorMagicCasterUpdate {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
};


struct ReadLockGuard {
    BSReadWriteLock* target;
    explicit ReadLockGuard(BSReadWriteLock* l) : target(l) { target->LockForRead(); }
    ~ReadLockGuard() { if (target) target->UnlockRead(); }
};

struct ExtraDataList {
    unsigned char unk0[8];
    BaseExtraList ExtraData;
    unsigned char unk10[0x17];
    BSReadWriteLock ExtraRWLock;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};


class TESObjectREFR {
public:
    unsigned char unk0[0x100];
    ExtraDataList* spExtraList;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

extern bool TESObjectREFR_IsCellAttached(TESObjectREFR* r);

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h;
    unsigned int unk0C;
    float f;
    unsigned char unk14[0x6C];
};

struct BSPackedTaskQueue {
    virtual void vf0();
    virtual bool Push(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    BSPackedTaskQueue* pActiveQueue;

    void QueueNonActorMagicCasterUpdate(TESObjectREFR& refr, float f);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5c450
void TaskQueueInterface::QueueNonActorMagicCasterUpdate(TESObjectREFR& arCaster, float aDelta) {
    BSExtraData* ed;
    {
        ExtraDataList* eh = arCaster.spExtraList;
        ReadLockGuard guard(&eh->ExtraRWLock);
        ed = eh->ExtraData.GetExtraData(EXTRA_MAGICCASTER);
    }
    if (!ed || !TESObjectREFR_IsCellAttached(&arCaster)) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x73;
    task.h = arCaster.GetHandle();
    task.f = aDelta;
    if (TaskQueueInterface_bActive) {
        unsigned long tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = pActiveQueue->Push(task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueNonActorMagicCasterUpdate

// @f4 0x140d5c6e0  game/misc/TaskQueueInterface.cpp:1445
namespace ns_TaskQueueInterface_QueueAttachDetachCastingAudioVisuals {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueAttachDetachCastingAudioVisuals

// Packs task 0x32 with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueAttachDetachCastingAudioVisuals(Actor* apActor, MagicSystem::CastingSource aeSource, bool abAttach, bool abFresh)
{
    using namespace ns_TaskQueueInterface_QueueAttachDetachCastingAudioVisuals;
    using ns_TaskQueueInterface_QueueAttachDetachCastingAudioVisuals::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x32;
    task.pTaskDataA[1].pData = apActor;
    task.pTaskDataA[2].uiData = aeSource;
    task.pTaskDataA[4].bData = abFresh;
    task.pTaskDataA[3].bData = abAttach;
    if (apActor) {
        _InterlockedIncrement(&apActor->m_uiRefCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5c7d0  game/misc/TaskQueueInterface.cpp:1462
namespace ns_TaskQueueInterface_QueueClearShaderReferenceEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct NiAVObject {
    uint64_t unk00;
    volatile long m_uiRefCount;   // +0x08
};

class ShaderReferenceEffect {
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void IsInterfaceEffect();
    virtual void SetInterfaceEffect();
    virtual void GetStackable();
    virtual void GetStackableMatch();
    virtual void Push();
    virtual void Pop();
    virtual void HandleDeferredDeleteImpl();
    virtual void Init();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell();
    virtual void UpdatePosition();
    virtual NiAVObject* GetAttachRoot();   // +0x208

    uint8_t pSecondaryQueue[0x30];
    uint32_t hTarget;      // +0x38
    uint8_t unk3c[0xf0 - 0x3c];
    TESEffectShader* pEffectData;        // +0xf0
    BSEffectShaderData* pEffectShaderData;         // +0xf8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t value;      // +0x08
    uint32_t pad0c;
    void* first;         // +0x10
    void* second;        // +0x18
    NiAVObject* counted;   // +0x20
    uint8_t rest[0x58];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueClearShaderReferenceEffect(ShaderReferenceEffect* a_source);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x34 from the source (with a new reference to its counted object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueClearShaderReferenceEffect(ShaderReferenceEffect* apHitEffect)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x34;
    task.value = apHitEffect->hTarget;
    task.first = apHitEffect->pEffectShaderData;
    task.second = apHitEffect->pEffectData;
    NiAVObject* pattachRoot = apHitEffect->GetAttachRoot();
    if (pattachRoot) {
        _InterlockedIncrement(&pattachRoot->m_uiRefCount);
    }
    task.counted = pattachRoot;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueClearShaderReferenceEffect

// @f4 0x140d5c8c0  game/misc/TaskQueueInterface.cpp:1478
namespace ns_TaskQueueInterface_QueueForceWeather {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint64_t arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueForceWeather(uint64_t a_arg1, bool a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x35 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueForceWeather(uint64_t apWeather, bool abOverride)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x35;
    task.arg1 = apWeather;
    task.arg2 = abOverride;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueForceWeather

// @f4 0x140d5c990  game/misc/TaskQueueInterface.cpp:1492
namespace ns_TaskQueueInterface_QueueKillHazard {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueKillHazard(Hazard* a_hazard);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x36 with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueKillHazard(Hazard* apHazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x36;
    task.handle = GetHazardHandle(apHazard).handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueKillHazard

// @f4 0x140d5ca80  game/misc/TaskQueueInterface.cpp:1505
namespace ns_TaskQueueInterface_QueueInitializeHazard3D {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueInitializeHazard3D(Hazard* a_hazard);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x37 with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueInitializeHazard3D(Hazard* apHazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x37;
    task.handle = GetHazardHandle(apHazard).handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueInitializeHazard3D

// @f4 0x140d5cc60  game/misc/TaskQueueInterface.cpp:1532
namespace ns_TaskQueueInterface_QueueUpdateHazardLight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    float value;       // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueUpdateHazardLight(Hazard* a_hazard, float a_value);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x39 with the hazard's handle and the value; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueUpdateHazardLight(Hazard* apHazard, float aDelta)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x39;
    task.handle = GetHazardHandle(apHazard).handle.handle;
    task.value = aDelta;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueUpdateHazardLight

// @f4 0x140d5cd70  game/misc/TaskQueueInterface.cpp:1546
namespace ns_TaskQueueInterface_QueueDetachHazardLight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueDetachHazardLight(Hazard* a_hazard);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x3a with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueDetachHazardLight(Hazard* apHazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3a;
    task.handle = GetHazardHandle(apHazard).handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueDetachHazardLight

// @f4 0x140d5ce60  game/misc/TaskQueueInterface.cpp:1558
namespace ns_TaskQueueInterface_QueueActorSetFlyState {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueActorSetFlyState

// Packs task 0x3c with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueActorSetFlyState(Actor* apActor, FLY_STATE aeFlyState)
{
    using namespace ns_TaskQueueInterface_QueueActorSetFlyState;
    using ns_TaskQueueInterface_QueueActorSetFlyState::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x3c;
    task.pTaskDataA[1].pData = apActor;
    task.pTaskDataA[2].uiData = aeFlyState;
    if (apActor) {
        _InterlockedIncrement(&apActor->m_uiRefCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5cf30  game/misc/TaskQueueInterface.cpp:1573
namespace ns_TaskQueueInterface_QueueRemoveDecal {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueRemoveDecal

// Packs task 0x3d with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueRemoveDecal(unsigned int auiEffectID, bool abPermanent)
{
    using namespace ns_TaskQueueInterface_QueueRemoveDecal;
    using ns_TaskQueueInterface_QueueRemoveDecal::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x3d;
    task.pTaskDataA[1].uiData = auiEffectID;
    task.pTaskDataA[2].bData = abPermanent;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5d000  game/misc/TaskQueueInterface.cpp:1585
namespace ns_TaskQueueInterface_QueueRemoveAllDecals {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    union {
        bool b;
        uint32_t u;
        void* p;
    } arg0;                  // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueTask(bool a_arg);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x3e with its argument; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueTask(bool abSkipPermanent)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3e;
    task.arg0.b = abSkipPermanent;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveAllDecals

// @f4 0x140d5d250  game/misc/TaskQueueInterface.cpp:1622
namespace ns_TaskQueueInterface_QueueSetRagdollPhysicsWorld {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueSetRagdollPhysicsWorld

// Packs task 0x42 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSetRagdollPhysicsWorld(Actor* apActor, bhkWorld* apWorld)
{
    using namespace ns_TaskQueueInterface_QueueSetRagdollPhysicsWorld;
    using ns_TaskQueueInterface_QueueSetRagdollPhysicsWorld::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x42;
    task.pTaskDataA[1].pData = apActor;
    task.pTaskDataA[2].pData = apWorld;
    if (apActor) {
        _InterlockedIncrement(&apActor->m_uiRefCount);
    }
    if (apWorld) {
        _InterlockedIncrement(&apWorld->m_uiRefCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5d330  game/misc/TaskQueueInterface.cpp:1638
namespace ns_TaskQueueInterface_QueueAddRagdollToWorld {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueAddRagdollToWorld

// Packs task 0x43 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueAddRagdollToWorld(Actor* apActor)
{
    using namespace ns_TaskQueueInterface_QueueAddRagdollToWorld;
    using ns_TaskQueueInterface_QueueAddRagdollToWorld::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x43;
    task.pTaskDataA[1].pData = apActor;
    if (apActor) {
        _InterlockedIncrement(&apActor->m_uiRefCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5d3f0  game/misc/TaskQueueInterface.cpp:1665
namespace ns_TaskQueueInterface_QueueShow1stPerson {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueShow1stPerson

// Packs task 0x45 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueShow1stPerson(bool abShow1stPerson)
{
    using namespace ns_TaskQueueInterface_QueueShow1stPerson;
    using ns_TaskQueueInterface_QueueShow1stPerson::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x45;
    task.pTaskDataA[1].bData = abShow1stPerson;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5d570  game/misc/TaskQueueInterface.cpp:1755
namespace ns_TaskQueueInterface_QueueRemoveTempEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueRemoveTempEffect

// Packs task 0x49 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueRemoveTempEffect(BSTempEffect* apEffect)
{
    using namespace ns_TaskQueueInterface_QueueRemoveTempEffect;
    using ns_TaskQueueInterface_QueueRemoveTempEffect::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x49;
    task.pTaskDataA[1].pData = apEffect;
    _InterlockedIncrement(&apEffect->m_uiRefCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5d630  game/misc/TaskQueueInterface.cpp:1768
namespace ns_TaskQueueInterface_QueueDetachTempEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueDetachTempEffect

// Packs task 0x4e with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueDetachTempEffect(BSTempEffect* apEffect)
{
    using namespace ns_TaskQueueInterface_QueueDetachTempEffect;
    using ns_TaskQueueInterface_QueueDetachTempEffect::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x4e;
    task.pTaskDataA[1].pData = apEffect;
    _InterlockedIncrement(&apEffect->m_uiRefCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5d960  game/misc/TaskQueueInterface.cpp:1795
namespace ns_TaskQueueInterface_QueueRemovePerk {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t iBits; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueRemovePerk

// Packs task 0x50 with the object, the flag and the reference's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueRemovePerk(Actor* apActor, BGSPerk* apPerk, bool abTemporary)
{
    using namespace ns_TaskQueueInterface_QueueRemovePerk;
    using ns_TaskQueueInterface_QueueRemovePerk::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x50;
    task.pTaskDataA[1].pData = apPerk;
    task.pTaskDataA[2].bData = abTemporary;
    task.pTaskDataA[3].uiData = apActor->GetHandle().iBits;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5dcf0  game/misc/TaskQueueInterface.cpp:1858
namespace ns_TaskQueueInterface_QueueActorDisarm {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueActorDisarm

// Packs task 0x53 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueActorDisarm(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > ahTarget, BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > ahAttacker)
{
    using namespace ns_TaskQueueInterface_QueueActorDisarm;
    using ns_TaskQueueInterface_QueueActorDisarm::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x53;
    task.pTaskDataA[1].uiData = ahTarget.iBits;
    task.pTaskDataA[2].uiData = ahAttacker.iBits;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5ddc0  game/misc/TaskQueueInterface.cpp:1871
namespace ns_TaskQueueInterface_QueueWeaponKillForce {
class SpellItem;
class VATSCommand;
class TESAmmo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};


// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (looks a reference up by its handle)
// Q14: the handle is taken by value, so the lookup reads a copy of it on the stack; taken by const reference, the
// address of the handle inside the caller's object goes to the lookup and the stack copy is missing.
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> ahHandle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spref);
    return spref;
}

// src: PC_PDB_2019 (DamageImpactData; 0x40 bytes at the start of HitData)
// src: modding-community layout (location, normal and velocity as 16-byte vectors, then the collision object)
class __declspec(align(16)) DamageImpactData
{
public:
    float fLocationX, fLocationY, fLocationZ, fLocationW;   // 00
    float fNormalX, fNormalY, fNormalZ, fNormalW;           // 10
    float fVelocityX, fVelocityY, fVelocityZ, fVelocityW;   // 20
    bhkNPCollisionObject* spCollisionObject;                                // 30  NiPointer<bhkNPCollisionObject>
};


// src: PC_PDB_2019 (HitData; 0xe0 bytes, the members with their names; enum and smart pointer members are written
// as their plain value types)
class HitData
{
public:
    // src: PC_PDB_2019 0x140fbde80
    HitData(const HitData& arHitData);

    // Hit data is allocated from the game heap.
    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    DamageImpactData ImpactData;                       // 00
    BSPointerHandle<Actor> hAggressor;                 // 40
    BSPointerHandle<Actor> hTarget;                    // 44
    BSPointerHandle<TESObjectREFR> hSourceRef;         // 48
    BGSAttackData* spAttackData;                       // 50  NiPointer<BGSAttackData>
    BGSObjectInstanceT<TESObjectWEAP> Weapon;          // 58
    SpellItem* pCriticalEffect;                        // 68
    SpellItem* pHitEffect;                             // 70
    VATSCommand* spVATSCommand;                        // 78  BSTSmartPointer<VATSCommand>
    const TESAmmo* pAmmo;                              // 80
    void* pDamageTypesA;                               // 88  BSTArray of damage types and their values
    float fHealthDamage;                               // 90
    float fTotalDamage;                                // 94
    float fPhysicalDamage;                             // 98
    float fTargetedLimbDamage;                         // 9c
    float fPercentBlocked;                             // a0
    float fResistedPhysicalDamage;                     // a4
    float fResistedTypedDamage;                        // a8
    int eStagger;                                      // ac  STAGGER_MAGNITUDE
    float fSneakAttackBonus;                           // b0
    float fBonusHealthDamageMult;                      // b4
    float fPushBack;                                   // b8
    float fReflectedDamage;                            // bc
    float fCriticalDamageMult;                         // c0
    unsigned int uiFlags;                              // c4
    unsigned int EquipIndex;                           // c8  BGSEquipIndex
    unsigned int uiMaterial;                           // cc
    int eDamageLimb;                                   // d0  BGSBodyPartDefs::LIMB_ENUM
};

static_assert(sizeof(HitData) == 0xe0, "HitData is 0xe0 bytes");

// src: PC_PDB_2019 (struct BSPackedTask)
// src: reasoned layout (0x80 bytes, as the clearing of a task shows: the task type at 00, then fifteen 8-byte
// argument slots)
struct BSPackedTask
{
    // src: reasoned name (task type 0x54, the force of a weapon kill)
    enum { kWeaponKillForce = 0x54 };

    union Argument
    {
        HitData* pHitData;
        bool bValue;
    };

    uint32_t eType;             // 00
    Argument Arguments[15];     // 08
};

static_assert(sizeof(BSPackedTask) == 0x80, "BSPackedTask is 0x80 bytes");


// src: PC_PDB_2019 (BSPackedTaskQueue, the class of the three queues of TaskQueueInterface)
// src: reasoned layout (a message queue of packed tasks)
class BSPackedTaskQueue : public BSTMessageQueue<BSPackedTask>
{
};

// src: reasoned name (the lock policy of the queue's guard: locks through BSSpinLock::Lock and releases with the
// engine's unlock written out in place, which drops the count and clears the owner when it reaches zero)
template <class T>
struct InlineUnlockPolicy
{
    static void Lock(T& arLock) { arLock.Lock(); }
    static void Unlock(T& arLock)
    {
        const uint32_t uiCount = arLock.lockCount;
        const uint32_t uiRemaining = uiCount - 1;
        if (uiRemaining == 0)
        {
            arLock.owningThread = uiRemaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&arLock.lockCount,
                static_cast<long>(uiRemaining), static_cast<long>(uiCount));
        }
        else
        {
            _InterlockedDecrement((long*)&arLock.lockCount);
        }
    }
};

extern "C" bool TaskQueueInterface_bActive;              // when clear, every task runs at once instead of being queued
extern "C" unsigned int TaskQueueInterface_ThreadID;      // id of the thread on which tasks run at once instead of being queued
extern "C" BSSpinLock ActiveQueueLock;        // ActiveQueueLock: guards the active queue

// src: PC_PDB_2019 (TaskQueueInterface; 0x18 bytes)
class TaskQueueInterface
{
public:
    void QueueWeaponKillForce(const HitData& arHitData);

    // src: PC_PDB_2019 0x140d60440
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    // src: reasoned name (puts a task on the active queue; the task runs at once instead when tasks are not
    // queued, on the thread with the stored id, or when the queue does not take it)
    void QueueTask(const BSPackedTask& arTask)
    {
        bool bQueued = false;
        if (TaskQueueInterface_bActive) {
            // Q14: the thread id is read into a local inside the flag test, before the call; compared in place it
            // is read after GetCurrentThreadId returns, and read into a local ahead of the flag test the register
            // that holds it is saved in the prologue instead of around the call.
            const unsigned int uiTaskThreadID = TaskQueueInterface_ThreadID;
            if (uiTaskThreadID != GetCurrentThreadId()) {
                // Hold the lock of the active queue while the task is put on it.
                BSAutoLock<BSSpinLock, InlineUnlockPolicy> lock(ActiveQueueLock);
                bQueued = pActiveQueue->Push(arTask);
            }
        }
        if (!bQueued)
            TaskUnpackFunc(arTask);
    }

    BSPackedTaskQueue* pQueue;              // 00
    BSPackedTaskQueue* pSecondaryQueue;     // 08
    BSPackedTaskQueue* pActiveQueue;        // 10
};

// src: PC_PDB_2019 0x140d5ddc0
// Queues the force of a weapon kill: the task carries a copy of the hit and whether its source is a projectile.
void TaskQueueInterface::QueueWeaponKillForce(const HitData& arHitData)
{
    // Start from a cleared task of the weapon kill force type.
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.eType = BSPackedTask::kWeaponKillForce;
    // The task keeps its own copy of the hit.
    task.Arguments[0].pHitData = new HitData(arHitData);
    // Look up the source of the hit and note whether it is a projectile.
    // Q14: the looked-up pointer is handed by value to a second holder that owns the release; one owning holder
    // handed straight to the lookup is re-read from the stack before the release and takes other saved registers.
    BSScopedHandleRef<TESObjectREFR> spsourceRef(LookupRefByHandle(arHitData.hSourceRef));
    task.Arguments[1].bValue = spsourceRef && spsourceRef->IsProjectile();
    QueueTask(task);
}
}   // namespace ns_TaskQueueInterface_QueueWeaponKillForce

// @f4 0x140d5df60  game/misc/TaskQueueInterface.cpp:1889
namespace ns_TaskQueueInterface_QueueSwapTextures {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    BSGeometry* arg1;   // +0x08
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSwapTextures(BSGeometry* a_arg1, uint64_t a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x5a with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSwapTextures(BSGeometry* apGeom, uint64_t apTextureSet)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5a;
    task.arg1 = apGeom;
    task.arg2 = apTextureSet;
    _InterlockedIncrement(&apGeom->m_uiRefCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSwapTextures

// @f4 0x140d5e030  game/misc/TaskQueueInterface.cpp:1930
namespace ns_TaskQueueInterface_QueueCullPlayerGeometry {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct UIMessage {
    uint32_t type;
    uint32_t unk04;
    bool first;
    uint8_t unk09[7];
    bool second;
    uint8_t unk11[0x6f];
};

extern bool TaskQueueInterface_bActive;
extern DWORD TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

class BSPackedTaskQueue {
public:
    virtual void Unk00();
    virtual bool Push(UIMessage* message);
};

void TaskQueueInterface_TaskUnpackFunc(UIMessage* message);

struct TaskQueueInterface {
    void TaskQueueInterface_QueueCullPlayerGeometry(bool first, bool second);

    uint8_t unk00[0x10];
    BSPackedTaskQueue* pActiveQueue;
};

// Sends message 0x5b, queued from other threads.
void TaskQueueInterface::TaskQueueInterface_QueueCullPlayerGeometry(bool abFirstPerson, bool abCull) {
    UIMessage task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5b;
    task.first = abFirstPerson;
    task.second = abCull;
    if (TaskQueueInterface_bActive) {
        DWORD owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
        bool posted;
        {
            BSAutoLock lock(&ActiveQueueLock);
            posted = pActiveQueue->Push(&task);
        }
        if (posted) {
            return;
        }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueCullPlayerGeometry

// @f4 0x140d5e100  game/misc/TaskQueueInterface.cpp:1944
namespace ns_TaskQueueInterface_QueueVATSEffectHighlight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Counted0 { volatile long refCount; };
struct Counted8 { uint64_t pQueue; volatile long refCount; };

template <class T>
struct Ptr {
    Ptr(const Ptr& a_other) : ptr(a_other.ptr) {}
    T* ptr;
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Counted0* first;    // +0x08
    Counted8* second;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueVATSEffectHighlight(Counted0* const& a_first, Counted8* const& a_second);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x5c with new references to both objects; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueVATSEffectHighlight(Counted0* const& arspTarget, Counted8* const& aspOccluder)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5c;
    if (arspTarget) {
        _InterlockedIncrement(&arspTarget->refCount);
    }
    task.first = arspTarget;
    if (aspOccluder) {
        _InterlockedIncrement(&aspOccluder->refCount);
    }
    task.second = aspOccluder;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueVATSEffectHighlight

// @f4 0x140d5e380  game/misc/TaskQueueInterface.cpp:1989
namespace ns_TaskQueueInterface_QueueTintScenegraph {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject* arg1;   // +0x08
    float f0;        // +0x10
    uint32_t pad14;
    float f1;        // +0x18
    uint32_t pad1c;
    float f2;        // +0x20
    uint32_t pad24;
    float f3;        // +0x28
    uint8_t rest[0x54];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueTintScenegraph(RefObject* a_object, const NiColorA* a_values);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x5f with the object and four values; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueTintScenegraph(RefObject* apRoot, const NiColorA* arColor)
{
    if (!apRoot) {
        return;
    }
    _InterlockedIncrement(&apRoot->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5f;
    task.arg1 = apRoot;
    task.f0 = arColor->r;
    task.f1 = arColor->g;
    task.f2 = arColor->b;
    task.f3 = arColor->a;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueTintScenegraph

// @f4 0x140d5e550  game/misc/TaskQueueInterface.cpp:2022
namespace ns_TaskQueueInterface_QueueShowPipboy {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueShowPipboy

// Packs task 0x65 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueShowPipboy(DEFAULT_OBJECT aeAnimType)
{
    using namespace ns_TaskQueueInterface_QueueShowPipboy;
    using ns_TaskQueueInterface_QueueShowPipboy::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x65;
    task.pTaskDataA[1].uiData = aeAnimType;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5e790  game/misc/TaskQueueInterface.cpp:2049
namespace ns_TaskQueueInterface_QueueSetTimeSlowdown {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueSetTimeSlowdown

// Packs task 0x68 with two values; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSetTimeSlowdown(float afTimeMult, float afPlayerMult)
{
    using namespace ns_TaskQueueInterface_QueueSetTimeSlowdown;
    using ns_TaskQueueInterface_QueueSetTimeSlowdown::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x68;
    task.pTaskDataA[1].fData = afTimeMult;
    task.pTaskDataA[2].fData = afPlayerMult;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5e930  game/misc/TaskQueueInterface.cpp:2089
namespace ns_TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };


extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals

// Packs task 0x6a with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR* apFurniture, bool abForceFurnitureUpdate, BGSInventoryItem* apTempItemToAdd, bool abHideCore, bool abRevealFurniture)
{
    using namespace ns_TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals;
    using ns_TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x6a;
    task.pTaskDataA[1].pData = apFurniture;
    task.pTaskDataA[2].bData = abForceFurnitureUpdate;
    task.pTaskDataA[3].pData = apTempItemToAdd;
    task.pTaskDataA[4].bData = abHideCore;
    task.pTaskDataA[5].bData = abRevealFurniture;
    if (apFurniture) {
        _InterlockedIncrement(&apFurniture->m_uiRefCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5ea30  game/misc/TaskQueueInterface.cpp:2109
namespace ns_TaskQueueInterface_QueueAddFollower {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueAddFollower

// Packs task 0x6b with two ids and a value; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueAddFollower(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > ahLeader, BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > ahFollower, float afIntendedDistance)
{
    using namespace ns_TaskQueueInterface_QueueAddFollower;
    using ns_TaskQueueInterface_QueueAddFollower::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x6b;
    task.pTaskDataA[1].uiData = ahLeader.iBits;
    task.pTaskDataA[2].uiData = ahFollower.iBits;
    task.pTaskDataA[3].fData = afIntendedDistance;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5ebd0  game/misc/TaskQueueInterface.cpp:2137
namespace ns_TaskQueueInterface_QueueCallForHelp {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t iBits; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueCallForHelp

// Packs task 0x6d with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueCallForHelp(Actor* apActor, Crime* apCrime)
{
    using namespace ns_TaskQueueInterface_QueueCallForHelp;
    using ns_TaskQueueInterface_QueueCallForHelp::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x6d;
    task.pTaskDataA[1].uiData = apActor->GetHandle().iBits;
    task.pTaskDataA[2].pData = apCrime;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5ecb0  game/misc/TaskQueueInterface.cpp:2152
namespace ns_TaskQueueInterface_QueueAddActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueAddActiveEffect

// Packs task 0x6e with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueAddActiveEffect(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahTarget, ActiveEffect& arEffect)
{
    using namespace ns_TaskQueueInterface_QueueAddActiveEffect;
    using ns_TaskQueueInterface_QueueAddActiveEffect::GetCurrentThreadId;
    _InterlockedIncrement(&arEffect.uiRefCount);
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x6e;
    task.pTaskDataA[1].uiData = ahTarget.iBits;
    task.pTaskDataA[2].pData = &arEffect;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5ed80  game/misc/TaskQueueInterface.cpp:2169
namespace ns_TaskQueueInterface_QueueRemoveActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct ActiveEffect {
    bool TestFlag(uint32_t a_bit) const { return ((uiFlags >> a_bit) & 1) != 0; }

    uint64_t unk00;
    volatile long uiRefCount;   // +0x08
    uint8_t unk0c[0x84 - 0x0c];
    uint32_t uiFlags;           // +0x84
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;         // +0x08
    uint32_t pad0c;
    ActiveEffect* object;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueRemoveActiveEffect(const uint32_t& a_id, ActiveEffect& a_object);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Marks the object queued (flag bit 30) and packs task 0x6f once; queues it unless on the owning thread, else runs it.
void TaskQueueInterface::QueueRemoveActiveEffect(const uint32_t& ahTarget, ActiveEffect& arEffect)
{
    if (arEffect.TestFlag(30)) {
        return;
    }
    arEffect.uiFlags |= ::ActiveEffect::QUEUED_FOR_REMOVAL;
    _InterlockedIncrement(&arEffect.uiRefCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6f;
    task.id = ahTarget;
    task.object = &arEffect;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveActiveEffect

// @f4 0x140d5f040  game/misc/TaskQueueInterface.cpp:2232
namespace ns_TaskQueueInterface_QueueReplaceHeadPart {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueReplaceHeadPart

// Packs task 0x75 with the id and two pointers; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueReplaceHeadPart(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > ahActor, BGSHeadPart* apOldPart, BGSHeadPart* apNewPart)
{
    using namespace ns_TaskQueueInterface_QueueReplaceHeadPart;
    using ns_TaskQueueInterface_QueueReplaceHeadPart::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x75;
    task.pTaskDataA[1].uiData = ahActor.iBits;
    task.pTaskDataA[2].pData = apOldPart;
    task.pTaskDataA[3].pData = apNewPart;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5f820  game/misc/TaskQueueInterface.cpp:2377
namespace ns_TaskQueueInterface_QueueSetLightState {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueSetLightState

// Packs task 0x79 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSetLightState(TESObjectREFR& arRef, bool abValue)
{
    using namespace ns_TaskQueueInterface_QueueSetLightState;
    using ns_TaskQueueInterface_QueueSetLightState::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x79;
    task.pTaskDataA[1].pData = &arRef;
    task.pTaskDataA[2].bData = abValue;
    _InterlockedIncrement(&arRef.m_uiRefCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5f8f0  game/misc/TaskQueueInterface.cpp:2396
namespace ns_TaskQueueInterface_QueueAddOrRemoveLight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t iBits; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueAddOrRemoveLight

// Packs task 0x7a with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueAddOrRemoveLight(TESObjectREFR& arRef, bool aAdd, bool aMagic)
{
    using namespace ns_TaskQueueInterface_QueueAddOrRemoveLight;
    using ns_TaskQueueInterface_QueueAddOrRemoveLight::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x7a;
    task.pTaskDataA[1].uiData = arRef.GetHandle().iBits;
    task.pTaskDataA[2].bData = aAdd;
    task.pTaskDataA[3].bData = aMagic;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d5f9e0  game/misc/TaskQueueInterface.cpp:2410
namespace ns_TaskQueueInterface_QueueProjectileCombatHit {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() {
        lock->Unlock();
    }

    BSSpinLock* lock;
};

struct HandleObject {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct GameEvent {
    uint32_t type;
    uint32_t unk04;
    HandleObject* source;
    HandleObject* target;
    uint8_t unk18[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk00();
    virtual bool Push(GameEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void TaskQueueInterface_TaskUnpackFunc(GameEvent* event);

struct TaskQueueInterface {
    void TaskQueueInterface_QueueProjectileCombatHit(HandleObject* source, HandleObject* target);

    uint8_t unk00[0x10];
    BSPackedTaskQueue* pActiveQueue;
};

// Sends event 0x7b for source and target, queueing it unless the sink handles it immediately.
void TaskQueueInterface::TaskQueueInterface_QueueProjectileCombatHit(HandleObject* arCollider, HandleObject* apCollidee) {
    GameEvent task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7b;
    task.source = arCollider;
    task.target = apCollidee;
    _InterlockedIncrement(&arCollider->refCount);
    if (apCollidee) {
        _InterlockedIncrement(&apCollidee->refCount);
    }
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool handled;
            {
                BSAutoLock guard(&ActiveQueueLock);
                handled = pActiveQueue->Push(&task);
            }
            if (handled) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueProjectileCombatHit

// @f4 0x140d5fac0  game/misc/TaskQueueInterface.cpp:2430
namespace ns_TaskQueueInterface_QueueApplyMaterialSwap {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueApplyMaterialSwap

// Packs task 0x7c with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueApplyMaterialSwap(NiAVObject* apRoot, BGSMaterialSwap* apSwapToApply, float aRemappingIndex, bool aUncullAfter, bool aForceUpgradeAfter)
{
    using namespace ns_TaskQueueInterface_QueueApplyMaterialSwap;
    using ns_TaskQueueInterface_QueueApplyMaterialSwap::GetCurrentThreadId;
    BSPackedTask task;
    task.pTaskDataA[0].uiData = 0x7c;
    task.pTaskDataA[1].pData = apRoot;
    task.pTaskDataA[2].pData = apSwapToApply;
    task.pTaskDataA[3].fData = aRemappingIndex;
    task.pTaskDataA[4].bData = aUncullAfter;
    task.pTaskDataA[5].bData = aForceUpgradeAfter;
    _InterlockedIncrement(&apRoot->m_uiRefCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = pActiveQueue->Queue.Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}


// @f4 0x140d60040  game/misc/TaskQueueInterface.cpp:2522
namespace ns_TaskQueueInterface_QueueProjectile3DLoaded {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	HANDLE iBits;
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool TaskQueueInterface_bActive;
extern unsigned int TaskQueueInterface_ThreadID;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = TaskQueueInterface_ThreadID;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock ActiveQueueLock;

}   // namespace ns_TaskQueueInterface_QueueProjectile3DLoaded

// src: PC_PDB_2019 0x140d60040
void TaskQueueInterface::QueueProjectile3DLoaded(Projectile* apProjectileRef)
{
    using namespace ns_TaskQueueInterface_QueueProjectile3DLoaded;
	if (apProjectileRef)
	{
		BSPackedTask task;
		task.pTaskDataA[0].uiData = TASK_PROJECTILE_3D_LOADED;
		task.pTaskDataA[1].uiData = apProjectileRef->GetHandle().iBits;
		if (TaskQueueInterface_bActive && !IsMainThread())
		{
			bool queued;
			{
				BSAutoLock<BSSpinLock> lock(ActiveQueueLock);
				queued = pActiveQueue->Queue.Push(task);
			}
			if (queued)
			{
				return;
			}
		}
		TaskUnpackFunc(task);
	}
}


// @f4 0x140d602c0  game/misc/TaskQueueInterface.cpp:2557
// src: PC_PDB_2019 TaskQueueInterface::Shutdown

namespace BSJobs {
class JobList {
public:
    ~JobList();
};
}


struct TaskQueueEntry {
    NiRefObject* ptr;
    TaskQueueEntry* next;
};

struct TaskQueueMap {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    uint64_t pad18;
    TaskQueueEntry* entries;
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern TaskQueueMap ForcedDeferredCellNodes_at_8;
extern BSJobs::JobList* pSJobList;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
void BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy(void* a, void* b);
}

struct AutoMemContext {
    uint32_t prev;
    AutoMemContext(uint32_t ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoMemContext() { etMemContextS = prev; }
};

static inline void FreeMemory(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

void TaskQueueInterface::Shutdown()
{
    AutoMemContext ctx(0x57);

    if (ForcedDeferredCellNodes_at_8.entries) {
        uint32_t count = ForcedDeferredCellNodes_at_8.capacity;
        TaskQueueEntry* entry = ForcedDeferredCellNodes_at_8.entries;
        while (count--) {
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy(entry, entry);
                NiRefObject* obj = entry->ptr;
                entry->next = 0;
                if (obj) {
                    obj->DecRefCount();
                }
            }
            ++entry;
        }
        FreeMemory(ForcedDeferredCellNodes_at_8.entries);
        ForcedDeferredCellNodes_at_8.entries = 0;
        ForcedDeferredCellNodes_at_8.capacity = 0;
    } else {
        ForcedDeferredCellNodes_at_8.capacity = 0;
    }
    ForcedDeferredCellNodes_at_8.freeCount = 0;
    ForcedDeferredCellNodes_at_8.lastFree = 0;

    BSJobs::JobList* jobList = pSJobList;
    if (jobList) {
        jobList->~JobList();
        FreeMemory(jobList);
        pSJobList = 0;
    }

    void* aux = TaskQueueInterface_pInstance;
    if (aux) {
        FreeMemory(aux);
    }
    TaskQueueInterface_pInstance = 0;
}

// @f4 0x140d64280  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor {
struct Element { void* pPtr; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct BSAnimationGraphManager {
    char field_00[0x40];
    ElementList spGraphA;
    char field_58[0x70];
    BSSpinLock slUpdateLock;
    void ForEachAnimationGraph(void* context);
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_AddRagdollToWorldFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager::ForEachAnimationGraph(void* arFunctor)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&slUpdateLock);
        uint32_t result = 1;
        for (uint32_t uigraph = 0; uigraph < spGraphA.base.size && result == 1; ++uigraph)
            result = RagdollSystemUtils_AddRagdollToWorldFunctor_operator_call(arFunctor, &spGraphA.begin()[uigraph]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor
