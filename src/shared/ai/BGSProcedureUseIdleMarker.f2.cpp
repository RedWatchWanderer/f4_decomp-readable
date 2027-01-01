// Functions of shared/ai/BGSProcedureUseIdleMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <math.h>
#include "shared/HandleManager.h"
#include "types/TESObjectCELL.h"
#include "AIProcess.h"

// @f4 0x14070a020  shared/ai/BGSProcedureUseIdleMarker.cpp:500
namespace ns_BGSProcedureUseIdleMarkerExecState_ProcessLow {
struct Point { float x, y, z; };
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESFileArray;
class TESObjectREFR {
public:
    void IncRefCount() { handleRefObject.IncRefCount(); }
    void DecRefCount() { handleRefObject.DecRefCount(); }

    void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint32_t formState;
    BSHandleRefObject handleRefObject;
    char referenceData[0x88];
    TESObjectCELL* pParentCell;
    Point rotation;
    float rotationPadding;
    Point position;
};

class Actor : public TESObjectREFR {
public:
    uint8_t actorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

struct BSHandleEntry {
    uint32_t uiHandleBits;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer)
    {
        const uint32_t uiBits = arHandle.handle.uiHandle;
        if (uiBits) {
            const uint32_t uiIndex = uiBits & 0x1fffff;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPointer = rEntry.pObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(rEntry.pObject) - 0x20) : 0;
            if ((rEntry.uiHandleBits & 0x4000000) == 0 || (rEntry.uiHandleBits & 0x3e00000) != (uiBits & 0x3e00000)
                || (static_cast<uint32_t>(arPointer.m_pObject->handleRefObject.uiRefCount) >> 11) != uiIndex)
                arPointer = 0;
        } else {
            arPointer = 0;
        }
        return arPointer.m_pObject != 0;
    }
};

class BGSProcessContext { public: Actor** rParams; };
struct PathingRequest {
    virtual void Destroy(unsigned flags);
    long uiRefCount;
    char goalData[0x3c];
    float Goal_TargetPoint_x;
    float orientation[2];
    float Goal_fTargetAngleTolerance;
    char pathData[0x2b];
    unsigned char Goal_Location_uiClientData;
    void Release() {
        if (!_InterlockedDecrement(&uiRefCount)) Destroy(1);
    }
};
// src: PC_PDB_2019
class TESIdleForm;
class BGSProcedureUseIdleMarkerExecState {
    void* procedureTable;
    void* eventTable;
    bool bNewPackage;
    BSPointerHandle<TESObjectREFR> hActorRef, hTarget;
    TESIdleForm* pCurrentIdle;
    int iPackageIdleNumber;
    PathingRequest* spPathRequest;
protected:
    void ProcessLow(BGSProcessContext& context);
};

extern void Actor_GetCurrentPathingRequest(Actor*, PathingRequest**);
extern PathingRequest* PathingRequest_ctor(void*);
extern void* TESObjectREFR_GetWorldSpace(TESObjectREFR*);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor*, PathingRequest**);
extern void Actor_BuildRequest_TESObjectCELL(Actor*, PathingRequest**, const Point*, void*, void*, float, void*, bool);
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(char*, size_t, unsigned, bool);
extern __declspec(thread) int etMemContextS;
extern float fIdleMarkerAngleTolerance_uValue_str;
extern const float DEG_TO_RAD_BGSProcedureUseIdleMarker;
struct AllocationContextScope {
    int previous;
    void Enter(int context) { previous = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = previous; }
};

void BGSProcedureUseIdleMarkerExecState::ProcessLow(BGSProcessContext& context) {
    Actor* ractor = *context.rParams;
    void* process = ractor->pCurrentProcess;
    NiPointer<TESObjectREFR> target;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, target);
    if (process && target.m_pObject) {
        PathingRequest* spactorCurrentRequest = 0;
        Actor_GetCurrentPathingRequest(ractor, &spactorCurrentRequest);
        if (spPathRequest != spactorCurrentRequest && spPathRequest) {
            PathingRequest* old = spPathRequest;
            spPathRequest = 0;
            old->Release();
        }
        if (!spPathRequest) {
            AllocationContextScope scope;
            scope.Enter(74);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140, 0, false);
            PathingRequest* fresh = memory ? PathingRequest_ctor(memory) : 0;
            PathingRequest* old = spPathRequest;
            if (fresh != old) {
                if (fresh) _InterlockedIncrement(&fresh->uiRefCount);
                spPathRequest = fresh;
                if (old) old->Release();
            }
            PathingRequest* build = spPathRequest;
            if (build) _InterlockedIncrement(&build->uiRefCount);
            TESObjectREFR* marker = target.m_pObject;
            void* cell = marker->pParentCell;
            void* world = TESObjectREFR_GetWorldSpace(marker);
            Actor_BuildRequest_TESObjectCELL(ractor, &build, &marker->position, cell, world, 25.0f, 0, false);
            if (build) build->Release();
            PathingRequest* goal = spPathRequest;
            goal->Goal_Location_uiClientData &= ~2;
            goal->Goal_Location_uiClientData |= 1;
            float tolerance = DEG_TO_RAD_BGSProcedureUseIdleMarker * fIdleMarkerAngleTolerance_uValue_str;
            float heading = target->rotation.z;
            goal = spPathRequest;
            goal->Goal_Location_uiClientData &= ~8;
            goal->Goal_Location_uiClientData |= 4;
            goal->Goal_TargetPoint_x = heading;
            if (tolerance != FLT_MIN) goal->Goal_fTargetAngleTolerance = tolerance;
            PathingRequest* queued = spPathRequest;
            if (queued) _InterlockedIncrement(&queued->uiRefCount);
            Actor_SetPathfindingGoal_BSTSmartPointer(ractor, &queued);
            if (queued) queued->Release();
            scope.Leave();
        }
        if (spactorCurrentRequest) spactorCurrentRequest->Release();
    }
    pCurrentIdle = 0;
    target.Release();
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_ProcessLow

// @f4 0x14070b530  bspathfinding/MovementDefines.h:287

// src: PDB 1.10.155 (name) — wraps an angle into [-pi, pi].
float BSAngleWrapAndAbs(float aAngle)
{
    if (aAngle > 3.1415927f)
    {
        aAngle -= -3.1415927f;
        aAngle = fmodf(aAngle, 6.2831855f);
        aAngle -= 3.1415927f;
    }
    else if (aAngle < -3.1415927f)
    {
        aAngle -= -3.1415927f;
        aAngle = fmodf(aAngle, 6.2831855f);
        aAngle += 3.1415927f;
    }
    return fabsf(aAngle);
}
