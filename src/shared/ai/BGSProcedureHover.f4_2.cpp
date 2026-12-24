// Functions of shared/ai/BGSProcedureHover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1406e6280
namespace ns_BGSProcedureHoverExecState_InitLoadGame {
// src: PC_PDB_2019 0x1406e6280
class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

class BSPathingSolution
{
public:
    virtual ~BSPathingSolution();
    BSIntrusiveRefCounted kRef; // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->kRef.iRefCount) == 0)
            delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->kRef.iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->kRef.iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class Actor
{
public:
    void GetCurrentPathingRequest(BSTSmartPointer<BSPathingSolution>& arspSolution) throw(); // Actor::GetCurrentPathingSolution
};

class BGSLoadFormData
{
public:
    Actor* GetActor() throw();
};

class BGSLoadFormBuffer
{
public:
    char pad00[0x28];
    BGSLoadFormData kFormData;  // +0x28
    char pad29[0x48 - 0x29];
    volatile unsigned char ucFlags; // +0x48
    bool GetFlag5() const { unsigned char f = ucFlags >> 5; return f & 1; }
};

class IProcedureTreeExecState
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25();
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer); // slot 26
};

class BGSProcedureHoverExecState : public IProcedureTreeExecState
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    IProcedureTreeExecState* pSubState;               // +0x08
    BSTSmartPointer<BSPathingSolution> spPathing;      // +0x10
    bool bStarted;                                     // +0x18
};

void BGSProcedureHoverExecState::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!apLoadGameBuffer->GetFlag5() && bStarted)
    {
        Actor* pActor = apLoadGameBuffer->kFormData.GetActor();
        if (pActor)
        {
            BSTSmartPointer<BSPathingSolution> sprequest;
            pActor->GetCurrentPathingRequest(sprequest);
            spPathing = sprequest;
        }
    }
    if (pSubState)
        pSubState->InitLoadGame(apLoadGameBuffer);
}
}   // namespace ns_BGSProcedureHoverExecState_InitLoadGame

// @f4 0x1406e6cc0
namespace ns_BSTDerivedCreator_BGSProcedureHover_IProcedure_Create {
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

class BGSProcedureHover : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureHover();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureHover_IProcedure_Create()
{
    return new BGSProcedureHover();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHover_IProcedure_Create
