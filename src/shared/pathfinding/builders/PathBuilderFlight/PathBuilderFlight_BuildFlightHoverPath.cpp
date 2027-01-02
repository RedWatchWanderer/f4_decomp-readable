#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NDEBUG    // the game was built without the checks of DirectXMath.h
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "IKeywordFormBase.h"
#include <float.h>
#include <DirectXMath.h>
#include <math.h>
#include <new>
#include "shared/HandleManager.h"
#include "SEX.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingDoor.h"
#include "types/BGSAction.h"
#include "types/EVENT_COLLECT_FILTER.h"
#include "enums/DEFAULT_OBJECT.h"
#include "shared/NiQuaternion.h"
#include "shared/SubgraphIdentifier.h"


class BSPathingSpace : public BSIntrusiveRefCounted
{
public:
    virtual void GetType();
    virtual void IsEqual();
    virtual bool GetMinHeight(const NiPoint3& arPos, float afRadius, float& arfMinHeight) const;
    virtual ~BSPathingSpace();
};

class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount>& arspSpace) const;
};


template<class T0> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T0* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void Release(T0* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aspOther) : pPtr(aspOther.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    template<class U> BSTSmartPointer(const BSTSmartPointer<U, T1>& aspOther) : pPtr(aspOther.pPtr) { if (pPtr) _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount)); }
    ~BSTSmartPointer() { if (pPtr && pPtr->DecRef() == 0) delete pPtr; }
    T0* operator->() const { return pPtr; }
    T0& operator*() const { return *pPtr; }

    T0* pPtr;
};

template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& aspSmartPointerOut);
};

// src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    BSPathingLocation(const NiPoint3& arLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspCell);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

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
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
};

template<class T0> class BSTArray<T0, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    T0& operator[](uint32_t auiIndex) { return static_cast<T0*>(QBuffer())[auiIndex]; }
    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(), auiAllocSize, sizeof(T0));
    }
    template<class A> unsigned int Add(A aArg);
    template<class A, class B> unsigned int Add(A aArg1, B aArg2);
};

template<class T0> class BSTArray<T0, BSTSmallArrayHeapAllocator<112> > : public BSTSmallArrayHeapAllocator<112>, public BSTArrayBase
{
public:
    uint32_t QAllocSize() const { return reinterpret_cast<const BSTSmallArrayHeapAllocatorCore*>(ExtendedBuffer)->uiAllocSize; }
    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112> >(this), QAllocSize(), auiAllocSize, sizeof(T0));
    }
    template<class A> unsigned int Add(A aArg);
};

template<class T0> class BSTArray<T0, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }
    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            T0* pItem = static_cast<T0*>(QBuffer());
            for (uint32_t i = 0; i < size; ++i, ++pItem)
                pItem->~T0();
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
    void InitialReserve(uint32_t auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T0));
    }
    uint32_t QSize() const { return size; }
    T0& operator[](uint32_t auiIndex) { return static_cast<T0*>(QBuffer())[auiIndex]; }
    void RemoveAll() { size = 0; }
    void Add(const T0& arItem)
    {
        uint32_t uiIdx = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(T0));
        if (uiIdx != 0xffffffffu)
        {
            T0* pSlot = static_cast<T0*>(QBuffer()) + uiIdx;
            if (pSlot) new (pSlot) T0(arItem);
        }
    }
};

template<class T0> class BSScrapArray : public BSTArray<T0, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserveSize) { this->InitialReserve(auiReserveSize); }
};

namespace Movement
{
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }
        float Speeds[7][4];
    };
}
struct IMovementParameters
{
    virtual ~IMovementParameters();
    virtual float GetSpeed() const = 0;
};
float BSNavmeshMath_DoTrianglesOverlap2D_part(const IMovementState*);
float BSNavmeshMath_DoTrianglesOverlap2D_part_2(const IMovementState*, float);
void BSNavmeshMath_ComputeIntervalIntersectionLine_part(const IMovementState*, const Movement::MaxSpeeds&, NiPoint3&);

template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        bool IsValid(unsigned int aiAge) const { return (iHandleEntryBits & 0x4000000) && ((iHandleEntryBits & 0x3e00000) == aiAge); }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& aspSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        aspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(iAge) || (aspSmartPointerOut->m_uiRefCount >> 11) != iIndex)
            aspSmartPointerOut = 0;
    }
    else
    {
        aspSmartPointerOut = 0;
    }
    return aspSmartPointerOut != 0;
}

namespace MovementUtils
{
    float ComputeHeadingOffsetBetweenVectors(const NiPoint3& kFrom, const NiPoint3& kTo);
    float ComputePitchOffsetBetweenVectors(const NiPoint3& kFrom, const NiPoint3& kTo);
    float ComputePitchFromVector(const NiPoint3& kVector);
    float ComputeHeadingFromVector(const NiPoint3& kVector);
}

namespace BSRandom
{
    float Float(float fMin, float fMax);
}

extern float fFlightPathDefaultTurnSpeed;
extern unsigned char bFlightFavorXYCorrectionOnPathFailure_uValue_str;

inline float FlightClamp(float fValue, float fLow, float fHigh)
{
    if (fValue > fHigh) return fHigh;
    if (fValue < fLow) return fLow;
    return fValue;
}

inline float FlightACos(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f) return acosf(fValue);
        return 0.0f;
    }
    return 3.1415927f;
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

// src: PC_PDB_2019 BSPathingSolution
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void ClearCurrentDetailedPath();
    void AddCurrentNode(const BSPathingLocation& arLocation) { CurrentPathingNodes.Add(arLocation, NiPoint3::ZERO); }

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
    float GetZAngle(const NiPoint3& arFrom, float afDefault) const;

    float TargetPoint_x;
    float TargetPoint_y;
    float TargetPoint_z;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};


// src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    void SetGoalLocation(const BSPathingLocation& arLocation)
    {
        unsigned char uiClientData = Goal.Location.uiClientData;
        Goal.Location = arLocation;
        Goal.Location.uiClientData = uiClientData;
    }

    void SetGoalAngle(float afAngle)
    {
        Goal.Location.uiClientData &= ~8;
        Goal.Location.uiClientData |= 4;
        Goal.TargetPoint_x = afAngle;
        Goal.fTargetAngleTolerance = 0.0f;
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
    IMovementParameters* pFlyParameters;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t OptionalStartArray_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    const TESIdleForm* pIdle;
    float fIdleTargetSpeed;
    float fHeightOffsetMin;
    float fHeightOffsetMax;
    bool bUseHeightOffset;
};

// src: PC_PDB_2019 PathingRequestFlyHover
class PathingRequestFlyHover : public PathingRequestFly
{
public:
    NiPoint3 HoverLocation;
    BSTArray<BSPathingGoal, BSTArrayHeapAllocator> GoalsA;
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

    void CollectActionInfo(DEFAULT_OBJECT aeAction, NiPointer<TESObjectREFR>& arspRef, BSScrapArray<ActionInfo>& arActionInfo, TESObjectREFR* apTarget);
    bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius);
    bool ValidateVector(const PathingRequestFly& arRequest, const NiPoint3& arStart, const NiPoint3& arEnd, float afRadius);
    void PadSolution(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution, float afRadius);
    void GetMaxSpeeds(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, float& afSpeed, float& afMaxTurnSpeed);
    void SmoothPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA);
    void CalculateTangents(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);
    bool BuildFlightHoverPath(const BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);
}

int Actor_GetProcessLevel(const Actor* apActor);  // Actor::GetProcessLevel
void IMovementState_GetDirectionAngles(const IMovementState* apState, NiPoint3& arAngles, bool abHeading);  // IMovementState::GetDirectionAngles

void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRotation.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);
}

// @f4-second-body 0x1407a13b0
void PathBuilderFlight::SmoothPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA)
{
    uint32_t uiCount = arPositionsA.QSize();
    if (uiCount > 2)
    {
        NiPoint3 kGoal = aspRequest->Goal.Location.Location;
        if (kGoal.z < aspRequest->Start.Location.Location.z)
        {
            for (uint32_t i = uiCount - 1; i > 0; --i)
            {
                const NiPoint3& rNext = (i == arPositionsA.QSize() - 1) ? kGoal : arPositionsA[i + 1];
                if (rNext.z > arPositionsA[i].z)
                {
                    arPositionsA[i].z = (rNext.z + arPositionsA[i - 1].z) * 0.5f;
                }
            }
        }
    }
}

// @f4-second-body 0x1407a1a70
void PathBuilderFlight::GetMaxSpeeds(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, float& arfSpeed, float& arfMaxTurnSpeed)
{
    arfSpeed = 0.0f;
    arfMaxTurnSpeed = 0.0f;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hTarget, spref);
    if (spref)
    {
        Actor* pActor = spref->cFormType == ACHR_ID ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
        const IMovementState* pState = pActor;
        if (aspRequest->pFlyParameters)
            arfSpeed = BSNavmeshMath_DoTrianglesOverlap2D_part_2(pState, aspRequest->pFlyParameters->GetSpeed());
        else
            arfSpeed = BSNavmeshMath_DoTrianglesOverlap2D_part(pState);
        Movement::MaxSpeeds maxSpeeds;
        NiPoint3 rotSpeed;
        BSNavmeshMath_ComputeIntervalIntersectionLine_part(pState, maxSpeeds, rotSpeed);
        arfMaxTurnSpeed = rotSpeed.z;
    }
}

// @f4-second-body 0x1407a11a0
bool PathBuilderFlight::ValidateVector(const PathingRequestFly& arRequest, const NiPoint3& arStart, const NiPoint3& arEnd, float afRadius)
{
    NiPoint3 kCheck = arEnd;
    ValidateFlightPathLocation(arRequest, kCheck, afRadius);
    if (kCheck != arEnd)
        return false;
    NiPoint3 kDir = arEnd - arStart;
    float fLen = kDir.UnitizeGetLength();
    uint32_t uiSteps = static_cast<uint32_t>(fLen / afRadius);
    bool bOk = true;
    for (uint32_t i = 0; bOk && i <= uiSteps; ++i)
    {
        NiPoint3 kPt = arStart + kDir * (static_cast<float>(i) * afRadius);
        NiPoint3 kTest = kPt;
        ValidateFlightPathLocation(arRequest, kTest, afRadius);
        bOk = (kTest == kPt);
    }
    return bOk;
}

// @f4-second-body 0x1407a1490
void PathBuilderFlight::PadSolution(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution, float afRadius)
{
    if (aspSolution->CurrentPathingNodes.QSize() >= 2)
    {
        uint32_t uiSize = aspSolution->CurrentPathingNodes.QSize();
        NiPoint3 kLast = aspSolution->CurrentPathingNodes[uiSize - 1].Location.Location;
        NiPoint3 kDir = kLast - aspSolution->CurrentPathingNodes[uiSize - 2].Location.Location;
        kDir.Unitize();
        NiPoint3 kPad = kLast + kDir * afRadius * 2.0f;
        ValidateFlightPathLocation(*aspRequest, kPad, afRadius);
        aspSolution->AddCurrentNode(BSPathingLocation(kPad, aspRequest->Start.Location.GetCell()));
    }
}

// @f4-second-body 0x1407a0160
unsigned int PathBuilderFlight_GetFlightPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA, float afRadius, const NiPoint3& aMovementAngle, bool abApplyInitialDir, bool abRetryOnFailure)
{
    unsigned int uiRetries = 0;
    if ((aspRequest->Goal.Location.Location - aspRequest->Start.Location.Location).Length() >= 0.1f)
    {
        float fStep = afRadius * 2.0f;
        if (!(fStep > 0.0f))
            fStep = aspRequest->ActorAttributes.fRadius;

        float fSpeed = 0.0f;
        float fMaxTurnSpeed = 0.0f;
        NiMatrix3 currentRot;
        NiPoint3 pathPos;
        NiPoint3 currentDirection;
        float fMinHeight;
        NiPoint3 targetDir;
        PathBuilderFlight::GetMaxSpeeds(aspRequest, fSpeed, fMaxTurnSpeed);
        if (fMaxTurnSpeed == 0.0f)
            fMaxTurnSpeed = fFlightPathDefaultTurnSpeed;
        if (fSpeed < fStep)
            fSpeed = fStep;
        float fMaxAngle = fStep / fSpeed * fMaxTurnSpeed;
        float fMinAngle = fMaxAngle * 0.25f;

        currentRot.FromEulerAnglesZXY(aMovementAngle.z, aMovementAngle.x, aMovementAngle.y);
        currentDirection.x = currentRot.m_pEntry[1].v.x;
        currentDirection.y = currentRot.m_pEntry[1].v.y;
        currentDirection.z = currentRot.m_pEntry[1].v.z;
        currentDirection.Unitize();

        NiPoint3 kAwayDir = aspRequest->Start.Location.Location - aspRequest->Goal.Location.Location;
        kAwayDir.Unitize();

        pathPos = aspRequest->Start.Location.Location;
        NiPoint3 kToGoal = aspRequest->Goal.Location.Location - pathPos;
        float fDistance = kToGoal.UnitizeGetLength();

        unsigned int uiInitialSteps;
        if (fDistance <= fStep && FlightACos(currentDirection * -kAwayDir) > fMaxAngle)
            uiInitialSteps = 2;
        else
            uiInitialSteps = abApplyInitialDir ? 1 : 0;

        unsigned int uiStep = 0;
        bool bContinue = true;
        bool bApproaching = false;
        unsigned int uiStuck = 0;
        while ((fDistance > fStep * 2.0f || uiStep < uiInitialSteps) && bContinue)
        {
            if (uiStep != 0 || uiInitialSteps == 0)
            {
                targetDir = (uiStep >= uiInitialSteps) ? kToGoal : kAwayDir;
                float fHeading = MovementUtils::ComputeHeadingOffsetBetweenVectors(currentDirection, targetDir);
                float fPitch = MovementUtils::ComputePitchOffsetBetweenVectors(currentDirection, targetDir);
                if (fabsf(fHeading) >= fabsf(fPitch))
                {
                    fHeading = FlightClamp(fHeading, -fMaxAngle, fMaxAngle);
                    float fRem = fMaxAngle - fabsf(fHeading);
                    if (fRem < fMinAngle) fRem = fMinAngle;
                    fPitch = FlightClamp(fPitch, -fRem, fRem);
                }
                else
                {
                    fPitch = FlightClamp(fPitch, -fMaxAngle, fMaxAngle);
                    float fRem = fMaxAngle - fabsf(fPitch);
                    if (fRem < fMinAngle) fRem = fMinAngle;
                    fHeading = FlightClamp(fHeading, -fRem, fRem);
                }
                NiMatrix3 rotZ;
                NiMatrix3 rot;
                NiMatrix3 rotX;
                rotZ.MakeZRotation(fHeading);
                rotX.MakeXRotation(-fPitch);
                rot = rotZ * rotX;
                currentRot = currentRot * rot;
                currentDirection.x = currentRot.m_pEntry[1].v.x;
                currentDirection.y = currentRot.m_pEntry[1].v.y;
                currentDirection.z = currentRot.m_pEntry[1].v.z;
                currentDirection.Unitize();
            }

            NiPoint3 kLastPos = pathPos;
            fMinHeight = -FLT_MAX;
            pathPos += currentDirection * fStep;
            bool bInSpace;
            {
                const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& spCell = aspRequest->Start.Location.GetCell();
                BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount> spSpace;
                spCell.pPtr->GetSpace(spSpace);
                bInSpace = spSpace->GetMinHeight(pathPos, afRadius, fMinHeight);
            }
            fMinHeight += afRadius;
            bool bBelowMin = fMinHeight > pathPos.z;
            if ((aspRequest->bUseHeightOffset && bInSpace) || bBelowMin)
            {
                pathPos.z = fMinHeight;
                if (aspRequest->bUseHeightOffset && !bBelowMin)
                    pathPos.z += BSRandom::Float(aspRequest->fHeightOffsetMin, aspRequest->fHeightOffsetMax);
                currentDirection = pathPos - kLastPos;
                currentDirection.Unitize();
                float fPitchNow = -MovementUtils::ComputePitchFromVector(currentDirection);
                float fHeadingNow = MovementUtils::ComputeHeadingFromVector(currentDirection);
                currentRot.FromEulerAnglesZXY(fHeadingNow, fPitchNow, 0.0f);
            }
            arPositionsA.Add(pathPos);

            float fLastDistance = fDistance;
            kToGoal = aspRequest->Goal.Location.Location - pathPos;
            fDistance = kToGoal.UnitizeGetLength();
            if (uiStep >= uiInitialSteps)
            {
                if (fDistance < fLastDistance) bApproaching = true;
                if (bApproaching && fDistance >= fLastDistance) ++uiStuck;
            }
            if (uiStep <= uiInitialSteps) ++uiStep;
            if ((uiStep >= uiInitialSteps && kAwayDir * -kToGoal < 0.0f) || uiStuck >= 3)
            {
                ++uiRetries;
                bContinue = abRetryOnFailure;
                if (bContinue)
                {
                    if (uiInitialSteps > 10)
                    {
                        bContinue = false;
                    }
                    else
                    {
                        arPositionsA.RemoveAll();
                        fSpeed *= 0.75f;
                        if (fSpeed < fStep) fSpeed = fStep;
                        fMaxAngle = fStep / fSpeed * fMaxTurnSpeed;
                        fMinAngle = fMaxAngle * 0.25f;
                        float fStartPitch = aMovementAngle.x;
                        if (bFlightFavorXYCorrectionOnPathFailure_uValue_str == 1) fStartPitch = 0.0f;
                        currentRot.FromEulerAnglesZXY(aMovementAngle.z, fStartPitch, aMovementAngle.y);
                        currentDirection.x = currentRot.m_pEntry[1].v.x;
                        currentDirection.y = currentRot.m_pEntry[1].v.y;
                        currentDirection.z = currentRot.m_pEntry[1].v.z;
                        currentDirection.Unitize();
                        pathPos = aspRequest->Start.Location.Location;
                        kToGoal = aspRequest->Goal.Location.Location - pathPos;
                        fDistance = kToGoal.UnitizeGetLength();
                        uiStep = 0;
                        ++uiInitialSteps;
                        uiStuck = 0;
                        bApproaching = false;
                    }
                }
            }
            if (arPositionsA.QSize() > 0x2000) bContinue = false;
        }
        if (fDistance < fStep && arPositionsA.QSize() > 1)
            --arPositionsA.size;
        PathBuilderFlight::SmoothPositions(aspRequest, arPositionsA);
    }
    return uiRetries;
}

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

// src: PC_PDB_2019 0x14079d1b0
bool PathBuilderFlight::BuildFlightHoverPath(const BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
{
    bool bsuccess = false;
    NiPointer<TESObjectREFR> spref;
    NiPoint3 movementAngle;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hTarget, spref);
    TESObjectREFR* pRef = spref;
    if (pRef)
    {
        int iProcessLevel = 3;
        Actor* pActor = pRef->cFormType == ACHR_ID ? static_cast<Actor*>(pRef) : 0;
        if (pActor && pActor->pCurrentProcess)
            iProcessLevel = Actor_GetProcessLevel(pActor);

        pActor = pRef->cFormType == ACHR_ID ? static_cast<Actor*>(pRef) : 0;
        if (pActor)
            IMovementState_GetDirectionAngles(pActor, movementAngle, false);
        else
            movementAngle = pRef->data.Angle;

        float fRadius = aspRequest->ActorAttributes.fRadius;
        aspRequest->Goal.fNormalizedSpeedAtGoal = 0.0f;

        BSScrapArray<ActionInfo> actionInfoA(8);
        CollectActionInfo(DO_ACTION_HOVER_START, spref, actionInfoA, 0);

        bool bHasGoals = aspRequest->GoalsA.QSize() != 0;
        unsigned int uiGoalCount = bHasGoals ? aspRequest->GoalsA.QSize() : 1;
        long long iLevel = iProcessLevel;
        for (unsigned int i = 0; !bsuccess && i < uiGoalCount; ++i)
        {
            const BSPathingGoal& rGoal = bHasGoals ? aspRequest->GoalsA[i] : aspRequest->Goal;
            NiPoint3 desiredHoverLocation = rGoal.Location.Location;
            if (bHasGoals)
            {
                ValidateFlightPathLocation(*aspRequest, desiredHoverLocation, fRadius);
                if (desiredHoverLocation.z < rGoal.Location.Location.z - rGoal.fGoalRadius ||
                    desiredHoverLocation.z > rGoal.fGoalRadius + rGoal.Location.Location.z)
                    continue;
            }

            NiMatrix3 rot;
            rot.MakeZRotation(rGoal.GetZAngle(rGoal.Location.Location, FLT_MAX));

            for (unsigned int j = 0; !bsuccess && j < actionInfoA.QSize(); ++j)
            {
                NiPoint3 hoverLocation = desiredHoverLocation;
                bool bmustSucceed = j == actionInfoA.QSize() - 1 && !bHasGoals;
                NiPoint3 kOffset = rot * static_cast<ActionInfo*>(actionInfoA.data)[j].Translation;
                NiPoint3 offsetHoverLocation = desiredHoverLocation - kOffset;
                float fOffsetZ = offsetHoverLocation.z;
                if (!bmustSucceed)
                {
                    if (kOffset.x * kOffset.x + kOffset.y * kOffset.y + kOffset.z * kOffset.z > 0.0f)
                        ValidateFlightPathLocation(*aspRequest, offsetHoverLocation, fRadius * 2.0f);
                    if (offsetHoverLocation.z < fOffsetZ - rGoal.fGoalRadius ||
                        offsetHoverLocation.z > rGoal.fGoalRadius + fOffsetZ)
                        continue;
                }
                hoverLocation.z += offsetHoverLocation.z - fOffsetZ;

                aspRequest->SetGoalLocation(BSPathingLocation(offsetHoverLocation, aspRequest->Start.Location.GetCell()));

                switch (iLevel)
                {
                case 0:
                case 1:
                    {
                        BSScrapArray<NiPoint3> positionsA(32);
                        PathBuilderFlight_GetFlightPositions(aspRequest, positionsA, fRadius, movementAngle, true, true);
                        aspSolution->CurrentPathingNodes.SetAllocSize(positionsA.QSize() + 3);
                        aspSolution->AddCurrentNode(aspRequest->Start.Location);
                        for (unsigned int k = 0; k < positionsA.QSize(); ++k)
                        {
                            aspSolution->AddCurrentNode(BSPathingLocation(positionsA[k], aspRequest->Start.Location.GetCell()));
                        }
                        aspSolution->AddCurrentNode(aspRequest->Goal.Location);
                    }
                    break;
                }

                if (!bmustSucceed)
                {
                    float fGoalZ = aspRequest->Goal.Location.Location.z;
                    if (fGoalZ < fOffsetZ - rGoal.fGoalRadius || fGoalZ > rGoal.fGoalRadius + fOffsetZ)
                    {
                        aspSolution->ClearCurrentDetailedPath();
                        continue;
                    }
                    hoverLocation.z += fGoalZ - offsetHoverLocation.z;
                    if (!ValidateVector(*aspRequest, aspRequest->Goal.Location.Location, hoverLocation, fRadius))
                    {
                        aspSolution->ClearCurrentDetailedPath();
                        continue;
                    }
                }

                switch (iLevel)
                {
                case 0:
                case 1:
                    PadSolution(aspRequest, aspSolution, fRadius);
                    break;
                }

                aspRequest->HoverLocation = hoverLocation;
                float fGoalAngle = rGoal.GetZAngle(rGoal.Location.Location, FLT_MAX);
                aspRequest->SetGoalAngle(fGoalAngle);
                aspRequest->pIdle = static_cast<ActionInfo*>(actionInfoA.data)[j].pIdle;
                aspRequest->fIdleTargetSpeed = static_cast<ActionInfo*>(actionInfoA.data)[j].fAverageSpeed;

                aspSolution->VirtualPathingNodes.SetAllocSize(2);
                aspSolution->VirtualPathingNodes.Add(aspRequest->Start.Location);
                aspSolution->VirtualPathingNodes.Add(aspRequest->Goal.Location);
                CalculateTangents(aspSolution);
                bsuccess = true;
            }
        }
    }
    return bsuccess;
}
