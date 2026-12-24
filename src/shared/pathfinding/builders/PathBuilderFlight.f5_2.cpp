// Functions of shared/pathfinding/builders/PathBuilderFlight in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <emmintrin.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include "NiMatrix3.h"

// @f4 0x14079ee80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PathBuilderFlight_BuildFlightLandPath {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS


template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  __forceinline NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  void Reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(
    RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.Reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(
    const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.Reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef __m128 XMVECTOR;
struct XMMATRIX {
    XMVECTOR r[4];
};
extern const XMVECTOR DirectX_g_XMNegateX;   // negate x
extern const XMVECTOR DirectX_g_XMIdentityR2;   // identity row 2
extern const XMVECTOR DirectX_g_XMMaskX;   // identity row 3
extern void DirectX_XMScalarSinCos(float* pSin, float* pCos, float Value);   // DirectX::XMScalarSinCos
static inline XMMATRIX XMMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    DirectX_XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, 0xe1);
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = DirectX_g_XMMaskX;
    return M;
}

extern const NiPoint3 NiPoint3_ZERO_2;
extern void IMovementState_GetDirectionAngles(const IMovementState *self, NiPoint3 &arAngles, bool abHeadingOnly);
enum PROCESS_TYPE {
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};
// AIProcess::GetOccupiedFurniture (the handle comes back through the result slot)
extern RefHandle* AIProcess_GetCurrentFurniture(const AIProcess* apProcess, RefHandle* apResult);
extern RefHandle BSUntypedPointerHandle_21_5_hNull;   // null handle
extern PROCESS_TYPE Actor_GetProcessLevel(const Actor* apActor);   // Actor::GetProcessLevel

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pPointer; }
    T& operator*() const { return *pPointer; }
    T* pPointer;
};

// The constructors return the destination pointer for the next call.
extern BSPathingLocation *BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation *self, const BSPathingLocation &source);
extern BSPathingLocation *BSPathingLocation_ctor_BSPathingLocation_2(BSPathingLocation *self, const NiPoint3 &point, const BSTSmartPointer<BSPathingCell> &cell);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *self, const BSPathingLocation &source);
extern const BSTSmartPointer<BSPathingCell> &BSPathingLocation_GetCell(const BSPathingLocation *self);
struct ScopedLocation : BSPathingLocation {
    explicit ScopedLocation(const BSPathingLocation &source) { BSPathingLocation_ctor_BSPathingLocation(this, source); }
    ~ScopedLocation() { BSPathingLocation_dtor(this); }
};
class BSPathingStart {
public:
    BSPathingLocation Location;   // 0x0
    float Tangent;   // 0x30
};
class BSPathingGoal {
public:
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char uiClientData = Location.uiClientData;
        BSPathingLocation_operator_assign(&Location, arLocation);
        Location.uiClientData = uiClientData;
    }

    float GetZAngle(const NiPoint3& arLocation, float afOnFailureValue) const;

    NiPoint3 TargetPoint;   // 0x0
    float fTargetAngleTolerance;   // 0xc
    BSPathingLocation Location;   // 0x10
    float fZDelta;   // 0x40
    float fGoalRadius;   // 0x44
    float fNormalizedSpeedAtGoal;   // 0x48
};
class PathingRequestFly {
public:
    // The last release invokes the first virtual slot with the deletion flag set.
    virtual void DeleteThis(unsigned int auiFlags);
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
    unsigned char pad_000c[4];
    BSPathingStart Start;   // 0x10
    BSPathingGoal Goal;   // 0x48
    unsigned char pad_0098[0x28];
    float fRadius;   // 0xc0 (ActorAttributes.fRadius)
    unsigned char pad_00c4[0x7c];
    RefHandle hActor;   // 0x140
    const void* pIdle;   // 0x148
    float fIdleTargetSpeed;   // 0x150
    float fHeightOffsetMin;   // 0x154
    float fHeightOffsetMax;   // 0x158
    bool bUseHeightOffset;   // 0x15c
};
class PathingRequestFlyLand : public PathingRequestFly {
public:
    RefHandle hLandingRef;   // 0x160
    NiPoint3 GroundLocation;   // 0x164
    int eLandingType;   // 0x170
    float SearchRadius;   // 0x174
    float SphereRadius;   // 0x178
    unsigned short MaxSearchAttempts;   // 0x17c
    bool bSearchOverrideGoalAngle;   // 0x17e
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned int count) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, count, sizeof(T));
    }
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T &operator[](unsigned int index) { return static_cast<T *>(this->data)[index]; }
};

// Locations travel by value. Each caller constructs a copy in the outgoing argument slot.
extern unsigned int BSTArray_Add_PathBuilderClosePoint(void *self, BSPathingLocation *location, NiPoint3 tangent);
extern unsigned int BSTArray_Add_QuestPathingRequest(void *self, BSPathingLocation *location);
class BSPathingNode {
public:
    BSPathingLocation Location;   // 0x0
    void* spActionAtNode;   // 0x30
    NiPoint3 Tangent;   // 0x38
};
class BSVirtualPathingNode {
public:
    BSPathingLocation Location;   // 0x0
    void* spActionAtNode;   // 0x30
};
class BSPathingSolution {
public:
    void AddNode(const BSPathingLocation& arLocation, const NiPoint3& arTangent)
    {
        BSPathingLocation copy;
        BSTArray_Add_PathBuilderClosePoint(&CurrentPathingNodes, BSPathingLocation_ctor_BSPathingLocation(&copy, arLocation), arTangent);
    }
    void AddVirtualNode(const BSPathingLocation &location) {
        BSPathingLocation copy;
        BSTArray_Add_QuestPathingRequest(&VirtualPathingNodes, BSPathingLocation_ctor_BSPathingLocation(&copy, location));
    }
    static __forceinline void ReserveNodes(BSTArray<BSPathingNode, BSTArrayHeapAllocator > &nodes, unsigned int count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&nodes);
        nodes.SetAllocSize(functor, nodes.capacity, count, sizeof(BSPathingNode));
    }
    static __forceinline void ReserveVirtualNodes(BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > &nodes, unsigned int count) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112> > functor(&nodes);
        const unsigned int capacity = *reinterpret_cast<const unsigned int *>(nodes.ExtendedBuffer) & 0x7fffffff;
        nodes.SetAllocSize(functor, capacity, count, sizeof(BSVirtualPathingNode));
    }

    void ClearCurrentDetailedPath();

    unsigned int uiRefCount;
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;   // 0x8
    int iFirstLoadedVirtualNodeIndex;   // 0x88
    int iLastLoadedVirtualNodeIndex;   // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;   // 0x90
};

namespace PathBuilderFlight {
struct ActionInfo {
    const void* pIdle;   // 0x0
    NiPoint3 Translation;   // 0x8
    float Rotation[4];   // 0x14
    float fDuration;   // 0x24
    float fAverageSpeed;   // 0x28
};
}

// CollectActionInfo receives the DEFAULT_OBJECT selector as a 32-bit integer.
extern void PathBuilderFlight_CollectActionInfo(int aeAction, NiPointer<TESObjectREFR>& arspRef, BSScrapArray<PathBuilderFlight::ActionInfo>& arActionInfoA, TESObjectREFR* apTargetRef);
// PathBuilderFlight::FindNavMeshLandingLocation
extern bool PathBuilderFlight_FindNavMeshLandingLocation(const BSTSmartPointer<PathingRequestFlyLand>& arspRequest, NiPointer<TESObjectREFR>& arspRef, float aActorRadius, BSPathingLocation& arLandingLoc);
// PathBuilderFlight::ValidateVector
extern bool PathBuilderFlight_ValidateVector(const PathingRequestFly& arRequest, const NiPoint3& arOrigin, const NiPoint3& arDest, float afRadius);
// PathBuilderFlight::GetFlightPositions
extern unsigned int PathBuilderFlight_GetFlightPositions(const BSTSmartPointer<PathingRequestFly>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA, float afRadius, const NiPoint3& aMovementAngle, bool abApplyInitialDir, bool abRetryOnFailureC);

namespace PathBuilderFlight {
void PadSolution(const BSTSmartPointer<PathingRequestFly>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspSolution, float afRadius);
void CalculateTangents(const BSTSmartPointer<BSPathingSolution>& aspSolution);

// src: PC_PDB_2019 0x14079ee80
bool BuildFlightLandPath(const BSTSmartPointer<PathingRequestFlyLand>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspSolution)
{
    bool bResult = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aspRequest->hActor, spref);
    if (spref) {
        RefHandle htarget = BSUntypedPointerHandle_21_5_hNull;
        Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
        if (pActor && pActor->pCurrentProcess) {
            RefHandle hfurniture;
            htarget = *AIProcess_GetCurrentFurniture(pActor->pCurrentProcess, &hfurniture);
        }
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(htarget, sptarget);

        PROCESS_TYPE eProcessLevel = PROCESS_TYPE_LOW;
        if (spref) {
            pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
            if (pActor && pActor->pCurrentProcess)
                eProcessLevel = Actor_GetProcessLevel(pActor);
        }

        NiPoint3 movementAngle;
        if (spref) {
            pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
            if (pActor)
                IMovementState_GetDirectionAngles(pActor, movementAngle, false);
            else
                movementAngle = spref->data.Angle;
        }

        const float fRadius = aspRequest->fRadius;
        aspRequest->Goal.fNormalizedSpeedAtGoal = 0.0f;

        BSScrapArray<ActionInfo> actionInfoA(8);
        PathBuilderFlight_CollectActionInfo(0x4e, spref, actionInfoA, sptarget);

        ScopedLocation destination(aspRequest->Goal.Location);
        if (aspRequest->SearchRadius == 0.0f || PathBuilderFlight_FindNavMeshLandingLocation(aspRequest, spref, fRadius, destination)) {
            aspRequest->GroundLocation = destination.Location;

            for (unsigned int i = 0; !bResult && i < actionInfoA.size; ++i) {
                NiPoint3 offset = actionInfoA[i].Translation;
                if ((aspRequest->Goal.Location.uiClientData & 0xc) == 4) {
                    NiMatrix3 rot;
                    {
                        const BSPathingGoal& rGoal = aspRequest->Goal;
                        XMMATRIX m = XMMatrixRotationZ(-rGoal.GetZAngle(rGoal.Location.Location, FLT_MAX));
                        _mm_store_ps(rot.m_pEntry[0].m_pt, m.r[0]);
                        _mm_store_ps(rot.m_pEntry[1].m_pt, m.r[1]);
                        _mm_store_ps(rot.m_pEntry[2].m_pt, m.r[2]);
                    }
                    const NiPoint3& rTranslation = actionInfoA[i].Translation;
                    offset = rot * rTranslation;
                }

                NiPoint3 offsetLandingLocation = aspRequest->GroundLocation - offset;
                if (i < actionInfoA.size - 1) {
                    NiPoint3 direction;
                    const float length = offset.Length();
                    if (length > 1.0e-6f) {
                        direction = offset / length;
                    } else {
                        direction = NiPoint3(0,0,0);
                    }
                    float fScale;
                    if (direction.z != 0.0f)
                        fScale = fRadius * 2.0f / fabsf(direction.z);
                    else
                        fScale = fRadius;
                    direction *= fScale;
                    const NiPoint3 &ground = aspRequest->GroundLocation;
                    if (!PathBuilderFlight_ValidateVector(*aspRequest, offsetLandingLocation, ground - direction, fRadius))
                        continue;
                }

                if (eProcessLevel == PROCESS_TYPE_HIGH || eProcessLevel == PROCESS_TYPE_MIDDLE_HIGH) {
                    PathingRequestFlyLand* pRequest = aspRequest.pPointer;
                    {
                        BSPathingLocation landing;
                        pRequest->Goal.SetLocation(*BSPathingLocation_ctor_BSPathingLocation_2(
                            &landing, offsetLandingLocation, BSPathingLocation_GetCell(&pRequest->Start.Location)));
                        BSPathingLocation_dtor(&landing);
                    }

                    BSScrapArray<NiPoint3> positionsA(32);
                    {
                        BSTSmartPointer<PathingRequestFly> request = { aspRequest.pPointer };
                        if (request.pPointer)
                            request->IncRef();
                        // Retain the converted pointer across the call for the matching release.
                        PathingRequestFly *held = request.pPointer;
                        PathBuilderFlight_GetFlightPositions(request, positionsA, fRadius, movementAngle, true, true);
                        if (held && held->DecRef() == 0)
                            request->DeleteThis(1);
                    }

                    BSPathingSolution::ReserveNodes(aspSolution->CurrentPathingNodes, positionsA.size + 3);
                    aspSolution->AddNode(aspRequest->Start.Location, NiPoint3_ZERO_2);
                    for (unsigned int k = 0; k < positionsA.size; ++k) {
                        const NiPoint3 *positions = static_cast<NiPoint3 *>(positionsA.data);
                        BSPathingLocation waypoint;
                        aspSolution->AddNode(*BSPathingLocation_ctor_BSPathingLocation_2(
                            &waypoint, positions[k], BSPathingLocation_GetCell(&aspRequest->Start.Location)), NiPoint3_ZERO_2);
                        BSPathingLocation_dtor(&waypoint);
                    }
                    aspSolution->AddNode(aspRequest->Goal.Location, NiPoint3_ZERO_2);
                }

                if (offsetLandingLocation != aspRequest->Goal.Location.Location && i != actionInfoA.size - 1) {
                    aspSolution->ClearCurrentDetailedPath();
                    continue;
                }

                if (eProcessLevel == PROCESS_TYPE_HIGH || eProcessLevel == PROCESS_TYPE_MIDDLE_HIGH)
                {
                    BSTSmartPointer<PathingRequestFly> request = { aspRequest.pPointer };
                    if (request.pPointer)
                        request->IncRef();
                    PathingRequestFly *held = request.pPointer;
                    PadSolution(request, aspSolution, fRadius);
                    if (held && held->DecRef() == 0)
                        request->DeleteThis(1);
                }

                aspRequest->pIdle = actionInfoA[i].pIdle;
                aspRequest->fIdleTargetSpeed = actionInfoA[i].fAverageSpeed;

                BSPathingSolution::ReserveVirtualNodes(aspSolution->VirtualPathingNodes, 2);
                aspSolution->AddVirtualNode(aspRequest->Start.Location);
                aspSolution->AddVirtualNode(aspRequest->Goal.Location);
                CalculateTangents(aspSolution);
                bResult = true;
            }
        }
    }
    return bResult;
}
}
}   // namespace ns_PathBuilderFlight_BuildFlightLandPath
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
