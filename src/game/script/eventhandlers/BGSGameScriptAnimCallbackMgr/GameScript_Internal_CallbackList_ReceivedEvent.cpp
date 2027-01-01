#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// The game heap: a static buffer that is set up on first use.
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game routes the global delete to its own heap.
inline void __cdecl operator delete(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

// A reference count kept inside the object.
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

// A smart pointer to a BSIntrusiveRefCounted object.
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue
    };
}

namespace BSScript
{
    class Object;

    // The type of a script value; the low dword holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool
        };

        TypeInfo() {}
        TypeInfo(RawType eType) : uiRawType(0) { *reinterpret_cast<RawType*>(&uiRawType) = eType; }

        uint64_t uiRawType;
    };

    // A script value.
    class Variable
    {
    public:
        // Reasoned constructor: the game builds a bool value this way here.
        Variable(bool bValue)
        {
            kValue.i = bValue;
            kType = TypeInfo(TypeInfo::kBool);
        }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
            bool b;
        } kValue;

    private:
        void Cleanup();
    };

    // The script virtual machine. Only the slots this function uses are named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 48 are not used here.
        virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update(); virtual void UpdateTasklets();
        virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void GetTypeIDForScriptObject();
        virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType();
        virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad();
        virtual void GetChildStructTypes(); virtual void Unknown22(); virtual void Unknown23(); virtual void CreateStruct();
        virtual void Unknown25(); virtual void Unknown26(); virtual void BindNativeMethod(); virtual void Unknown28();
        virtual void Unknown29(); virtual void ForEachBoundObject(); virtual void FindBoundObject(); virtual void MoveBoundObjects();
        virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue(); virtual void GetPropertyValue();
        virtual void Unknown37(); virtual void Unknown38(); virtual void HandleImplementsEvent(); virtual void AddEventRelay();
        virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent(); virtual void DispatchStaticCall();
        virtual void Unknown45(); virtual void Unknown46(); virtual void DispatchUnboundMethodCall(); virtual void IsWaitingOnLatent();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);
    };
}

namespace GameScript
{
    namespace Internal
    {
        // A latent script call that waits for an animation event. Field names are guesses.
        class LatentAnimationCallback : public BSIntrusiveRefCounted
        {
        public:
            uint32_t uiRemainingEvents;                                  // guessed name
            uint32_t uiStackID;                                     // guessed name
            BSTSmartPointer<BSScript::IVirtualMachine> pVM;        // guessed name
        };

        class AnimationEventCallback;
    }
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }

    void Clear(bool bFree)
    {
        if (this->data)
        {
            DestructItems(0, size);
            if (bFree)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    // Forced inline: the game's out-of-line Clear (0x1412d1d50) has it inlined, which plain inline does not give.
    // This body compiles to the game's own out-of-line copy (0x1412d2270).
    __forceinline void DestructItems(uint32_t uiStart, uint32_t uiCount)
    {
        T* pItems = static_cast<T*>(this->data) + uiStart;
        for (uint32_t i = 0; i < uiCount; ++i)
            pItems[i].~T();
    }
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};



template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Size>
struct BSTScatterTableTraits
{
};

template <class Traits>
class BSTScatterTableBase
{
public:
    template <class F>
    void ForEach(F& kFunc) const { ForEachImpl(kFunc); }

protected:
    template <class F>
    void ForEachImpl(F& kFunc) const;
};

typedef BSTSmartPointer<GameScript::Internal::AnimationEventCallback> AnimationEventCallbackPtr;
typedef BSTScatterTableEntry<BSScript::Object*, AnimationEventCallbackPtr, BSTScatterTableDefaultKVStorage>
    AnimationEventCallbackEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object*, AnimationEventCallbackPtr,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSScript::Object*>,
    BSTScatterTableHeapAllocator<AnimationEventCallbackEntry>, 8> >
    AnimationEventCallbackTable;

// The hash map of event callbacks; only the table part is used here.
struct AnimationEventCallbackMap
{
    uint64_t uiUnknown00;   // meaning unknown
    AnimationEventCallbackTable kTable;
};

BSContainer::ForEachResult GameScript_SendEventFunctor(const BSScript::Object* pObject, const AnimationEventCallbackPtr& spCallback);

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace GameScript
{
    namespace Internal
    {
        class CallbackList : public BSIntrusiveRefCounted
        {
        public:
            void ReceivedEvent();

            uint32_t uiSenderFormID;
            uint64_t sEventName;    // BSFixedString
            BSTArray<BSTSmartPointer<LatentAnimationCallback>, BSTArrayHeapAllocator> kLatentCallbacks;
            AnimationEventCallbackMap kEventCallbacks;
        };

        // src: PC_PDB_2019 0x1412c93a0
        void CallbackList::ReceivedEvent()
        {
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);

            for (uint32_t i = 0; i < kLatentCallbacks.size; ++i)
            {
                LatentAnimationCallback* pCallback = kLatentCallbacks[i].pObject;
                if (pCallback->uiRemainingEvents)
                    --pCallback->uiRemainingEvents;
                if (pCallback->uiRemainingEvents == 0)
                    pCallback->pVM->ReturnFromLatent(pCallback->uiStackID, BSScript::Variable(true));
            }
            kLatentCallbacks.Clear(true);

            kEventCallbacks.kTable.ForEach(GameScript_SendEventFunctor);
        }
    }
}
