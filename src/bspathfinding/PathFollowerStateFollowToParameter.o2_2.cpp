// Functions of bspathfinding/PathFollowerStateFollowToParameter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "IMovementState.h"
#include <DirectXMath.h>
#include <xmmintrin.h>

// @f4 0x142568d30
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_PathFollowerStateUpdateData_bool_NiPoint3A {
#define NIPOINT3A_SPECIAL_MEMBERS

using namespace DirectX;

class BSPathingSolution;
class IMovementControllerRegisterInterface;
struct BSPathingRequest
{
    char pad_0000[0xc0];
    float fActorRadius;
};
struct BSPathingRequestPointer
{
    BSPathingRequest* pPtr;
    BSPathingRequest* operator->() const { return pPtr; }
};
struct BSPathingSolutionPointer
{
    BSPathingSolution* pPtr;
    BSPathingSolution& operator*() const { return *pPtr; }
};
// The movement state's virtual at slot 17 (+0x88), which the shared header leaves unresolved.
struct MovementStateSpeedView
{
    virtual ~MovementStateSpeedView();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual float GetSlot17() const;
};
bool IMovementState_IsCharacterStateGroundBased(const IMovementState* apMovementState);
struct PathFollowerStateUpdateData
{
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentEuler;
    BSPathingRequestPointer spRequest;
    BSPathingSolutionPointer spPath;
    const IMovementState& rMovementState;
    IMovementControllerRegisterInterface* pRegisterInterface;
    const NiPoint3A& rCurrentPointOnPath;
    const float fCurrentParameter;
    const float fDistanceToGoal;
    const float fTimeDelta;
};
class PathFollowerStateFollowPathToParameter
{
public:
    static bool ComputeCurrentPathDirection(const BSPathingSolution& arSolution, const NiPoint3A& arActorToPathVector, float afRadius, float afCurrentParameter, const NiPoint3A& arPointOnPath, NiPoint3A& arRetDirection);
private:
    static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData& arData, bool& arbActorVectorToPathContributing, NiPoint3A& arRetDirection);
};

extern const float fDistFromPathForFollowingRadiusMultSC_uValue_str;
extern const float fSmallVectorSqrLengthS_PathFollowerStateFollowToParameter;
extern const __m128 DirectX_g_XMInfinity;

// src: PC_PDB_2019 0x142568d30
bool PathFollowerStateFollowPathToParameter::ComputeCurrentMovementDirection(const PathFollowerStateUpdateData& arData, bool& arbActorVectorToPathContributing, NiPoint3A& arRetDirection)
{
    __declspec(align(16)) NiPoint3A pointOnPath;
    pointOnPath = arData.rCurrentPointOnPath;
    XMVECTOR vActorToPath = pointOnPath - arData.CurrentLocation;
    __declspec(align(16)) NiPoint3A actorToPathVector;
    actorToPathVector = vActorToPath;
    if (IMovementState_IsCharacterStateGroundBased(&arData.rMovementState))
    {
        actorToPathVector.z = 0.0f;
        vActorToPath = actorToPathVector;
    }
    __declspec(align(16)) NiPoint3A pathDirection;
    pathDirection = NiPoint3::ZERO;
    XMVECTOR vLength = XMVector3Length(vActorToPath);
    float fDistanceToPath = XMVectorGetX(_mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, vLength), vLength));
    bool bResult = ComputeCurrentPathDirection(*arData.spPath, actorToPathVector, arData.spRequest->fActorRadius, arData.fCurrentParameter, pointOnPath, pathDirection);
    if (bResult)
    {
        if (arbActorVectorToPathContributing)
        {
            if (fDistanceToPath > 0.1f)
                goto contributing;
        }
        else if (fDistanceToPath > arData.spRequest->fActorRadius)
            goto contributing;
        arRetDirection = pathDirection;
        arbActorVectorToPathContributing = false;
        return bResult;
contributing:
        {
            float fScale = fDistFromPathForFollowingRadiusMultSC_uValue_str;
            XMVECTOR vDirection = XMVectorMultiply(XMVectorReciprocal(XMVectorReplicate(fDistanceToPath)), actorToPathVector);
            float fRatio = fDistanceToPath / (reinterpret_cast<const MovementStateSpeedView&>(arData.rMovementState).GetSlot17() * fScale);
            if (fRatio > 1.0f)
                fRatio = 1.0f;
            else if (!(fRatio >= 0.0f))
                fRatio = 0.0f;
            XMVECTOR vPathTerm = XMVectorMultiply(XMVectorReplicate(1.0f - fRatio), pathDirection);
            vDirection = XMVectorMultiply(vDirection, XMVectorReplicate(fRatio));
            if (bResult)
                arRetDirection = XMVectorAdd(vPathTerm, vDirection);
            else
                arRetDirection = XMVectorAdd(vPathTerm, vDirection);
            arbActorVectorToPathContributing = true;
        }
    }
    else
    {
        if (XMVectorGetX(XMVector3LengthSq(actorToPathVector)) > fSmallVectorSqrLengthS_PathFollowerStateFollowToParameter)
        {
            arRetDirection = actorToPathVector;
            arbActorVectorToPathContributing = false;
            return true;
        }
        arbActorVectorToPathContributing = false;
    }
    return bResult;
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_PathFollowerStateUpdateData_bool_NiPoint3A
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
