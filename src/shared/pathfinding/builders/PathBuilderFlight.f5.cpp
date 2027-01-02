// Functions of shared/pathfinding/builders/PathBuilderFlight in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NDEBUG    // the game was built without the checks of DirectXMath.h
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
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
#include "BSTArray.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include <DirectXMath.h>
#include "enums/DEFAULT_OBJECT.h"
#include "TESObjectREFR.h"
#include <new>
#include "shared/NiQuaternion.h"
#include "shared/SubgraphIdentifier.h"
#include "SEX.h"
#include "IKeywordFormBase.h"
#include "types/TESRace.h"
#include "types/EVENT_COLLECT_FILTER.h"
#include "BSFixedString.h"

// @f4 0x14079b500  shared/pathfinding/builders/PathBuilderFlight.cpp:328
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PathBuilderFlight_BuildFlightPath {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    unsigned char pad_0030[0x90];
    NiPoint3 Angle;   // 0xc0 (data.Angle)
    unsigned char pad_00cc[0x44];
};
class ActorState : public IMovementState {
public:
    unsigned char pad_0008[0x1d0];
};
enum PROCESS_TYPE {
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};
class AIProcess;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    AIProcess* pCurrentProcess;   // 0x300
};

extern PROCESS_TYPE Actor_GetProcessLevel(const Actor* apActor);   // Actor::GetProcessLevel

class BSPathingCell;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pPointer; }
    T& operator*() const { return *pPointer; }
    T* pPointer;
};

class BSNavmeshInfo;
class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSTSmartPointer<BSPathingCell>& aspCell);
    BSPathingLocation(const BSPathingLocation& arLoc);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);
    const BSTSmartPointer<BSPathingCell>& GetCell() const;

    NiPoint3 Location;   // 0x0
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const void* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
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
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;   // 0x0
    float fTargetAngleTolerance;   // 0xc
    BSPathingLocation Location;   // 0x10
    float fZDelta;   // 0x40
    float fGoalRadius;   // 0x44
    float fNormalizedSpeedAtGoal;   // 0x48
};
class PathingRequestFly {
public:
    virtual ~PathingRequestFly();
    unsigned int uiRefCount;
    BSPathingStart Start;   // 0x10
    BSPathingGoal Goal;   // 0x48
    unsigned char pad_0098[0x28];
    float fRadius;   // 0xc0 (ActorAttributes.fRadius)
    unsigned char pad_00c4[0x7c];
    BSPointerHandle<TESObjectREFR> hActor;   // 0x140
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserveSize)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        InitialReserve(functor, auiReserveSize, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    void Reserve(uint32_t auiSize)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        SetAllocSize(functor, this->capacity, auiSize, sizeof(T));
    }
    template <class A0> uint32_t Add(A0 aP0);
    template <class A0, class A1> uint32_t Add(A0 aP0, A1 aP1);
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return QBuffer()[auiIndex]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};
template <int N> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t bLocal : 1;
    union {
        void* data;
        char local[N];
    };
};

class MovementMessage;
class BSPathingNode {
public:
    BSPathingLocation Location;   // 0x0
    MovementMessage* spActionAtNode;   // 0x30
    NiPoint3 Tangent;   // 0x38
};
class BSVirtualPathingNode {
public:
    BSPathingLocation Location;   // 0x0
    MovementMessage* spActionAtNode;   // 0x30
};
class BSPathingSolution {
public:
    void AddNode(const BSPathingLocation& arLocation, const NiPoint3& arTangent)
    {
        CurrentPathingNodes.Add<BSPathingLocation, NiPoint3>(arLocation, arTangent);
    }

    unsigned int uiRefCount;
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;   // 0x8
    int iFirstLoadedVirtualNodeIndex;   // 0x88
    int iLastLoadedVirtualNodeIndex;   // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;   // 0x90
};

// PathBuilderFlight::GetFlightPositions
extern unsigned int PathBuilderFlight_GetFlightPositions(const BSTSmartPointer<PathingRequestFly>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA, float afRadius, const NiPoint3& aMovementAngle, bool abApplyInitialDir, bool abRetryOnFailureC);

namespace PathBuilderFlight {
bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius);
void PadSolution(const BSTSmartPointer<PathingRequestFly>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspSolution, float afRadius);
void CalculateTangents(const BSTSmartPointer<BSPathingSolution>& aspSolution);

// src: PC_PDB_2019 0x14079b500
bool BuildFlightPath(const BSTSmartPointer<PathingRequestFly>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspSolution)
{
    bool bResult = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hActor, spref);
    if (spref) {
        PROCESS_TYPE eProcessLevel = PROCESS_TYPE_LOW;
        Actor* pActor = spref->cFormType == ACHR_ID ? static_cast<Actor*>(spref.pObject) : 0;
        if (pActor && pActor->pCurrentProcess)
            eProcessLevel = Actor_GetProcessLevel(pActor);

        const float fflightRadius = aspRequest->fRadius;
        PathingRequestFly* pRequest = aspRequest.pPointer;
        pRequest->Goal.fNormalizedSpeedAtGoal = 1.0f;
        const NiPoint3& rGoalPos = pRequest->Goal.Location.Location;
        const float fGoalZ = rGoalPos.z;
        NiPoint3 destPos = rGoalPos;
        const bool bValid = ValidateFlightPathLocation(*pRequest, destPos, fflightRadius);
        aspRequest->Goal.SetLocation(BSPathingLocation(destPos, aspRequest->Start.Location.GetCell()));

        if (eProcessLevel == PROCESS_TYPE_HIGH || eProcessLevel == PROCESS_TYPE_MIDDLE_HIGH) {
            NiPoint3 movementAngle;
            pActor = spref->cFormType == ACHR_ID ? static_cast<Actor*>(spref.pObject) : 0;
            if (pActor)
                pActor->GetDirectionAngles(movementAngle, false);
            else
                movementAngle = spref->Angle;

            BSScrapArray<NiPoint3> positionsA(32);
            PathBuilderFlight_GetFlightPositions(aspRequest, positionsA, fflightRadius, movementAngle, true, true);

            aspSolution->CurrentPathingNodes.Reserve(positionsA.size + 3);
            aspSolution->AddNode(aspRequest->Start.Location, NiPoint3_ZERO);
            for (unsigned int i = 0; i < positionsA.size; ++i)
                aspSolution->AddNode(BSPathingLocation(positionsA[i], aspRequest->Start.Location.GetCell()), NiPoint3_ZERO);

            if (fabsf(aspRequest->Goal.Location.Location.z - fGoalZ) <= aspRequest->Goal.fGoalRadius) {
                const NiPoint3& rNewGoalPos = aspRequest->Goal.Location.Location;
                NiPoint3 dest = rNewGoalPos;
                float fDelta = aspSolution->CurrentPathingNodes[aspSolution->CurrentPathingNodes.size - 1].Location.Location.z - dest.z;
                if (fDelta > 0.0f) {
                    const float fMax = aspRequest->Goal.fGoalRadius - (dest.z - fGoalZ);
                    if (fDelta >= fMax)
                        fDelta = fMax;
                } else if (fDelta < 0.0f) {
                    if (!bValid) {
                        NiPoint3 minPos(destPos.x, destPos.y, -FLT_MAX);
                        ValidateFlightPathLocation(*aspRequest, minPos, fflightRadius);
                        float fMin = minPos.z - destPos.z;
                        if (fMin <= -aspRequest->Goal.fGoalRadius)
                            fMin = -aspRequest->Goal.fGoalRadius;
                        if (fDelta <= fMin)
                            fDelta = fMin;
                    } else {
                        fDelta = 0.0f;
                    }
                }
                dest.z += fDelta;

                BSPathingLocation destLocation(dest, aspRequest->Goal.Location.GetCell());
                aspRequest->Goal.SetLocation(destLocation);
                aspSolution->AddNode(destLocation, NiPoint3_ZERO);
            } else {
                aspSolution->AddNode(aspRequest->Goal.Location, NiPoint3_ZERO);
            }

            PadSolution(aspRequest, aspSolution, fflightRadius);
            CalculateTangents(aspSolution);
        }

        aspSolution->VirtualPathingNodes.Reserve(2);
        aspSolution->VirtualPathingNodes.Add(aspRequest->Start.Location);
        aspSolution->VirtualPathingNodes.Add(aspRequest->Goal.Location);

        bResult = fabsf(aspRequest->Goal.Location.Location.z - fGoalZ) <= aspRequest->Goal.fGoalRadius;
    }
    return bResult;
}
}
}   // namespace ns_PathBuilderFlight_BuildFlightPath
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14079ee80  shared/pathfinding/builders/PathBuilderFlight.cpp:1037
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
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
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
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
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

extern const NiPoint3 NiPoint3_ZERO;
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
extern BSPathingLocation *BSPathingLocation_ctor_2(BSPathingLocation *self, const BSPathingLocation &source);
extern BSPathingLocation *BSPathingLocation_ctor_BSTSmartPointer(BSPathingLocation *self, const NiPoint3 &point, const BSTSmartPointer<BSPathingCell> &cell);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *self, const BSPathingLocation &source);
extern const BSTSmartPointer<BSPathingCell> &BSPathingLocation_GetCell(const BSPathingLocation *self);
struct ScopedLocation : BSPathingLocation {
    explicit ScopedLocation(const BSPathingLocation &source) { BSPathingLocation_ctor_2(this, source); }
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
class TESIdleForm;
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
extern unsigned int BSTArray_Add_BSPathingNode(void *self, BSPathingLocation *location, NiPoint3 tangent);
extern unsigned int BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(void *self, BSPathingLocation *location);
class MovementMessage;
class BSPathingNode {
public:
    BSPathingLocation Location;   // 0x0
    MovementMessage* spActionAtNode;   // 0x30
    NiPoint3 Tangent;   // 0x38
};
class BSVirtualPathingNode {
public:
    BSPathingLocation Location;   // 0x0
    MovementMessage* spActionAtNode;   // 0x30
};
class BSPathingSolution {
public:
    void AddNode(const BSPathingLocation& arLocation, const NiPoint3& arTangent)
    {
        BSPathingLocation copy;
        BSTArray_Add_BSPathingNode(&CurrentPathingNodes, BSPathingLocation_ctor_2(&copy, arLocation), arTangent);
    }
    void AddVirtualNode(const BSPathingLocation &location) {
        BSPathingLocation copy;
        BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(&VirtualPathingNodes, BSPathingLocation_ctor_2(&copy, location));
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
    bool bsuccess = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aspRequest->hActor, spref);
    if (spref) {
        RefHandle htarget = BSUntypedPointerHandle_21_5_hNull;
        Actor* pActor = spref->cFormType == ACHR_ID ? static_cast<Actor*>(spref.m_pObject) : 0;
        if (pActor && pActor->pCurrentProcess) {
            RefHandle hfurniture;
            htarget = *AIProcess_GetCurrentFurniture(pActor->pCurrentProcess, &hfurniture);
        }
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(htarget, sptarget);

        PROCESS_TYPE eProcessLevel = PROCESS_TYPE_LOW;
        if (spref) {
            pActor = spref->cFormType == ACHR_ID ? static_cast<Actor*>(spref.m_pObject) : 0;
            if (pActor && pActor->pCurrentProcess)
                eProcessLevel = Actor_GetProcessLevel(pActor);
        }

        NiPoint3 movementAngle;
        if (spref) {
            pActor = spref->cFormType == ACHR_ID ? static_cast<Actor*>(spref.m_pObject) : 0;
            if (pActor)
                IMovementState_GetDirectionAngles(pActor, movementAngle, false);
            else
                movementAngle = spref->data.Angle;
        }

        const float fflightRadius = aspRequest->fRadius;
        aspRequest->Goal.fNormalizedSpeedAtGoal = 0.0f;

        BSScrapArray<ActionInfo> actionInfoA(8);
        PathBuilderFlight_CollectActionInfo(DO_ACTION_FLY_STOP, spref, actionInfoA, sptarget);

        ScopedLocation destination(aspRequest->Goal.Location);
        if (aspRequest->SearchRadius == 0.0f || PathBuilderFlight_FindNavMeshLandingLocation(aspRequest, spref, fflightRadius, destination)) {
            aspRequest->GroundLocation = destination.Location;

            for (unsigned int i = 0; !bsuccess && i < actionInfoA.size; ++i) {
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
                        fScale = fflightRadius * 2.0f / fabsf(direction.z);
                    else
                        fScale = fflightRadius;
                    direction *= fScale;
                    const NiPoint3 &ground = aspRequest->GroundLocation;
                    if (!PathBuilderFlight_ValidateVector(*aspRequest, offsetLandingLocation, ground - direction, fflightRadius))
                        continue;
                }

                if (eProcessLevel == PROCESS_TYPE_HIGH || eProcessLevel == PROCESS_TYPE_MIDDLE_HIGH) {
                    PathingRequestFlyLand* pRequest = aspRequest.pPointer;
                    {
                        BSPathingLocation landing;
                        pRequest->Goal.SetLocation(*BSPathingLocation_ctor_BSTSmartPointer(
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
                        PathBuilderFlight_GetFlightPositions(request, positionsA, fflightRadius, movementAngle, true, true);
                        if (held && held->DecRef() == 0)
                            request->DeleteThis(1);
                    }

                    BSPathingSolution::ReserveNodes(aspSolution->CurrentPathingNodes, positionsA.size + 3);
                    aspSolution->AddNode(aspRequest->Start.Location, NiPoint3_ZERO);
                    for (unsigned int j = 0; j < positionsA.size; ++j) {
                        const NiPoint3 *positions = static_cast<NiPoint3 *>(positionsA.data);
                        BSPathingLocation waypoint;
                        aspSolution->AddNode(*BSPathingLocation_ctor_BSTSmartPointer(
                            &waypoint, positions[j], BSPathingLocation_GetCell(&aspRequest->Start.Location)), NiPoint3_ZERO);
                        BSPathingLocation_dtor(&waypoint);
                    }
                    aspSolution->AddNode(aspRequest->Goal.Location, NiPoint3_ZERO);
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
                    PadSolution(request, aspSolution, fflightRadius);
                    if (held && held->DecRef() == 0)
                        request->DeleteThis(1);
                }

                aspRequest->pIdle = actionInfoA[i].pIdle;
                aspRequest->fIdleTargetSpeed = actionInfoA[i].fAverageSpeed;

                BSPathingSolution::ReserveVirtualNodes(aspSolution->VirtualPathingNodes, 2);
                aspSolution->AddVirtualNode(aspRequest->Start.Location);
                aspSolution->AddVirtualNode(aspRequest->Goal.Location);
                CalculateTangents(aspSolution);
                bsuccess = true;
            }
        }
    }
    return bsuccess;
}
}
}   // namespace ns_PathBuilderFlight_BuildFlightLandPath
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14079f880  shared/pathfinding/builders/PathBuilderFlight.cpp:1173
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_PathBuilderFlight_BuildFlightTakeOffPath {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingDoor;
class TESIdleForm;
class HandleManager;

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
  public:
    class Entry
    {
      public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager> class BSPointerHandleManagerInterface
{
  public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut);
};
// src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation
{
  public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode
{
  public:
    BSPathingLocation Location;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
};

// src: PC_PDB_2019 BSPathingNode
class BSPathingNode
{
  public:
    BSPathingLocation Location;
    NiPoint3 Tangent;
    float Tangent_y;
    uint64_t unk40;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocatorCore
class BSTSmallArrayHeapAllocatorCore
{
  public:
    uint32_t QAllocSize() const { return uiAllocSize; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocator
template <uint32_t N> class BSTSmallArrayHeapAllocator
{
  public:
    uint32_t QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[N + 8];
    } ExtendedBuffer;
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;


// src: PC_PDB_2019 BSTArray
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    uint32_t QAllocSize() const { return Allocator::QAllocSize(); }
    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), auiAllocSize,
                                          sizeof(T));
    }
    template <class A> unsigned int Add(A aArg);
    template <class A, class B> unsigned int Add(A aArg1, B aArg2);
};

template <class T> class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
  public:
    ~BSTArray() { Clear(true); }
    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            T* pItem = static_cast<T*>(QBuffer());
            for (unsigned int i = 0; i < size; ++i, ++pItem)
                pItem->~T();
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
    void InitialReserve(unsigned int auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
    }
    unsigned int Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
  public:
    explicit BSScrapArray(unsigned int auiReserveSize) { this->InitialReserve(auiReserveSize); }
};

// src: PC_PDB_2019 BSPathingSolution
class BSPathingSolution : public BSIntrusiveRefCounted
{
  public:
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 BSPathingStart
class BSPathingStart
{
  public:
    BSPathingLocation Location;
    float Tangent;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
  public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PC_PDB_2019 BSPathingActorAttributes
class BSPathingLockData;
class BSPathingActorAttributes
{
  public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSPathingLockData* spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
};

// src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingRequest();

    // Q14: the goal becomes the start location at full speed; the goal keeps its own client data
    void SetGoalToStart()
    {
        Goal.fNormalizedSpeedAtGoal = 1.0f;
        unsigned char uiClientData = Goal.Location.uiClientData;
        Goal.Location = Start.Location;
        Goal.Location.uiClientData = uiClientData;
    }

    BSPathingStart Start;
    BSPathingGoal Goal;
    void* Restrictions[3];
    float SearchParameters_fPreferredCostFactor;
    float SearchParameters_fTangentSmoothingFactor;
    void* pParameters;
    BSPathingActorAttributes ActorAttributes;
};

// src: PC_PDB_2019 PathingRequestFly
class PathingRequestFly : public BSPathingRequest
{
  public:
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t spDefaultParameters_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t OptionalStartArray_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    const TESIdleForm* pIdle;
};

// src: PC_PDB_2019 PathingRequestFlyTakeOff
class PathingRequestFlyTakeOff : public PathingRequestFly
{
};

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_ACTION_FLY_START = 0x4d,
    DEFAULT_OBJECT_ACTION_HOVER_START = 0x50
};

namespace PathBuilderFlight
{
    class ActionInfo
    {
      public:
        ActionInfo() : pIdle(0), Translation(NiPoint3::ZERO), fDuration(0), fAverageSpeed(0) {}

        const TESIdleForm* pIdle;   // 0x00
        NiPoint3 Translation;       // 0x08
        NiQuaternion Rotation;      // 0x14
        float fDuration;            // 0x24
        float fAverageSpeed;        // 0x28
    };

    void CollectActionInfo(DEFAULT_OBJECT aeAction, NiPointer<TESObjectREFR>& arspRef,
                           BSScrapArray<ActionInfo>& arActionInfo, TESObjectREFR* apTarget);
    bool ValidateVector(const PathingRequestFly& arRequest, const NiPoint3& arStart, const NiPoint3& arEnd,
                        float afRadius);
    bool BuildFlightTakeOffPath(const BSTSmartPointer<PathingRequestFlyTakeOff, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                                const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);
}


extern const float NiPoint3_ZERO_y;  // NiPoint3::ZERO.y
extern const float NiPoint3_ZERO_z;  // NiPoint3::ZERO.z

// Q14: NiPoint3::ZERO read field by field, its y and z by their own data addresses
struct ZeroPoint
{
    static NiPoint3 Get()
    {
        NiPoint3 kZero;
        kZero.x = NiPoint3::ZERO.x;
        kZero.y = NiPoint3_ZERO_y;
        kZero.z = NiPoint3_ZERO_z;
        return kZero;
    }
};


// The handle lookup, defined ahead of its caller: it reads the handle and writes only the smart pointer.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (aHandle.iBits)
    {
        const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class BGSAnimationSubGraphDataSingleton
{
  public:
    enum Role { SGR_MT = 0 };
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData();

        const void* pClipData;          // 0x00, a ClipGeneratorData
        const void* pAnimData;          // 0x08, a BoundAnimationData
        float fPlaybackSpeed;           // 0x10
        float fMotionWeight;            // 0x14
        float fCurrentTime;             // 0x18
    };

    bool GetAnimationEndpoint(float afScale, const BSScrapArray<UtilsClipData>& arClipData, NiPoint3& arTranslation, NiQuaternion& arRotation, float& arDuration);
}

namespace InteractionUtils
{
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;   // 0x00
        SubgraphIdentifier Identifier;              // 0x20
        const BSFixedString DynamicAnimationFilename;   // 0x28
        const TESIdleForm& rIdleToPlay;             // 0x30
    };

    bool CollectInteractionData(const TESRace& arRace, SEX aeSex, bool abFlag, BGSAnimationSubGraphDataSingleton::Role aeRole, unsigned int auiAction, const TESObjectREFR* apRef, const TESObjectREFR& arTarget, const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arDataA);
    bool CollectInteractionData(const TESRace& arRace, SEX aeSex, bool abFlag, BGSAnimationSubGraphDataSingleton::Role aeRole, unsigned int auiAction, const TESObjectREFR* apRef, const IKeywordFormBase* apKeywords, const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arDataA);
}

// src: PC_PDB_2019 0x14079fe60
// @f4-second-body 0x14079fe60
void PathBuilderFlight::CollectActionInfo(DEFAULT_OBJECT aeAction, NiPointer<TESObjectREFR>& arspRef,
                                          BSScrapArray<ActionInfo>& arActionInfo, TESObjectREFR* apTarget)
{
    if (!arspRef)
        return;
    BSScrapArray<InteractionUtils::InteractionData> actionIdlesA(8);
    TESObjectREFR* pRef = arspRef;
    Actor* pActor = pRef->cFormType == ACHR_ID ? static_cast<Actor*>(pRef) : 0;
    if (pActor)
    {
        if (apTarget)
            InteractionUtils::CollectInteractionData(*pActor->pRace, pActor->GetSex(), false, BGSAnimationSubGraphDataSingleton::SGR_MT, aeAction, pRef, *apTarget, 0, actionIdlesA);
        else
            InteractionUtils::CollectInteractionData(*pActor->pRace, pActor->GetSex(), false, BGSAnimationSubGraphDataSingleton::SGR_MT, aeAction, pRef, (const IKeywordFormBase*)0, 0, actionIdlesA);
    }
    for (unsigned int i = 0; i < actionIdlesA.QSize(); ++i)
    {
        ActionInfo info;
        info.pIdle = &actionIdlesA[i].rIdleToPlay;
        AnimationSystemUtils::GetAnimationEndpoint(arspRef->GetScale(), actionIdlesA[i].ClipData, info.Translation, info.Rotation, info.fDuration);
        if (info.fDuration > 0.0f)
            info.fAverageSpeed = sqrtf(info.Translation.x * info.Translation.x + info.Translation.y * info.Translation.y) / info.fDuration;
        arActionInfo.Add(info);
    }
}

namespace PathBuilderFlight
{
    bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius);
}

// Q14: same-unit definition of PathBuilderFlight::ValidateVector (0x1407a11a0) ahead of caller for intra-TU alias analysis
bool PathBuilderFlight::ValidateVector(const PathingRequestFly& arRequest, const NiPoint3& arOrigin,
                                       const NiPoint3& arDest, float afRadius)
{
    NiPoint3 kDest = arDest;
    ValidateFlightPathLocation(arRequest, kDest, afRadius);
    if (kDest != arDest)
        return false;
    NiPoint3 kDiff = arDest - arOrigin;
    float fLen = kDiff.UnitizeGetLength();
    unsigned int uiSteps = static_cast<unsigned int>(fLen / afRadius);
    bool bValid = true;
    for (unsigned int i = 0; i <= uiSteps && bValid; ++i)
    {
        NiPoint3 kPt = arOrigin + kDiff * (static_cast<float>(i) * afRadius);
        NiPoint3 kTest = kPt;
        ValidateFlightPathLocation(arRequest, kTest, afRadius);
        bValid = (kTest == kPt);
    }
    return bValid;
}

// Q14: inline normalization via NiPoint3::Length and operator*=
inline void UnitizePoint(NiPoint3& arPoint)
{
    float fLength = arPoint.Length();
    if (fLength > 1e-06f)
    {
        arPoint *= (1.0f / fLength);
    }
    else
    {
        arPoint.x = 0.0f;
        arPoint.y = 0.0f;
        arPoint.z = 0.0f;
    }
}

// src: PC_PDB_2019 0x14079f880
bool PathBuilderFlight::BuildFlightTakeOffPath(
    const BSTSmartPointer<PathingRequestFlyTakeOff, BSTSmartPointerIntrusiveRefCount>& aspRequest,
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
{
    using namespace DirectX;

    bool bFound = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hTarget, spref);
    if (spref)
    {
        aspSolution->VirtualPathingNodes.SetAllocSize(2);
        aspSolution->VirtualPathingNodes.Add(BSPathingLocation(aspRequest->Start.Location));
        aspSolution->VirtualPathingNodes.Add(BSPathingLocation(aspRequest->Start.Location));
        aspSolution->SetLoadedVirtualNodeIndices(0, 1);
        aspSolution->CurrentPathingNodes.SetAllocSize(2);
        aspSolution->CurrentPathingNodes.Add(BSPathingLocation(aspRequest->Start.Location), ZeroPoint::Get());
        aspSolution->CurrentPathingNodes.Add(BSPathingLocation(aspRequest->Start.Location), ZeroPoint::Get());

        aspRequest->SetGoalToStart();

        float fAngle = spref->data.Angle.z;
        float fRadius = aspRequest->ActorAttributes.fRadius;
        DEFAULT_OBJECT eAction = DEFAULT_OBJECT_ACTION_FLY_START;
        Actor* pActor = spref->cFormType == ACHR_ID ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
        if (pActor)
        {
            if (pActor->nFlyState == 3)
                eAction = DEFAULT_OBJECT_ACTION_HOVER_START;
            fRadius = pActor->GetFlightRadius();
        }

        BSScrapArray<ActionInfo> actionInfoA(8);
        CollectActionInfo(eAction, spref, actionInfoA, 0);

        XMMATRIX kRot = DirectX::XMMatrixRotationZ(-fAngle);
        NiMatrix3 rot;
        _mm_store_ps(rot.m_pEntry[0].m_pt, kRot.r[0]);
        _mm_store_ps(rot.m_pEntry[1].m_pt, kRot.r[1]);
        _mm_store_ps(rot.m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);  // Q14: the third row straight from the identity constant

        for (unsigned int i = 0; i < actionInfoA.QSize() && !bFound; ++i)
        {
            NiPoint3 kOffset = rot * actionInfoA[i].Translation;
            bool btenable = true;
            if (i < actionInfoA.QSize() - 1)
            {
                NiPoint3 kDir = kOffset;
                UnitizePoint(kDir);
                float fDist = fRadius;
                if (eAction == DEFAULT_OBJECT_ACTION_FLY_START)
                    fDist = (kDir.z != 0.0f) ? (fRadius * 2.0f / fabs(kDir.z)) : fRadius;
                btenable = ValidateVector(*aspRequest.pPtr, aspRequest->Start.Location.Location + kDir * fDist,
                                        aspRequest->Start.Location.Location + kOffset, fRadius);
            }
            if (btenable)
            {
                aspRequest->pIdle = actionInfoA[i].pIdle;
                bFound = true;
            }
        }
    }
    return bFound;
}
}   // namespace ns_PathBuilderFlight_BuildFlightTakeOffPath
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
