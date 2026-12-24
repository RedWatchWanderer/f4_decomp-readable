// Functions of game/ai/ActivateChoiceListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140832870
namespace ns_ActivateChoiceListener_UpdatePickRef {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if ((lCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    T* get() const { return m_pObject; }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

enum ENUM_FORM_ID {
    FORM_TYPE_ACHR = 0x41
};

class TESForm {
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    void* pUnknown08;
    uint32_t iFormFlags;                  // +0x10
    uint32_t iFormID;                     // +0x14
    uint16_t sInGameFormFlags;            // +0x18
    uint8_t cFormType;                    // +0x1a
};

class TESBoundObject : public TESForm {
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsFurniture() const;
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    float Angle[4];                       // +0xc0, data.Angle (NiPoint3A)
    float Location[4];                    // +0xd0, data.Location (NiPoint3A)
    TESBoundObject* pObjectReference;     // +0xe0, data.pObjectReference
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class Actor : public TESObjectREFR {
};

class PlayerCharacter : public Actor {
public:
    Actor* GetActorDoingPlayerCommand();
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

// The player (set at run time).
extern PlayerCharacter* pPlayer_2;

class BGSEntryPointFunctionDataActivateChoice;

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_0E = 0xE
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    void* GetData() { return (uiCapacityAndLocal & 0x80000000) != 0 ? static_cast<void*>(&pLocalOrHeap) : pLocalOrHeap; }

    uint32_t uiCapacityAndLocal;
    void* pLocalOrHeap;
    void* pLocal1;
    void* pLocal2;
    void* pLocal3;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
public:
    void Free() {
        if (GetData()) {
            Deallocate();
            uiSize = 0;
        }
    }

    uint32_t uiSize;
};

struct PickRefUpdateEvent {
    ObjectRefHandle Handle;
    bool HasChanged;
    bool ActivateDistChange;
    bool ConnectionTypeChange;
};

class IMultiActivateUser {
public:
    virtual ~IMultiActivateUser();
    virtual void UpdatePickRef(const PickRefUpdateEvent& arEvent) = 0;

    long uiRefCount;
};

class ActivateChoiceListener : public IMultiActivateUser {
public:
    virtual void UpdatePickRef(const PickRefUpdateEvent& arEvent);

    BSTSmallArray<BGSEntryPointFunctionDataActivateChoice*, 4> ActivateChoiceListA;
    float SkipDefaultChoice;
};

// src: PC_PDB_2019 0x140832870
void ActivateChoiceListener::UpdatePickRef(const PickRefUpdateEvent& arEvent)
{
    NiPointer<TESObjectREFR> sppickRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arEvent.Handle, sppickRef);
    if (sppickRef) {
        ActivateChoiceListA.Free();
        SkipDefaultChoice = 0.0f;
        Actor* pActor = pPlayer_2->GetActorDoingPlayerCommand();
        if (!pActor || pActor == sppickRef || pPlayer_2->CloseEnoughForPlayerToActivate(sppickRef)) {
            BGSObjectInstance pickRefInstance(sppickRef, nullptr);
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_0E, pPlayer_2, &pickRefInstance,
                                            &ActivateChoiceListA, sppickRef.get(), &SkipDefaultChoice);
        }
    }
}
}   // namespace ns_ActivateChoiceListener_UpdatePickRef
