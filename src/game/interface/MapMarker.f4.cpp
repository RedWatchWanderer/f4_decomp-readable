// Functions of game/interface/MapMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include "BSFixedString.h"

// @f4 0x140af9200
namespace ns_MapMarker_CreatePlayerMarker {
// src: PC_PDB_2019 0x140af9200

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apInitState, uint32_t* apState);
    friend void* AllocateMemory(size_t auiSize, uint32_t auiAlignment);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* AllocateMemory(size_t auiSize, uint32_t auiAlignment)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, auiAlignment, true);
}

struct BSHandleRefObject
{
    uint64_t uiVTable;
    uint32_t uiRefCountAndHandle;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESForm
{
public:
    void SetTemporary();
};

class TESObjectREFR : public TESForm
{
public:
    TESObjectREFR();

    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern BSPointerHandle<TESObjectREFR> MapMarker_hPlayerMarkerLoc_S;

inline bool IsHandleValid(const BSUntypedPointerHandle<21, 5>& arHandle)
{
    uint32_t index = arHandle.uiHandle & 0x1fffff;
    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    if ((entry.uiBits & 0x4000000) && ((entry.uiBits ^ arHandle.uiHandle) & 0x3e00000) == 0)
        return (entry.pObject->uiRefCountAndHandle >> 11) == index;
    return false;
}

class MapMarker
{
public:
    static void CreatePlayerMarker();
};

void MapMarker::CreatePlayerMarker()
{
    if (!IsHandleValid(MapMarker_hPlayerMarkerLoc_S))
    {
        TESObjectREFR* marker = new (AllocateMemory(0x110, 0x10)) TESObjectREFR;
        MapMarker_hPlayerMarkerLoc_S = marker->GetHandle();
        marker->SetTemporary();
    }
}
}   // namespace ns_MapMarker_CreatePlayerMarker

// @f4 0x140af9300
namespace ns_lambda_4960f988_operator_call {
class HandleManager;
class TESWorldSpace;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&iRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();

    uint8_t uiFormData[0x20];
    BSHandleRefObject kHandleRef;
};

class PlayerCharacter : public TESObjectREFR
{
public:
    uint8_t uiActorData[0x8B0 - 0x30];
    TESWorldSpace* pCachedWorldSpace;
};

extern PlayerCharacter* pPlayer_2;

class TESWorldSpace
{
public:
    TESWorldSpace* GetParentWorldSimple() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->kHandleRef.DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
                apObject->kHandleRef.IncRefCount();
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
                pOld->kHandleRef.DecRefCount();
        }
        return *this;
    }

    T* pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// One slot of the reference handle table: the handle bits issued for it and the object's ref count block.
struct HandleTableEntry
{
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits)
        {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->kHandleRef.iRefCount) >> 11) == uiIndex)
                return true;
            arHandle.kHandle.iBits = 0;
        }
        arSmartPointer = 0;
        return false;
    }
};

// Reports whether a reference shares the player's worldspace or one of its parent worldspaces.
struct InPlayerWorldSpaceFunctor
{
    void lambda_4960f988_operator_call(BSPointerHandle<TESObjectREFR>& arHandle) const;

    bool& rbSameWorld;
};

void InPlayerWorldSpaceFunctor::lambda_4960f988_operator_call(BSPointerHandle<TESObjectREFR>& arHandle) const
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
    TESWorldSpace* pPlayerWorld = pPlayer_2->GetWorldspace();
    if (!pPlayerWorld)
        pPlayerWorld = pPlayer_2->pCachedWorldSpace;
    while (spRef.pObject && !rbSameWorld && pPlayerWorld)
    {
        TESWorldSpace* pRefWorld = spRef.pObject->GetWorldspace();
        while (!rbSameWorld && pRefWorld)
        {
            rbSameWorld = pRefWorld == pPlayerWorld;
            pRefWorld = pRefWorld->GetParentWorldSimple();
        }
        pPlayerWorld = pPlayerWorld->GetParentWorldSimple();
    }
}
}   // namespace ns_lambda_4960f988_operator_call
