// Functions of shared/ai/BGSProcedurePatrol in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1406efd40
namespace ns_BGSProcedurePatrol_ProcessStaticPath {
// src: PC_PDB_2019 (declaration, local names)

class TESObjectREFR;
class TESWorldSpace;
class Actor;
class ActorMover;
class TESPackage;

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(T&& arItem);
    T* QData() const { return (T*)this->data; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        this->InitialReserve(functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data)
        {
            T* pItems = this->QData();
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            BSScrapArrayAllocator::Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            T::Release(p);
    }
    const BSTSmartPointer& operator=(T* apObject);
    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSPathingRequest
{
public:
    virtual void DeleteThis(uint32_t auiFlags);
    static void Release(BSPathingRequest* p)
    {
        if (_InterlockedDecrement(&p->iRefCount) == 0)
            p->DeleteThis(1);
    }

    volatile long iRefCount;
};

class PathingRequest : public BSPathingRequest
{
};

class BSPathingSolution
{
public:
    ~BSPathingSolution();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    static void Release(BSPathingSolution* p)
    {
        if (_InterlockedDecrement(&p->iRefCount) == 0)
        {
            p->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    volatile long iRefCount;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();

    char pad00[0x30];
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

class BSPathing
{
public:
    bool MakeSimplePathFromPoints(const BSScrapArray<BSPathingLocation>& arPoints, BSTSmartPointer<BSPathingSolution>& arPath) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t DecRefCount()
    {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if ((uiCount & 0x3ff) == 0)
            DeleteThis();
        return uiCount;
    }

    volatile long iRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <int A, int B> class BSUntypedPointerHandle { public: uint32_t iHandle; };

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H kHandle;
};

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer);
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char pad00[0x40];
    uint8_t cCellFlags;
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();
    uint32_t DecRefCount() { return kHandleRef.DecRefCount(); }
    TESObjectCELL* GetInteriorCell() const
    {
        TESObjectCELL* pCell = parentCell;
        if (pCell && !pCell->IsInterior())
            pCell = 0;
        return pCell;
    }

    char pad00[0x20];
    BSHandleRefObject kHandleRef;
    char pad30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
};

class AIProcess
{
public:
    void SetActorsAnimation(Actor* apActor, int aiAnim, bool abForce);
};

class Actor : public TESObjectREFR
{
public:
    ActorMover* GetCurrentActorMover() const;
    void GetCurrentPathingRequest(BSTSmartPointer<BSPathingRequest>& arRequest) const;
    bool IsPathingComplete() const;

    char pad0c0[0x300 - 0xc0];
    AIProcess* currentProcess;
};

class ActorMover
{
public:
    bool SetStaticPath(const BSTSmartPointer<BSPathingSolution>& arPath, BSTSmartPointer<BSPathingRequest>& arRequest);
};

class PatrolActorPackageData
{
public:
    bool QHasPatrolPoints() const;

    char pad00[0x08];
    int iState;
    char pad0c[0x18 - 0x0c];
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> kPatrolPoints;
};

struct BuildPathingLocationArrayFromRefs
{
    BuildPathingLocationArrayFromRefs(BSScrapArray<BSPathingLocation>& arPoints) : pPoints(&arPoints) {}
    BSScrapArray<BSPathingLocation>* pPoints;
};

void BSTArray_ForEach_BuildPathingLocationArrayFromRefs(BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>* apArray, BuildPathingLocationArrayFromRefs& arFunctor);

class BGSPackageParam
{
public:
    bool IsSet() const { return bSet; }

    char pad00[0x08];
    uint16_t bFlag0 : 1;
    uint16_t bSet : 1;
};

struct BGSProcessParams
{
    Actor* pActor;
    char pad08[0x10 - 0x08];
    TESPackage* pPackage;
};

class IProcedureTreeExecState
{
public:
    char pad00[0x10];
    PatrolActorPackageData* pPatrolData;
    char pad18[0x48 - 0x18];
    BSTSmartPointer<PathingRequest> spRequest;
    char pad50[0x79 - 0x50];
    bool bDone;
};

class BGSProcessContext
{
public:
    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureBase
{
public:
    class ParameterArray
    {
    public:
        BGSPackageParam* GetParam(uint32_t auiIndex, TESPackage* apPackage) const;
    };

    virtual ~BGSProcedureBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09(BGSProcessContext& arContext) const;

    ParameterArray kParams;
};

class BGSProcedurePatrol : public BGSProcedureBase
{
protected:
    void ProcessStaticPath(BGSProcessContext& arContext) const;
};

static __forceinline bool InSameSpace(TESObjectREFR* apA, TESObjectREFR* apB)
{
    TESObjectCELL* pCellA = apA->parentCell;
    TESObjectCELL* pCellB = apB->parentCell;
    if (pCellA && !pCellA->IsInterior())
        pCellA = 0;
    if (pCellB && !pCellB->IsInterior())
        pCellB = 0;
    if (pCellB || pCellA)
        return pCellB == pCellA;
    TESWorldSpace* pSpaceB = apB->GetWorldspace();
    return apA->GetWorldspace() == pSpaceB;
}

void BGSProcedurePatrol::ProcessStaticPath(BGSProcessContext& arContext) const
{
    IProcedureTreeExecState& rState = arContext.rExecState;
    Actor* pActor = arContext.rParams.pActor;
    BSTSmartPointer<BSPathingRequest> spactorCurrentRequest;
    pActor->GetCurrentPathingRequest(spactorCurrentRequest);
    if (spactorCurrentRequest && spactorCurrentRequest.get() == rState.spRequest.get())
    {
        if (!pActor->IsPathingComplete())
            goto done;
        TESPackage* pPackage = arContext.rParams.pPackage;
        BGSPackageParam* pParam = kParams.GetParam(2, pPackage);
        bool bSet = pParam ? pParam->IsSet() : false;
        if (!bSet)
        {
            rState.bDone = true;
            arContext.SetNodeSucceeded();
            goto done;
        }
        rState.pPatrolData->iState = 0;
    }
    if (rState.pPatrolData->iState == 0)
    {
        ActorMover* pMover = pActor->GetCurrentActorMover();
        if (pMover)
        {
            Unk09(arContext);
            if (rState.pPatrolData->QHasPatrolPoints())
            {
                NiPointer<TESObjectREFR> spstart;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rState.pPatrolData->kPatrolPoints.QData()[0], spstart);
                if (spstart)
                {
                    if (InSameSpace(pActor, spstart))
                    {
                        rState.pPatrolData->iState = 2;
                        BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>& rPoints = rState.pPatrolData->kPatrolPoints;
                        BSScrapArray<BSPathingLocation> pointsA(rPoints.size + 1);
                        BSTSmartPointer<BSPathingSolution> sppath;
                        pointsA.Add(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor));
                        BuildPathingLocationArrayFromRefs addToArray(pointsA);
                        BSTArray_ForEach_BuildPathingLocationArrayFromRefs(&rPoints, addToArray);
                        BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->MakeSimplePathFromPoints(pointsA, sppath);
                        if (sppath)
                        {
                            pMover->SetStaticPath(sppath, spactorCurrentRequest);
                            rState.spRequest = (PathingRequest*)spactorCurrentRequest.get();
                        }
                    }
                }
            }
            else
            {
                arContext.SetNodeFailed();
            }
        }
    }
done:
    if (pActor->currentProcess)
        pActor->currentProcess->SetActorsAnimation(pActor, 0x41, true);
}
}   // namespace ns_BGSProcedurePatrol_ProcessStaticPath

// @f4 0x1406f1e80
namespace ns_BSTDerivedCreator_BGSProcedurePatrol_IProcedure_Create {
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

class BGSProcedurePatrol : public BGSProcedureBase
{
public:
    virtual ~BGSProcedurePatrol();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedurePatrol_IProcedure_Create()
{
    return new BGSProcedurePatrol();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedurePatrol_IProcedure_Create
