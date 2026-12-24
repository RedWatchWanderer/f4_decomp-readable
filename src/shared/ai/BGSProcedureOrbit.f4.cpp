// Functions of shared/ai/BGSProcedureOrbit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1406eb2d0
namespace ns_BGSProcedureOrbitExecState_InitLoadGame {
class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();
    volatile long uiRefCount;  // +08
};

class PathingRequest : public BSIntrusiveRefCounted
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RM>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pNew = aRhs.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pObject = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pObject;
};

// Actor::GetCurrentPathingSolution; not bound in the symbol map.
void Actor_GetCurrentPathingRequest(Actor* apActor, BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest);

class BGSLoadGameBuffer
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
};

class BGSLoadFormData
{
public:
    Actor* GetActor();
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    bool GetSkipPathRestore() const { return ((usFlags >> 5) & 1) != 0; }
    unsigned short usFlags;  // +20, bit 5 skips the path restore
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer) const;  // slot 26
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07();
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

template <class T, class B>
class BGSTypedItem : public B
{
};

class BGSProcedureOrbitExecState : public BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState>
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    const IAIWorldLocation* pTargetLocation;                                          // +08
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // +10
    bool bInitInFlight;                                                               // +18
    bool bHasPathingRequest;                                                          // +19
};

// src: PC_PDB_2019 0x1406eb2d0
void BGSProcedureOrbitExecState::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!apLoadGameBuffer->GetSkipPathRestore() && bHasPathingRequest) {
        Actor* pActor = apLoadGameBuffer->GetActor();
        if (pActor) {
            BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
            Actor_GetCurrentPathingRequest(pActor, sprequest);  // Actor::GetCurrentPathingSolution (unbound)
            spPathRequest = sprequest;
        }
    }
    if (pTargetLocation)
        pTargetLocation->InitLoadGame(apLoadGameBuffer);
}
}   // namespace ns_BGSProcedureOrbitExecState_InitLoadGame

// @f4 0x1406ebd00
namespace ns_BSTDerivedCreator_BGSProcedureOrbit_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList
{
    UnkList() { unk18 = false; }

    UnkArray unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureOrbit : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureOrbit();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureOrbit_IProcedure_Create()
{
    return new BGSProcedureOrbit();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureOrbit_IProcedure_Create
