// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "ActorState.h"

// @f4 0x14080c080
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationInstance_dtor {
// src: PC_PDB_2019 0x14080c080
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    void* QBuffer() { return pBuffer; }
    void Deallocate();

protected:
    ~BSTAlignedHeapArrayAllocatorBase();

public:
    void* pBuffer;
    unsigned int iAllocSize;
};

template <int Alignment>
struct BSTAlignedHeapArrayAllocator
{
    class BSTAlignedHeapArrayAllocator_Allocator : public BSTAlignedHeapArrayAllocatorBase {};
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize;   // the top bit is set while the local buffer is used
};

template <unsigned int LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? cLocalBuffer : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[LocalSize];
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        Clear(true);
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->QBuffer()) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278(), Unused280(), Unused288();
    virtual void Unused290(), Unused298(), Unused2A0(), Unused2A8(), Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8();
    virtual void Unused2D0(), Unused2D8(), Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338(), Unused340(), Unused348();
    virtual void Unused350(), Unused358(), Unused360(), Unused368(), Unused370(), Unused378(), Unused380(), Unused388();
    virtual void Unused390(), Unused398(), Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8(), Unused400(), Unused408();
    virtual void Unused410(), Unused418(), Unused420(), Unused428(), Unused430(), Unused438(), Unused440(), Unused448();
    virtual void Unused450(), Unused458(), Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8(), Unused4C0(), Unused4C8();
    virtual void Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8(), Unused4F0(), Unused4F8(), Unused500(), Unused508();
    virtual void Unused510(), Unused518(), Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578(), Unused580(), Unused588();
    virtual void Unused590(), Unused598(), Unused5A0(), Unused5A8(), Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8();
    virtual void Unused5D0(), Unused5D8(), Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // +0x600

    unsigned char unk030[0xe0];   // the other bases and fields of TESObjectREFR (not used here)
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool ShouldBeRagdolled() const;

    unsigned char unk138[0x24c];   // fields not used here
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMyKiller;   // 0x384
    unsigned char unk388[0xb4];   // fields not used here
    unsigned int uiFlags;   // 0x43c
};

class BGSAction;

class ActionInput
{
public:
    enum ACTIONPRIORITY : int;
    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;   // name is a guess
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    NiPointer<TESObjectREFR> spRef;         // +08 name is a guess
    NiPointer<TESObjectREFR> spTargetRef;   // +10 name is a guess
    BGSAction* pAction;                     // +18 name is a guess
    ACTIONPRIORITY ePriority;               // +20 name is a guess
    Data data;                              // +24 name is a guess
};

class ActionOutput
{
public:
    ActionOutput() : uiUnknown10(0), pUnknown18(0), pUnknown20(0), uiUnknown28(0) {}

    BSFixedString strEvent;         // +00 name is a guess
    BSFixedString strSecondEvent;   // +08 name is a guess
    uint32_t uiUnknown10;           // meaning unknown
    void* pUnknown18;               // meaning unknown (zeroed as a pointer)
    void* pUnknown20;               // meaning unknown (zeroed as a pointer)
    uint32_t uiUnknown28;           // meaning unknown
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiUnknown58(0)
    {
    }
    virtual ~BGSActionData() {}

    uint32_t uiUnknown58;   // meaning unknown
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt();
};

class HandleManager;

enum
{
    INDEX_MASK = (1u << 21) - 1,
    AGE_MASK = ((1u << 5) - 1) << 21,
    IN_USE_BIT = 1u << 26
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & INDEX_MASK;
            uint32_t uiAge = uiHandle & AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & IN_USE_BIT) || (rEntry.uiBits & AGE_MASK) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// AnimationSystemUtils::GetDefaultObjectForActionInstantInitializeToBaseState (PC_PDB_2019 callee name)
BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();

extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;   // compared with Actor::hMyKiller (the empty handle)

class BSTransformDeltaEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl : int;

struct CharacterData
{
    unsigned char unk000[0x100];   // fields not used here
    BSFixedString unk100;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x108
    BSTArray<void*> unk110;
    BSFixedString unk128;
    unsigned char unk130[0x14];
    bool unk144;
    unsigned char unk145[0xb];
};

class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BGSSynchronizedAnimationInstance();
    virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent& arEvent, BSTEventSource<BSTransformDeltaEvent>* apSource);

    void RevertActorForSyncAnim(Actor& arActor);

    BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> CurSceneCharactersA;   // 0x10
    BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 2> AllSceneCharactersA;   // 0x28
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleManager;

BGSSynchronizedAnimationInstance::~BGSSynchronizedAnimationInstance()
{
    for (uint32_t i = 0; i < AllSceneCharactersA.size; ++i)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhRef = AllSceneCharactersA[i];
        NiPointer<TESObjectREFR> sprefr;
        RefrHandleManager::GetSmartPointer(rhRef, sprefr);
        if (sprefr)
        {
            Actor* pActor = sprefr->cFormType == 0x41 ? static_cast<Actor*>(sprefr.m_pObject) : 0;   // ACHR
            if (pActor)
                pActor->uiFlags &= ~0x800000;
        }
    }

    bool bFound = false;
    for (uint32_t i = 0; i < CurSceneCharactersA.size && !bFound; ++i)
    {
        NiPointer<TESObjectREFR> sprefr;
        RefrHandleManager::GetSmartPointer(CurSceneCharactersA[i].hRef, sprefr);
        if (sprefr)
        {
            Actor* pActor = sprefr->cFormType == 0x41 ? static_cast<Actor*>(sprefr.m_pObject) : 0;
            if (pActor && pActor->IsDead(false))
            {
                for (uint32_t j = 0; j < CurSceneCharactersA.size && !bFound; ++j)
                    bFound = pActor->hMyKiller.iBits != BSUntypedPointerHandle_21_5_hNull.iBits && pActor->hMyKiller.iBits == CurSceneCharactersA[j].hRef.iBits;
            }
        }
    }

    for (uint32_t i = 0; i < CurSceneCharactersA.size; ++i)
    {
        NiPointer<TESObjectREFR> sprefr;
        RefrHandleManager::GetSmartPointer(CurSceneCharactersA[i].hRef, sprefr);
        if (sprefr)
        {
            Actor* pActor = sprefr->cFormType == 0x41 ? static_cast<Actor*>(sprefr.m_pObject) : 0;
            if (pActor)
            {
                if (pActor->nLifeState == 7)
                {
                    if (!pActor->ShouldBeRagdolled())
                        pActor->uiFlags |= 0x40;
                }
                else if (!CurSceneCharactersA[i].unk144 && !pActor->ShouldBeRagdolled())
                {
                    TESActionData actionData(ActionInput::ACTIONPRIORITY(2), sprefr, AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState(), 0, 0.0f);
                    actionData.DoIt();
                }
                RevertActorForSyncAnim(*pActor);
            }
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_dtor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140819b80
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_DestructItems_BGSSynchronizedAnimationManager {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140819b80 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.


namespace BSStringPool
{
struct Entry;
}

// src: PDB 1.10.155 (member, the destructor)
class BSFixedString
{
public:
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (members, QBuffer with the body of the game's own copy 0x1402bf7f0); a private stand-in until
// include/ has it
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void* QBuffer() { return pBuffer; }

    void* pBuffer;
    unsigned int iAllocSize;
};

// src: PDB 1.10.155 (the nested allocator and its base); the nested class is defined out of class, as the lint
// otherwise compares its bare name with another shared header's (L0660)
template <unsigned int ByteAlignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

template <unsigned int ByteAlignment>
class BSTAlignedHeapArrayAllocator<ByteAlignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the destructor, Clear and DestructItems with
// their parameters); the destructor and Clear with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <class Event>
class BSTEventSource;
class BSTransformDeltaEvent;

// src: PDB 1.10.155 (the members with destructors; the transforms, the reference handle and the state after the
// animation name are not used here); the destructor is the compiler's; a private stand-in until include/ has it
struct CharacterData
{
    uint8_t unknown000[0x100];
    BSFixedString sEventName;
    uint8_t unknown108[0x8];
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator> DeltaTransformSourceA;
    BSFixedString AnimationName;
    uint8_t unknown130[0x20];
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. Destroys the given run of
// items in place.
template <>
void BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int aiStartIndex,
                                                                                         unsigned int aiCount)
{
    CharacterData* item = static_cast<CharacterData*>(QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
    {
        item->~CharacterData();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_BGSSynchronizedAnimationManager
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
