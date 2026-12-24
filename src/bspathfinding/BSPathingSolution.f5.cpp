// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint2.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"

// @f4 0x14249f730
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSPathingSolution_SmoothHeights {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


namespace BSRandom
{
float Float0To1();
}

extern const float real_42800000;

// Construction, assignment and destruction all pass the location address first.
// The location layout declares only the data members.
extern BSPathingLocation *BSPathingLocation_ctor_void(BSPathingLocation *self);
extern BSPathingLocation *BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation *self, const BSPathingLocation &arLoc);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *self, const BSPathingLocation &arLoc);
extern bool BSPathingLocation_ResolveNavMeshInfo_void(BSPathingLocation *self);
extern bool BSPathingLocation_GetNavMeshZRange(const BSPathingLocation *self, NiPoint2 &arOutTriangleRange);
extern void BSPathingLocation_SetLocation(BSPathingLocation *self, const NiPoint3 &arLocation);

class ScopedLocation : public BSPathingLocation
{
  public:
    const NiPoint3 &GetPosition() const { return Location; }
    void SetLocation(const NiPoint3 &pos) { BSPathingLocation_SetLocation(this, pos); }
    void Assign(const BSPathingLocation &loc) { BSPathingLocation_operator_assign(this, loc); }
    float DistanceSqrXYTo(const NiPoint3 &other) const
    {
        const NiPoint3 pos = GetPosition();
        const NiPoint3 delta = pos - other;
        return delta.SqrXYLength();
    }
    bool ResolveNavMeshInfo() { return BSPathingLocation_ResolveNavMeshInfo_void(this); }
    bool GetNavMeshZRange(NiPoint2 &range) const { return BSPathingLocation_GetNavMeshZRange(this, range); }
    ScopedLocation() { BSPathingLocation_ctor_void(this); }
    explicit ScopedLocation(const BSPathingLocation &arLoc) { BSPathingLocation_ctor_BSPathingLocation(this, arLoc); }
    ~ScopedLocation() { BSPathingLocation_dtor(this); }
};

class BSPathingNode
{
  public:
    BSPathingLocation &GetLocation() { return Location; }
    BSPathingLocation Location; // 0x0
    void *spActionAtNode;       // 0x30
    NiPoint3 Tangent;           // 0x38
};

class BSPathingStart
{
  public:
    const NiPoint3 &GetPosition() const { return Location.Location; }
    BSPathingLocation Location; // 0x0
    float Tangent;              // 0x30
};

class BSPathingGoal
{
  public:
    const BSPathingLocation &GetLocation() const { return Location; }
    NiPoint3 TargetPoint;         // 0x0
    float fTargetAngleTolerance;  // 0xc
    BSPathingLocation Location;   // 0x10
    float fZDelta;                // 0x40
    float fGoalRadius;            // 0x44
    float fNormalizedSpeedAtGoal; // 0x48
};

class BSPathingActorAttributes
{
  public:
    float GetHeight() const { return fHeight; }
    float GetFloatHeight() const { return fFloatHeight; }
    bool CanFly() const { return (ucTraversalFlags >> 1) & 1; }
    float fRadius;                  // 0x0
    float fHeight;                  // 0x4
    float fFloatHeight;             // 0x8
    void *spLockData;               // 0x10
    unsigned int uiData;            // 0x18
    unsigned char ucTraversalFlags; // 0x1c
};

class BSPathingRequest
{
  public:
    virtual ~BSPathingRequest();
    float GetStartHeight() const { return GetStart().GetPosition().z; }
    const BSPathingLocation &GetGoalLocation() const { return GetGoal().GetLocation(); }
    bool IsGoalHeightFixed() const { return (GetGoalLocation().uiClientData & 0x10) != 0; }
    float GetFloatHeight() const { return GetAttributes().GetFloatHeight(); }
    float GetHalfHeight() const { return GetAttributes().GetHeight() * 0.5f; }
    bool CanFly() const { return GetAttributes().CanFly(); }
    const BSPathingGoal &GetGoal() const { return Goal; }
    const BSPathingStart &GetStart() const { return Start; }
    const BSPathingActorAttributes &GetAttributes() const { return ActorAttributes; }
    long iRefCount;                           // 0x8
    BSPathingStart Start;                     // 0x10
    BSPathingGoal Goal;                       // 0x48
    char Restrictions[0x18];                  // 0x98
    char SearchParameters[0x10];              // 0xb0
    BSPathingActorAttributes ActorAttributes; // 0xc0
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
  public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
    T *GetData() { return static_cast<T *>(this->QBuffer()); }
    T &GetAt(uint32_t index) { return GetData()[index]; }
    T &operator[](uint32_t auiIndex) { return GetAt(auiIndex); }
    bool SetSize(uint32_t auiSize)
    {
        if (auiSize && auiSize != size && auiSize > this->QAllocSize())
        {
            bool bAllocated;
            if (!this->QAllocSize())
                bAllocated = this->Allocate(auiSize, sizeof(T));
            else
                bAllocated = this->Reallocate(auiSize, size, 0, 0, sizeof(T));
            if (!bAllocated)
                return false;
        }
        size = auiSize;
        return true;
    }
};

class BSPathingCellManager
{
  public:
    virtual void CellManagerSlot00();
    virtual void CellManagerSlot01();
    virtual void CellManagerSlot02();
    virtual void CellManagerSlot03();
    virtual void CellManagerSlot04();
    virtual void CellManagerSlot05();
    virtual void CellManagerSlot06();
    virtual void CellManagerSlot07();
    virtual void CellManagerSlot08();
    virtual float GetHeight(const BSPathingLocation &arLocation);
};
extern BSPathingCellManager *BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;

inline float FloorHeight(const BSPathingLocation &location, bool canFly)
{
    return canFly ? -FLT_MAX : BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->GetHeight(location);
}
inline float NiMax(float afA, float afB)
{
    return afA > afB ? afA : afB;
}
inline float NiMin(float afA, float afB)
{
    return afA < afB ? afA : afB;
}
inline float NiClamp(float afValue, float afMin, float afMax)
{
    return afValue > afMax ? afMax : (afValue < afMin ? afMin : afValue);
}
struct SmoothingData
{
    void SetHeight(float height) { fHeight = height; }
    void SetMinHeight(float low) { fMinHeight = low; }
    void SetMaxHeight(float high) { fMaxHeight = high; }
    void SetDistance(float distance) { fDistance = distance; }
    float Distance() const { return fDistance; }
    float LimitToRange(float height) const
    {
        const float low = MinHeight() > height ? MinHeight() : height;
        return low < MaxHeight() ? low : MaxHeight();
    }
    float Height() const { return fHeight; }
    float MinHeight() const { return fMinHeight; }
    float MaxHeight() const { return fMaxHeight; }
    float fHeight;    // 0x0
    float fMinHeight; // 0x4
    float fMaxHeight; // 0x8
    float fDistance;  // 0xc
};

class BSPathingSolution
{
  public:
    BSPathingNode *GetNodes() { return static_cast<BSPathingNode *>(CurrentPathingNodes.QBuffer()); }
    BSPathingNode &Node(uint32_t index) { return GetNodes()[index]; }
    BSPathingLocation &GetNodeLocation(uint32_t index) { return Node(index).GetLocation(); }
    unsigned int GetNodeCount() const { return CurrentPathingNodes.size; }
    void SmoothHeights(const BSPathingRequest *apRequest);

    long iRefCount;                                                     // 0x0
    char VirtualPathingNodes[0x80];                                     // 0x8
    int iFirstLoadedVirtualNodeIndex;                                   // 0x88
    int iLastLoadedVirtualNodeIndex;                                    // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes; // 0x90
    float fGoalRadius;                                                  // 0xa8
    bool bIncompletePath;                                               // 0xac
    bool bRequestGoalUnused;                                            // 0xad
};

// src: PC_PDB_2019 0x14249f730
void BSPathingSolution::SmoothHeights(const BSPathingRequest *apRequest)
{
    const unsigned int uiNodeCount = GetNodeCount();
    const int iNodeCount = uiNodeCount;
    const bool bCanFly = apRequest->CanFly();
    const float fFloatHeight = apRequest->GetFloatHeight();
    const float fHalfHeight = apRequest->GetHalfHeight();
    if (iNodeCount >= 2)
    {
        const float fStartHeight = apRequest->GetStartHeight();
        const BSPathingLocation &rGoalLoc = apRequest->GetGoalLocation();
        const NiPoint3 goalPos = rGoalLoc.Location;
        NiPoint3 lastPos = goalPos;
        const NiPoint3 rLastNodePos = GetNodeLocation(iNodeCount - 1).Location;
        const float fEndDistSqr = (goalPos - rLastNodePos).SqrXYLength();
        const int iCount = fEndDistSqr > 0.0001f ? iNodeCount + 1 : iNodeCount;

        BSScrapArray<SmoothingData> smoothingDataA;
        smoothingDataA.SetSize(iCount);

        float fTotalDistance = 0.0f;
        for (int i = iCount - 1; i >= 0; --i)
        {
            SmoothingData &rData = smoothingDataA[i];
            ScopedLocation currentLoc;
            currentLoc.Assign(i >= iNodeCount ? rGoalLoc : GetNodeLocation(i));
            const NiPoint3 currentPos = currentLoc.GetPosition();
            rData.SetHeight(currentPos.z);
            float fMinHeight = FloorHeight(currentLoc, bCanFly);
            fTotalDistance += (lastPos - currentPos).XYLength();
            rData.SetDistance(fTotalDistance);
            lastPos = currentPos;
            fMinHeight = NiMax(fMinHeight, currentPos.z);
            fMinHeight += fFloatHeight;
            currentLoc.ResolveNavMeshInfo();
            NiPoint2 navMeshZRange;
            currentLoc.GetNavMeshZRange(navMeshZRange);
            if (navMeshZRange.x + fFloatHeight > fMinHeight)
                fMinHeight = navMeshZRange.x + fFloatHeight;
            float fMaxHeight = navMeshZRange.y;
            if (fMaxHeight < FLT_MAX)
            {
                fMaxHeight -= fHalfHeight;
                fMaxHeight = NiMax(fMinHeight, fMaxHeight);
                rData.SetMinHeight(fMinHeight);
            }
            else
            {
                fMaxHeight = FLT_MAX;
                rData.SetMinHeight(fMinHeight);
            }
            rData.SetMaxHeight(fMaxHeight);
        }

        if (fTotalDistance > 0.0f)
        {
            smoothingDataA[0].SetHeight(fStartHeight);
            const float fInvDistance = 1.0f / fTotalDistance;
            const float fHeightDelta = goalPos.z + fFloatHeight - fStartHeight;
            for (int i = 1; i < iCount - 1; ++i)
            {
                SmoothingData &rData = smoothingDataA[i];
                const float fHeight = (1.0f - fInvDistance * rData.Distance()) * fHeightDelta + fStartHeight;
                rData.SetHeight(rData.LimitToRange(fHeight));
            }
        }

        {
            ScopedLocation endLoc(GetNodeLocation(iNodeCount - 1));
            NiPoint3 endPos = endLoc.GetPosition();
            SmoothingData &rData = smoothingDataA[iCount - 1];
            if (apRequest->IsGoalHeightFixed())
            {
                endPos.z = goalPos.z;
            }
            else
            {
                endPos.z = NiClamp(endPos.z, rData.MinHeight(), rData.MaxHeight());
            }
            rData.SetHeight(endPos.z);
            endLoc.SetLocation(endPos);
            BSPathingLocation_operator_assign(&GetNodeLocation(iNodeCount - 1), endLoc);
        }

        for (int iPass = 0; iPass < 10; ++iPass)
        {
            for (int i = 1; i < iCount - 1; ++i)
            {
                SmoothingData &rData = smoothingDataA[i];
                const float fAverage = (smoothingDataA[i - 1].Height() + smoothingDataA[i + 1].Height()) * 0.5f;
                rData.SetHeight(rData.LimitToRange(fAverage));
            }
        }

        BSPathingLocation *pLastLoc = 0;
        BSPathingLocation *pEditLoc = 0;
        BSPathingLocation *pNextLoc = iNodeCount > 0 ? &GetNodeLocation(0) : 0;
        for (int i = 0; i < iNodeCount; ++i)
        {
            pLastLoc = pEditLoc;
            pEditLoc = pNextLoc;
            pNextLoc = i < iNodeCount - 1 ? &GetNodeLocation(i + 1) : 0;
            if (pEditLoc)
            {
                ScopedLocation editLoc(*pEditLoc);
                SmoothingData &rData = smoothingDataA[i];
                NiPoint3 editPos = editLoc.GetPosition();
                if (pLastLoc)
                {
                    const float fRandom = BSRandom::Float0To1();
                    ScopedLocation lastLoc(*pLastLoc);
                    float fDistanceSqr = lastLoc.DistanceSqrXYTo(editPos);
                    if (pNextLoc)
                    {
                        ScopedLocation nextLoc(*pNextLoc);
                        fDistanceSqr = NiMin(fDistanceSqr, nextLoc.DistanceSqrXYTo(editPos));
                    }
                    // The same zero bounds the scale and disables random vertical displacement.
                    const float fFloor = _mm_cvtss_f32(_mm_setzero_ps());
                    const float fScale = NiClamp((sqrtf(fDistanceSqr) - real_42800000) * 0.015625f, fFloor, 1.0f);
                    editPos.z =
                        NiMin(fScale * fRandom * fFloor * fFloatHeight + rData.Height(), rData.MaxHeight());
                }
                else
                {
                    editPos.z = NiMin(NiMax(rData.fHeight, rData.fMinHeight), rData.fMaxHeight);
                }
                editLoc.SetLocation(editPos);
                BSPathingLocation_operator_assign(pEditLoc, editLoc);
            }
        }
    }
    else if (iNodeCount > 0)
    {
        BSPathingLocation *pEditLoc = &GetNodeLocation(0);
        ScopedLocation editLoc(*pEditLoc);
        NiPoint3 editPos = editLoc.GetPosition();
        float fMinHeight = FloorHeight(editLoc, bCanFly);
        fMinHeight = NiMax(fMinHeight, editPos.z);
        fMinHeight += fFloatHeight;
        NiPoint2 navMeshZRange;
        editLoc.GetNavMeshZRange(navMeshZRange);
        if (navMeshZRange.x + fFloatHeight > fMinHeight)
            fMinHeight = navMeshZRange.x + fFloatHeight;
        float fMaxHeight = navMeshZRange.y;
        if (fMaxHeight < FLT_MAX)
        {
            fMaxHeight -= fHalfHeight;
            fMaxHeight = NiMax(fMinHeight, fMaxHeight);
        }
        else
        {
            fMaxHeight = FLT_MAX;
        }
        const float fHeight = NiClamp(editPos.z, fMinHeight, fMaxHeight);
        editPos.z = fHeight;
        editLoc.SetLocation(editPos);
        BSPathingLocation_operator_assign(pEditLoc, editLoc);
    }
}
}   // namespace ns_BSPathingSolution_SmoothHeights
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
